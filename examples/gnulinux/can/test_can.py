#!/usr/bin/env python3
# Copyright (C) 2026 Dev IT Wise
# SPDX-License-Identifier: GPL-2.0-only
"""Test of the simulated Can driver with the CAN example.

Runs binaries/gnulinux/can.elf twice:

1. Without a bus: the driver drops the frames, no answer comes, and the
   example exits 1 after three seconds.
2. With a bus: a broker listens on $ARC_CAN_SIM_DIR/can0.sock and forwards
   every frame to every other node on the bus; a peer node answers each
   frame 0x100 with frame 0x101 carrying the 16-bit value + 1. The example
   exits 0 after five round trips.

Frames on the bus are SocketCAN struct can_frame (16 bytes), one per
SOCK_SEQPACKET packet.
"""
import os
import select
import socket
import struct
import subprocess
import sys
import tempfile
import threading

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
ELF = os.path.join(ROOT, "examples", "gnulinux", "can", "obj_gnulinux", "can.elf")
CAN_FRAME = struct.Struct("=IB3x8s")
CAN_EFF_FLAG = 0x80000000


class Broker(threading.Thread):
    """The bus: every frame a node sends goes to every other node."""

    def __init__(self, path):
        super().__init__(daemon=True)
        self.listener = socket.socket(socket.AF_UNIX, socket.SOCK_SEQPACKET)
        self.listener.bind(path)
        self.listener.listen()
        self.nodes = []
        self.frames = 0
        self.stopping = False

    def run(self):
        while not self.stopping:
            ready, _, _ = select.select([self.listener] + self.nodes, [], [], 0.1)
            for sock in ready:
                if sock is self.listener:
                    node, _ = self.listener.accept()
                    self.nodes.append(node)
                    continue
                packet = sock.recv(72)
                if not packet:
                    self.nodes.remove(sock)
                    sock.close()
                    continue
                self.frames += 1
                for other in self.nodes:
                    if other is not sock:
                        other.send(packet)

    def stop(self):
        self.stopping = True
        self.join()
        for node in self.nodes:
            node.close()
        self.listener.close()


class Peer(threading.Thread):
    """A node that answers frame 0x100 with frame 0x101, value + 1."""

    def __init__(self, path):
        super().__init__(daemon=True)
        self.sock = socket.socket(socket.AF_UNIX, socket.SOCK_SEQPACKET)
        self.sock.connect(path)
        self.sock.settimeout(0.1)
        self.answered = 0
        self.stopping = False

    def run(self):
        while not self.stopping:
            try:
                packet = self.sock.recv(72)
            except socket.timeout:
                continue
            if len(packet) != CAN_FRAME.size:
                continue
            can_id, dlc, data = CAN_FRAME.unpack(packet)
            if can_id & CAN_EFF_FLAG or can_id != 0x100 or dlc != 2:
                continue
            value = (struct.unpack_from("<H", data)[0] + 1) & 0xFFFF
            self.sock.send(CAN_FRAME.pack(0x101, 2, struct.pack("<H", value) + bytes(6)))
            self.answered += 1

    def stop(self):
        self.stopping = True
        self.join()
        self.sock.close()


def run_example(sim_dir):
    env = dict(os.environ, ARC_CAN_SIM_DIR=sim_dir)
    # -f: stay in the foreground; -l 10: stop after ten seconds at most
    proc = subprocess.run([ELF, "-f", "-l", "10"], env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                          timeout=30, text=True)
    sys.stdout.write(proc.stdout)
    return proc.returncode, proc.stdout


def main():
    failures = []
    with tempfile.TemporaryDirectory() as sim_dir:
        print("== without a bus")
        code, out = run_example(sim_dir)
        if code != 1 or "no bus at" not in out or "round trips after" not in out:
            failures.append("without a bus: expected exit 1 and the no-bus message, got %d" % code)

        print("== with a bus")
        path = os.path.join(sim_dir, "can0.sock")
        broker = Broker(path)
        broker.start()
        peer = Peer(path)
        peer.start()
        try:
            code, out = run_example(sim_dir)
        finally:
            peer.stop()
            broker.stop()
        if code != 0 or "5 round trips over the simulated bus" not in out:
            failures.append("with a bus: expected exit 0 and five round trips, got %d" % code)
        if peer.answered < 5:
            failures.append("with a bus: the peer answered %d frames, expected 5" % peer.answered)
        print("broker forwarded %d frames, peer answered %d" % (broker.frames, peer.answered))

    for failure in failures:
        print("FAIL: " + failure)
    if failures:
        return 1
    print("PASS")
    return 0


if __name__ == "__main__":
    sys.exit(main())
