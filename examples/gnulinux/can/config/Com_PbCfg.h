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

/* Com handles */
#ifndef COM_PBCFG_H_
#define COM_PBCFG_H_

#define ComConf_ComIPdu_Speed               0u
#define ComConf_ComIPdu_Echo                1u

#define ComConf_ComSignal_Speed             0u
#define ComConf_ComSignal_Echo              1u

#define ComConf_ComIPduGroup_All            0u

#if !defined(COM_PBCFG_NO_CONFIG_DECL)
#include "Com_Types.h"
extern const Com_ConfigType ComConfiguration;
#endif

#endif /* COM_PBCFG_H_ */
