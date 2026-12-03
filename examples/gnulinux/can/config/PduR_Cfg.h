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

/* PduR: Com <-> CanIf, two routing paths */
#ifndef PDUR_CFG_H_
#define PDUR_CFG_H_

#define PDUR_DEV_ERROR_DETECT           STD_ON
#define PDUR_VERSION_INFO_API           STD_OFF
#define PDUR_ZERO_COST_OPERATION        STD_OFF
#define PDUR_MAX_NOF_ROUTING_PATH_GROUPS 0u

#define PDUR_COM_SUPPORT                STD_ON
#define PDUR_CANIF_SUPPORT              STD_ON
#define PDUR_DCM_SUPPORT                STD_OFF
#define PDUR_IPDUM_SUPPORT              STD_OFF
#define PDUR_SECOC_SUPPORT              STD_OFF
#define PDUR_CDDPDUR_SUPPORT            STD_OFF
#define PDUR_CDD_PDUR_SUPPORT           STD_OFF
#define PDUR_LDCOM_SUPPORT              STD_OFF
#define PDUR_CANNM_SUPPORT              STD_OFF
#define PDUR_CANTP_SUPPORT              STD_OFF
#define PDUR_LINIF_SUPPORT              STD_OFF
#define PDUR_LINTP_SUPPORT              STD_OFF
#define PDUR_CDD_LINSLV_SUPPORT         STD_OFF
#define PDUR_SOAD_SUPPORT               STD_OFF
#define PDUR_DOIP_SUPPORT               STD_OFF
#define PDUR_UDPNM_SUPPORT              STD_OFF
#define PDUR_FRIF_SUPPORT               STD_OFF
#define PDUR_FRNM_SUPPORT               STD_OFF
#define PDUR_FRTP_SUPPORT               STD_OFF
#define PDUR_J1939TP_SUPPORT            STD_OFF

#include "PduR_PbCfg.h"

#endif /* PDUR_CFG_H_ */
