# Dev IT Wise fork of classic-platform

This is Dev IT Wise's fork of
[openAUTOSAR/classic-platform](https://github.com/openAUTOSAR/classic-platform),
the open source Arctic Core 22.0.0 AUTOSAR Classic stack. Dev IT Wise uses
it to build and run AUTOSAR Classic ECUs as Linux processes (virtual ECUs)
on the `gnulinux` board.

## Licence

The fork keeps upstream's licence: GNU General Public License version 2
(`LICENSE.md`). Files that upstream offers under a dual commercial ArcCore
or GPL-2.0 licence are used here under GPL-2.0 only. Every change Dev IT
Wise makes is published in this repository under GPL-2.0; new files carry a
GPL-2.0 notice.

## Evaluation and emulation only

This stack, with Dev IT Wise's changes, is for evaluation and emulation:
building and testing AUTOSAR software as a virtual ECU on a Linux host. It
is not offered for production use or for any safety-related use, and no
claim of AUTOSAR conformance, ISO 26262 suitability or fitness for a
production ECU is made. There is no warranty (GPL-2.0, sections 11 and 12).

## What Dev IT Wise changed

Based on upstream commit `09433770` ("Remove GPLv2 violating files",
2020-04-02). All changes dated 2026-12-03.

| Change | Files |
|---|---|
| Module makefiles that point into `mcal/`, `safety_security/Sm/` and `Peripherals/SafeIoHwAb/` are included only when present; upstream never published those directories, so every build stopped on them | `boards/board_common.mk` |
| The `gnulinux` board's EcuM configuration header accepts the EcuM 3.1 module the tree ships (it checked for 2.3) | `boards/gnulinux/config/EcuM_Generated_Types.h` |
| LINUXOS builds with `-fcommon`: its headers define variables that GCC 10 and later reject at link time | `system/LinuxOs/LinuxOs.mod.mk` |
| New: the `Mcu_gnulinux.c` that `LinuxOs.mod.mk` links (its source was in the unpublished `mcal/`); the Linux process needs nothing from it | `system/LinuxOs/src/Mcu_gnulinux.c` |
| LINUXOS no longer includes `Com_Types.h`, which it did not use and which is on the include path only with COM | `system/LinuxOs/src/os_stubs.c` |
| The `libs` and `binaries` directories the build writes outside `BDIR` can be moved with `ARC_LIBS_DIR` and `ARC_BINARIES_DIR` (defaults unchanged), so the tree can be read-only | `makefile`, `scripts/rules.mk`, `scripts/project_defaults.mk` |
| The GCC include probe redirects with `> file 2>&1` instead of bash's `&>`, which a POSIX `/bin/sh` (dash) runs in the background | `scripts/cc_gcc.mk` |
| New: a minimal `gnulinux` example, LINUXOS and Det, with a hand-written Os configuration: a 10 ms task activated by a cyclic alarm | `examples/gnulinux/hello/` |
| New: this file | `README.devitwise.md` |
| New: a simulated Can driver for the `gnulinux` board (AUTOSAR 4.0.3 Can API, Can types including `Can_IdType`), which exchanges SocketCAN frames with a user-space bus; `CAN` is an available module of the board and the build takes the driver from `drivers/Can` | `drivers/Can/`, `boards/gnulinux/build_config.mk` |
| New: a `gnulinux` CAN example, Com, PduR, CanIf and the simulated Can driver with hand-written configurations, and its test | `examples/gnulinux/can/` |
| New: a GitHub Actions workflow that builds and runs both examples on Debian bookworm for every pull request and push to `master`; it publishes nothing | `.github/workflows/gnulinux.yml` |

Upstream's 2020-04-02 commit "Remove GPLv2 violating files" removed a MISRA
deviation reporter (`scripts/misraDeviationReporter/`) and
`testCommon/inc/RunTests.h`. The `gnulinux` build needs neither.

## Building the example

Tested on Debian bookworm (GCC 12.2) with the packages `gcc make gawk
libc6-dev`. From the root of this tree:

```
make BOARDDIR=gnulinux BDIR=examples/gnulinux/hello CROSS_COMPILE= all
examples/gnulinux/hello/obj_gnulinux/hello.elf -f -l 3
```

`-f` keeps the process in the foreground; `-l 3` stops it after about three
seconds. The task prints every 100th run, about once a second:

```
hello: Task10ms ran 1 times
hello: Task10ms ran 100 times
hello: Task10ms ran 200 times
```

With a read-only tree, put the project and the output elsewhere:

```
make BOARDDIR=gnulinux BDIR=/work/hello CROSS_COMPILE= \
  ARC_LIBS_DIR=/work/out/libs ARC_BINARIES_DIR=/work/out/binaries all
```

A project that uses the RTE gets `Rte_Type.h` from its RTE generator; the
example has a minimal one because LINUXOS includes it.

Known noise: without a PTP daemon the virtual ECU logs about once a second
that it cannot connect to `/tmp/ptp_sync_status.uds`. It runs normally.

## The simulated CAN bus

Upstream's `mcal/Can` was never published; `drivers/Can` is a Can driver
for the `gnulinux` board written for this fork. Each started controller
connects to a Unix domain socket of type `SOCK_SEQPACKET` at
`$ARC_CAN_SIM_DIR/<bus name>.sock` (default directory `/tmp`; the bus name
is `CanSimBusName` of the controller's configuration). A broker on that
socket forwards every frame to every other connected node. One packet is
one frame in Linux SocketCAN layout: `struct can_frame` (16 bytes) or
`struct canfd_frame` (72 bytes), with `CAN_EFF_FLAG` for an extended
identifier. No kernel module and no privilege is needed. The driver is
polled through its main functions. Without a broker a controller still
starts and drops what it sends, so an ECU runs without a bus.

The CAN example sends the signal `Speed` in frame `0x100` every 100 ms and
expects a peer to answer with frame `0x101` carrying the value + 1. Its test
runs it without a bus (it exits 1 after three seconds) and with a broker
and a peer written in Python (it exits 0 after five round trips):

```
make BOARDDIR=gnulinux BDIR=examples/gnulinux/can CROSS_COMPILE= all
python3 -I examples/gnulinux/can/test_can.py
```
