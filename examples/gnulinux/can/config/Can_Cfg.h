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

/* Simulated Can driver: one controller on the bus "can0" */
#ifndef CAN_CFG_H_
#define CAN_CFG_H_

#define CAN_DEV_ERROR_DETECT        STD_ON
#define CAN_MAX_CONTROLLERS         1u
#define CAN_MAX_HARDWARE_OBJECTS    2u

#define CanConf_CanController_Can0  0u
#define CanConf_CanHardwareObject_Rx 0u
#define CanConf_CanHardwareObject_Tx 1u

extern const Can_ConfigType CanConfigData;

#endif /* CAN_CFG_H_ */
