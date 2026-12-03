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

#include "PduR.h"

/* No TP routing and no gateway: PduR needs no buffers */
const PduR_RamBufCfgType PduR_RamBufCfg = {
    .TpBuffers = NULL,
    .TpRouteBuffers = NULL,
    .TxBuffers = NULL,
    .NTpBuffers = 0u,
    .NTpRouteBuffers = 0u,
    .NTxBuffers = 0u,
};
