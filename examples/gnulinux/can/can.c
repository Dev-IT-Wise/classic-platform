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

/*
 * gnulinux CAN example: the whole stack Com, PduR, CanIf and the simulated
 * Can driver on the bus "can0". Every 100 ms the 10 ms task sends the
 * signal Speed in frame 0x100; it expects the bus peer to answer each one
 * with frame 0x101 carrying Speed + 1, read as the signal Echo. The process
 * exits 0 after five answered frames, or 1 when three seconds pass without
 * them (no peer on the bus).
 */
#include <stdio.h>
#include <stdlib.h>
#include "Os.h"
#include "Can.h"
#include "CanIf.h"
#include "PduR.h"
#include "Com.h"

void InitOS(void);

/* The PduR post-build configuration, in config/PduR_PbCfg.c */
extern const PduR_PBConfigType PduR_Config;

#define ROUND_TRIPS_WANTED  5u
#define RUNS_ALLOWED        300u

static unsigned int task10ms_runs;
static unsigned int round_trips;
static uint16 speed_sent;

static void stack_init(void)
{
    Com_IpduGroupVector groups;

    Can_Init(&CanConfigData);
    CanIf_Init(&CanIf_Config);
    PduR_Init(&PduR_Config);
    Com_Init(&ComConfiguration);

    (void)CanIf_SetControllerMode(CanIfConf_CanIfCtrlCfg_Can0, CANIF_CS_STARTED);
    Can_MainFunction_Mode();
    (void)CanIf_SetPduMode(CanIfConf_CanIfCtrlCfg_Can0, CANIF_SET_ONLINE);

    Com_ClearIpduGroupVector(groups);
    Com_SetIpduGroup(groups, ComConf_ComIPduGroup_All, TRUE);
    Com_IpduGroupControl(groups, TRUE);
}

/* Without the EcuM module, the application starts the OS itself */
void EcuM_Init(void)
{
    stack_init();
    InitOS();
    StartOS(OSDEFAULTAPPMODE);
}

/* LINUXOS calls these around every task switch */
void PRETASKHOOK(void)
{
}

void POSTTASKHOOK(void)
{
}

/* LINUXOS never runs OsIdle; it must exist with task id 0 */
void OsIdle(void)
{
    for (;;) {
    }
}

void Task10ms(void)
{
    uint16 echo = 0u;

    task10ms_runs++;

    Can_MainFunction_Read();
    Com_MainFunctionRx();

    (void)Com_ReceiveSignal(ComConf_ComSignal_Echo, &echo);
    if ((speed_sent != 0u) && (echo == (uint16)(speed_sent + 1u))) {
        round_trips++;
        printf("can: sent Speed %u, received Echo %u\n", (unsigned)speed_sent, (unsigned)echo);
        fflush(stdout);
        speed_sent = 0u;
        if (round_trips == ROUND_TRIPS_WANTED) {
            printf("can: %u round trips over the simulated bus\n", round_trips);
            fflush(stdout);
            exit(EXIT_SUCCESS);
        }
    }

    if ((task10ms_runs % 10u) == 0u) {
        speed_sent = (uint16)(1000u + task10ms_runs);
        (void)Com_SendSignal(ComConf_ComSignal_Speed, &speed_sent);
    }

    Com_MainFunctionTx();
    Can_MainFunction_Write();
    Can_MainFunction_Mode();

    if (task10ms_runs >= RUNS_ALLOWED) {
        printf("can: %u of %u round trips after %u runs\n",
               round_trips, ROUND_TRIPS_WANTED, task10ms_runs);
        fflush(stdout);
        exit(EXIT_FAILURE);
    }
    (void)TerminateTask();
}
