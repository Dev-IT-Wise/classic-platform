# Copyright (C) 2026 Dev IT Wise
# SPDX-License-Identifier: GPL-2.0-only

# Simulated Can driver (gnulinux board): frames go to a user-space bus over
# a Unix domain socket. The project supplies Can_Cfg.h and Can_PBcfg.c.
obj-$(USE_CAN)-$(CFG_GNULINUX) += Can_gnulinux.o
pb-obj-$(USE_CAN)-$(CFG_GNULINUX) += Can_PBcfg.o
vpath-$(USE_CAN) += $(ROOTDIR)/drivers/Can
inc-$(USE_CAN) += $(ROOTDIR)/drivers/Can
