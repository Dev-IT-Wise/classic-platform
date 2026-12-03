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

#include "Can.h"

static const Can_ControllerConfigType canControllers[] = {
    { .CanControllerId = CanConf_CanController_Can0, .CanSimBusName = "can0" },
};

static const Can_HardwareObjectType canHardwareObjects[] = {
    { .CanObjectId = CanConf_CanHardwareObject_Rx, .CanObjectType = CAN_OBJECT_TYPE_RECEIVE,
      .CanControllerRef = CanConf_CanController_Can0 },
    { .CanObjectId = CanConf_CanHardwareObject_Tx, .CanObjectType = CAN_OBJECT_TYPE_TRANSMIT,
      .CanControllerRef = CanConf_CanController_Can0 },
};

static const Can_ConfigSetType canConfigSet = {
    .CanController = canControllers,
    .CanControllerCount = 1u,
    .CanHardwareObject = canHardwareObjects,
    .CanHardwareObjectCount = 2u,
};

const Can_ConfigType CanConfigData = {
    .CanConfigSet = &canConfigSet,
};
