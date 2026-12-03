/*
 * Copyright (C) 2026 Dev IT Wise
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License version 2 as published
 * by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
 * Public License for more details.
 */

/*
 * LinuxOs.mod.mk links Mcu_gnulinux.o when the MCU module is not used. Its
 * source lived in mcal/Mcu/src, which was never published, and the LINUXOS
 * port needs nothing from it: the Linux process has no microcontroller to
 * initialise. This translation unit only keeps the object list intact.
 */
typedef int Mcu_GnulinuxPlaceholderType;
