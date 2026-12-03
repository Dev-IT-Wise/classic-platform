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

#include "CanIf.h"
#include "PduR_CanIf.h"

/* Upper layers by index (CanIfUserRxIndication, CanIfUserTxConfirmation) */
const CanIfUserRxIndicationType CanIfUserRxIndications[] = {
    PduR_CanIfRxIndication,
};

const CanIfUserTxConfirmationType CanIfUserTxConfirmations[] = {
    PduR_CanIfTxConfirmation,
};

const CanIf_DispatchConfigType CanIfDispatchConfig = {
    .CanIfBusOffNotification = NULL,
    .CanIfWakeUpNotification = NULL,
    .CanIfWakeupValidNotification = NULL,
    .CanIfControllerModeIndication = NULL,
    .CanIfErrorNotificaton = NULL,
};
