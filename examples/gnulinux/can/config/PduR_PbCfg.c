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
#include "CanIf.h"
#include "Com_PbCfg.h"

static const PduRDestPdu_type speedToCanIf = {
    .DataProvision = PDUR_DIRECT,
    .DestPduId = CanIfConf_CanIfTxPduCfg_Speed,
    .TxBufferId = 0u,
    .DestModule = ARC_PDUR_CANIF,
    .NofGroupRefs = 0u,
    .RoutingPathGroupRefs = NULL,
};

static const PduRDestPdu_type echoToCom = {
    .DataProvision = PDUR_NO_PROVISION,
    .DestPduId = ComConf_ComIPdu_Echo,
    .TxBufferId = 0u,
    .DestModule = ARC_PDUR_COM,
    .NofGroupRefs = 0u,
    .RoutingPathGroupRefs = NULL,
};

static const PduRDestPdu_type * const speedDests[] = { &speedToCanIf, NULL };
static const PduRDestPdu_type * const echoDests[] = { &echoToCom, NULL };

static const PduRRoutingPath_type speedPath = {
    .PduRTpThreshld = 0u,
    .PduRDefaultValue = { .PduR_Arc_Dummy = 0u, .PduRDefaultValueElement = NULL },
    .SrcPduId = ComConf_ComIPdu_Speed,
    .SrcModule = ARC_PDUR_COM,
    .PduRDestPdus = speedDests,
    .PduRDestinatnNum = 1u,
    .PduRDirectGateway = FALSE,
};

static const PduRRoutingPath_type echoPath = {
    .PduRTpThreshld = 0u,
    .PduRDefaultValue = { .PduR_Arc_Dummy = 0u, .PduRDefaultValueElement = NULL },
    .SrcPduId = CanIfConf_CanIfRxPduCfg_Echo,
    .SrcModule = ARC_PDUR_CANIF,
    .PduRDestPdus = echoDests,
    .PduRDestinatnNum = 1u,
    .PduRDirectGateway = FALSE,
};

static const PduRRoutingPath_type * const routingPaths[] = { &speedPath, &echoPath, NULL };

const PduR_PBConfigType PduR_Config = {
    .RoutingPaths = routingPaths,
    .NRoutingPaths = 2u,
    .PduRConfigurationId = 0u,
    .DefaultValues = NULL,
    .DefaultValueLengths = NULL,
    .NofRoutingPathGroups = 0u,
    .RoutingPathGroups = NULL,
};
