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

/* Com: Tx IPdu Speed with signal Speed, Rx IPdu Echo with signal Echo */
#ifndef COM_CFG_H_
#define COM_CFG_H_

#define COM_DEV_ERROR_DETECT                        STD_ON
#define COM_VERSION_INFO_API                        STD_OFF
#define COM_SIG_GATEWAY_ENABLE                      STD_OFF
#define COM_IPDU_COUNTING_ENABLE                    STD_OFF
#define COM_OSEKNM_SUPPORT                          STD_OFF

#define COM_MAX_BUFFER_SIZE                         4u
#define COM_MAX_N_IPDUS                             2u
#define COM_MAX_N_SIGNALS                           2u
#define COM_MAX_N_GROUP_SIGNALS                     0u
#define COM_N_SUPPORTED_IPDU_GROUPS                 1u
#define COM_MAX_N_SUPPORTED_GWSOURCE_DESCRIPTIONS   0u
#define COM_MAX_N_SUPPORTED_IPDU_COUNTERS           0u

/* Det error codes Com reports but leaves to the configuration */
#define COM_INVALID_PDU_ID                          0x04u
#define COM_E_TOO_MANY_IPDU                         0x05u

#endif /* COM_CFG_H_ */
