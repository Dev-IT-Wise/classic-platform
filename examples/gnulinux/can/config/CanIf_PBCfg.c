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
#include "PduR_PbCfg.h"


static const CanIf_HthConfigType canIfHths[] = {
    { .CanIfHthType = CANIF_HANDLE_TYPE_BASIC,
      .CanIfCanControllerIdRef = CanIfConf_CanIfCtrlCfg_Can0,
      .CanIfHthIdSymRef = CanConf_CanHardwareObject_Tx },
};

static const CanIf_RxPduConfigType canIfRxPdus[] = {
    { .CanIfCanRxPduLowerCanId = 0x101u, .CanIfCanRxPduUpperCanId = 0x101u,
      .CanIfUserRxIndication = 0u,
      .CanIfCanRxPduId = PduRConf_PduRSrcPdu_Echo,
      .CanIfCanRxPduDlc = 2u, .CanIdIsExtended = FALSE },
};

static const CanIf_HrhConfigType canIfHrhs[] = {
    { .CanIfHrhType = CANIF_HANDLE_TYPE_BASIC, .CanIfSoftwareFilterHrh = TRUE,
      .CanIfHrhCanCtrlIdRef = CanIfConf_CanIfCtrlCfg_Can0,
      .CanIfHrhRangeConfig = NULL,
      .RxPduList = canIfRxPdus, .NofRxPdus = 1u },
};

/* Can hardware object id -> CanIf HRH index */
static const uint16 canHohToCanIfHrh[] = { 0u, NO_CANIF_HRH };

static const CanIf_InitHohConfigType canIfHoh = {
    .CanIfHrhConfig = canIfHrhs,
    .CanIfHthConfig = canIfHths,
    .CanHohToCanIfHrhMap = canHohToCanIfHrh,
    .HrhListSize = 2u,
};

static const CanIf_TxBufferConfigType canIfTxBuffers[] = {
    { .CanIfBufferHthRef = &canIfHths[0], .CanIfBufferSize = 0u, .CanIf_Arc_BufferId = 0u },
};

static const CanIf_TxPduConfigType canIfTxPdus[] = {
    { .CanIfTxPduBufferRef = &canIfTxBuffers[0],
      .CanIfUserTxConfirmation = 0u,
      .CanIfCanTxPduIdCanId = 0x100u,
      .CanIfTxPduId = PduRConf_PduRSrcPdu_Speed,
      .CanIfTxPduIdCanIdType = CANIF_CAN_ID_TYPE_11,
      .CanIfCanTxPduType = CANIF_PDU_TYPE_STATIC,
      .CanIfCanTxPduIdDlc = 2u,
      .CanIfTxPduPnFilterEnable = FALSE },
};

static const CanIf_InitConfigType canIfInit = {
    .CanIfConfigSet = 0u,
    .CanIfNumberOfCanRxPduIds = 1u,
    .CanIfNumberOfCanTXPduIds = 1u,
    .CanIfNumberOfDynamicCanTXPduIds = 0u,
    .CanIfNumberOfTxBuffers = 1u,
    .CanIfBufferCfgPtr = canIfTxBuffers,
    .CanIfHohConfigPtr = &canIfHoh,
    .CanIfRxPduConfigPtr = canIfRxPdus,
    .CanIfTxPduConfigPtr = canIfTxPdus,
};

static const CanIf_TxBufferConfigType * const canIfChannelBuffers[] = { &canIfTxBuffers[0] };

static const CanIf_Arc_ChannelConfigType canIfChannels[] = {
    { .TxBufferRefList = canIfChannelBuffers, .RxPduList = canIfRxPdus, .NofRxPdus = 1u,
      .CanIfCtrlWakeUpSrc = 0u, .CanControllerId = CanConf_CanController_Can0,
      .NofTxBuffers = 1u, .CanIfCtrlWakeUpSupport = FALSE, .CanIfCtrlPnFilterSet = FALSE },
};

const CanIf_ConfigType CanIf_Config = {
    .InitConfig = &canIfInit,
    .CanIfTransceiverConfig = NULL,
    .Arc_ChannelConfig = canIfChannels,
};
