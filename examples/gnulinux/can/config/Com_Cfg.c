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

#include "Com.h"

/* No callouts and no notifications are configured: one NULL entry each */
const ComRxIPduCalloutType ComRxIPduCallouts[] = { NULL };
const ComTxIPduCalloutType ComTxIPduCallouts[] = { NULL };
const ComTxIPduCalloutType ComTriggerTransmitIPduCallouts[] = { NULL };
const ComNotificationCalloutType ComNotificationCallouts[] = { NULL };
