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
#include "PduR_PbCfg.h"

static const uint16 speedInit = 0u;
static const uint16 echoInit = 0u;

static const ComIPduGroup_type comIPduGroups[] = {
    { .ComIPduGroupHandleId = ComConf_ComIPduGroup_All, .Com_Arc_EOL = 0u },
    { .ComIPduGroupHandleId = 0u, .Com_Arc_EOL = 1u },
};

static const ComIPduGroup_type speedGroupRefs[] = {
    { .ComIPduGroupHandleId = ComConf_ComIPduGroup_All, .Com_Arc_EOL = 0u },
    { .ComIPduGroupHandleId = 0u, .Com_Arc_EOL = 1u },
};

static const ComIPduGroup_type echoGroupRefs[] = {
    { .ComIPduGroupHandleId = ComConf_ComIPduGroup_All, .Com_Arc_EOL = 0u },
    { .ComIPduGroupHandleId = 0u, .Com_Arc_EOL = 1u },
};

#define SIGNAL_DEFAULTS \
    .ComErrorNotification = COM_NO_FUNCTION_CALLOUT, \
    .ComFirstTimeoutFactor = 0u, \
    .ComNotification = COM_NO_FUNCTION_CALLOUT, \
    .ComRxDataTimeoutAction = COM_TIMEOUT_DATA_ACTION_NONE, \
    .ComSignalEndianess = COM_LITTLE_ENDIAN, \
    .ComSignalType = COM_UINT16, \
    .ComTimeoutFactor = 0u, \
    .ComTimeoutNotification = COM_NO_FUNCTION_CALLOUT, \
    .ComUpdateBitPosition = 0u, \
    .ComSignalArcUseUpdateBit = FALSE, \
    .Com_Arc_IsSignalGroup = FALSE, \
    .ComGroupSignal = NULL, \
    .Com_Arc_ShadowBuffer_Mask = NULL, \
    .ComOsekNmNetId = 0u, \
    .ComOsekNmNodeId = 0u, \
    .ComSigGwRoutingReq = FALSE

static const ComSignal_type comSignals[] = {
    { .ComBitPosition = 0u, .ComEndBitPosition = 15u, .ComBitSize = 16u,
      .ComHandleId = ComConf_ComSignal_Speed, .ComSignalInitValue = &speedInit,
      .ComTransferProperty = COM_TRIGGERED, .ComIPduHandleId = ComConf_ComIPdu_Speed,
      SIGNAL_DEFAULTS, .Com_Arc_EOL = 0u },
    { .ComBitPosition = 0u, .ComEndBitPosition = 15u, .ComBitSize = 16u,
      .ComHandleId = ComConf_ComSignal_Echo, .ComSignalInitValue = &echoInit,
      .ComTransferProperty = COM_PENDING, .ComIPduHandleId = ComConf_ComIPdu_Echo,
      SIGNAL_DEFAULTS, .Com_Arc_EOL = 0u },
    { .ComHandleId = 0u, .Com_Arc_EOL = 1u },
};

static const ComSignal_type * const speedSignals[] = { &comSignals[0], NULL };
static const ComSignal_type * const echoSignals[] = { &comSignals[1], NULL };

#define TX_MODE_DIRECT { .ComTxModeMode = COM_DIRECT, .ComTxModeNumberOfRepetitions = 0u, \
    .ComTxModeRepetitionPeriodFactor = 0u, .ComTxModeTimeOffsetFactor = 0u, \
    .ComTxModeTimePeriodFactor = 0u }
#define TX_MODE_NONE { .ComTxModeMode = COM_NONE, .ComTxModeNumberOfRepetitions = 0u, \
    .ComTxModeRepetitionPeriodFactor = 0u, .ComTxModeTimeOffsetFactor = 0u, \
    .ComTxModeTimePeriodFactor = 0u }

static const ComIPdu_type comIPdus[] = {
    { .ComRxIPduCallout = COM_NO_FUNCTION_CALLOUT,
      .ComTxIPduCallout = COM_NO_FUNCTION_CALLOUT,
      .ComTriggerTransmitIPduCallout = COM_NO_FUNCTION_CALLOUT,
      .ArcIPduOutgoingId = PduRConf_PduRSrcPdu_Speed,
      .ComIPduSignalProcessing = COM_IMMEDIATE,
      .ComIPduSize = 2u,
      .ComIPduDirection = COM_SEND,
      .ComIPduGroupRefs = speedGroupRefs,
      .ComTxIPdu = { .ComTxIPduMinimumDelayFactor = 0u, .ComTxIPduClearUpdateBit = TRANSMIT,
                     .ComTxIPduUnusedAreasDefault = 0u,
                     .ComTxModeTrue = TX_MODE_DIRECT, .ComTxModeFalse = TX_MODE_NONE },
      .ComIPduSignalRef = speedSignals,
      .ComIPduDynSignalRef = NULL,
      .ComIpduCounterRef = NULL,
      .ComIPduGwRoutingReq = FALSE,
      .ComIPduGwMapSigDescHandle = NULL,
      .Com_Arc_EOL = 0u },
    { .ComRxIPduCallout = COM_NO_FUNCTION_CALLOUT,
      .ComTxIPduCallout = COM_NO_FUNCTION_CALLOUT,
      .ComTriggerTransmitIPduCallout = COM_NO_FUNCTION_CALLOUT,
      .ArcIPduOutgoingId = 0u,
      .ComIPduSignalProcessing = COM_IMMEDIATE,
      .ComIPduSize = 2u,
      .ComIPduDirection = COM_RECEIVE,
      .ComIPduGroupRefs = echoGroupRefs,
      .ComTxIPdu = { .ComTxIPduMinimumDelayFactor = 0u, .ComTxIPduClearUpdateBit = TRANSMIT,
                     .ComTxIPduUnusedAreasDefault = 0u,
                     .ComTxModeTrue = TX_MODE_NONE, .ComTxModeFalse = TX_MODE_NONE },
      .ComIPduSignalRef = echoSignals,
      .ComIPduDynSignalRef = NULL,
      .ComIpduCounterRef = NULL,
      .ComIPduGwRoutingReq = FALSE,
      .ComIPduGwMapSigDescHandle = NULL,
      .Com_Arc_EOL = 0u },
    { .ComIPduSignalRef = NULL, .Com_Arc_EOL = 1u },
};

const Com_ConfigType ComConfiguration = {
    .ComConfigurationId = 1u,
    .ComNofIPdus = 2u,
    .ComNofSignals = 2u,
    .ComNofGroupSignals = 0u,
    .ComGwMappingRef = NULL,
    .ComIPdu = comIPdus,
    .ComIPduGroup = comIPduGroups,
    .ComSignal = comSignals,
    .ComGroupSignal = NULL,
    .ComGwSrcDesc = NULL,
    .ComGwDestnDesc = NULL,
};
