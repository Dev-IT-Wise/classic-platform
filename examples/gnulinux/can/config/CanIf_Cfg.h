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

/* CanIf: one channel on controller 0, Tx PDU Speed (0x100), Rx PDU Echo (0x101) */
#ifndef CANIF_CFG_H_
#define CANIF_CFG_H_

#include "Can.h"

/* CanIf channels: index into CanIf_Config.Arc_ChannelConfig */
typedef uint8 CanIf_Arc_ChannelIdType;

#include "CanIf_ConfigTypes.h"

#define CANIF_PUBLIC_DEV_ERROR_DETECT               STD_ON
#define CANIF_PUBLIC_VERSION_INFO_API               STD_OFF
#define CANIF_PUBLIC_CANCEL_TRANSMIT_SUPPORT        STD_OFF
#define CANIF_PUBLIC_CHANGE_BAUDRATE_SUPPORT        STD_OFF
#define CANIF_PUBLIC_PN_SUPPORT                     STD_OFF
#define CANIF_PUBLIC_READRXPDU_DATA_API             STD_OFF
#define CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API    STD_OFF
#define CANIF_PUBLIC_READTXPDU_NOTIFY_STATUS_API    STD_OFF
#define CANIF_READRXPDU_NOTIF_STATUS_API            STD_OFF
#define CANIF_READTXPDU_NOTIFY_STATUS_API           STD_OFF
#define CANIF_CANPDUID_READDATA_API                 STD_OFF
#define CANIF_PUBLIC_SETDYNAMICTXID_API             STD_OFF
#define CANIF_PUBLIC_TX_BUFFERING                   STD_OFF
#define CANIF_PUBLIC_TXCONFIRM_POLLING_SUPPORT      STD_OFF
#define CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API    STD_OFF
#define CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_SUPPORT STD_OFF
#define CANIF_PUBLIC_WAKEUP_CHECK_VALID_BY_NM       STD_OFF
#define CANIF_CTRLDRV_TX_CANCELLATION               STD_OFF
#define CANIF_CTRL_WAKEUP_SUPPORT                   STD_OFF
#define CANIF_TRCV_WAKEUP_SUPPORT                   STD_OFF
#define CANIF_ARC_TRANSCEIVER_API                   STD_OFF
#define CANIF_ARC_RUNTIME_PDU_CONFIGURATION         STD_OFF
#define CANIF_OSEKNM_SUPPORT                        STD_OFF
#define CANIF_CANFD_SUPPORT                         STD_ON
#define CANIF_PRIVATE_DLC_CHECK                     STD_ON
#define CANIF_PRIVATE_SUPPORT_TTCAN                 STD_OFF
#define CANIF_PRIVATE_SOFTWARE_FILTER_TYPE_LINEAR

#define CANIF_CHANNEL_CNT                           1u
#define CANIF_TRANSCEIVER_CHANNEL_CNT               0u
#define CANIF_NUM_TX_LPDU                           1u
#define CANIF_NUM_RX_LPDU                           1u
#define CANIF_NUMBER_OF_TXBUFFERS                   1u
#define CANIF_ARC_MAX_NOF_TX_BUFFERS                1u
#define CANIF_ARC_MAX_NUM_LPDU_TX_BUF               1u

/* A Can hardware object that is no CanIf HRH */
#define NO_CANIF_HRH                                0xFFFFu

#define CanIfConf_CanIfCtrlCfg_Can0                 0u
#define CanIfConf_CanIfTxPduCfg_Speed               0u
#define CanIfConf_CanIfRxPduCfg_Echo                0u

extern const CanIf_ConfigType CanIf_Config;

#endif /* CANIF_CFG_H_ */
