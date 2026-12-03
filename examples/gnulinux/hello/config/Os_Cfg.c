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
 * Os configuration tables of the gnulinux hello example (LINUXOS).
 */
#include "Os.h"
#include "os_i.h"
#include "os_config_macros.h"

/* The counter that the OS tick drives, and the tick frequency in Hz */
CounterType Os_Arc_OsTickCounter = COUNTER_ID_OsTick;
OsTickType OsTickFreq = 1000;

/* Application */
const OsAppConstType Os_AppConst[OS_APPLICATION_CNT] = {
    {
        .appId = APPLICATION_ID_OsApplication,
        .name = "OsApplication",
        .trusted = 1,
        .core = 0,
    },
};

/* Counters */
GEN_COUNTER_HEAD = {
    {
        .name = "OsTick",
        .type = COUNTER_TYPE_HARD,
        .unit = COUNTER_UNIT_NANO,
        .alarm_base = {
            .maxallowedvalue = OSMAXALLOWEDVALUE_OsTick,
            .tickperbase = OSTICKSPERBASE_OsTick,
            .mincycle = OSMINCYCLE_OsTick,
        },
        .applOwnerId = APPLICATION_ID_OsApplication,
        .accessingApplMask = 1UL,
        .val = 0,
        .driver = NULL_PTR,
    },
};

/* Alarms */
static const OsAlarmAutostartType Os_AlarmAutoStart_Alarm10ms = {
    .autostartType = ALARM_AUTOSTART_RELATIVE,
    .alarmTime = 10,
    .cycleTime = 10,
    .appModeRef = OSDEFAULTAPPMODE,
};

GEN_ALARM_HEAD = {
    {
        .name = "Alarm10ms",
        .counter = &counter_list[COUNTER_ID_OsTick],
        .counter_id = COUNTER_ID_OsTick,
        .autostartPtr = &Os_AlarmAutoStart_Alarm10ms,
        .action = {
            .type = ALARM_ACTION_ACTIVATETASK,
            .task_id = TASK_ID_Task10ms,
            .event_id = 0,
            .counter_id = 0,
        },
        .applOwnerId = APPLICATION_ID_OsApplication,
        .accessingApplMask = 1UL,
    },
};

/* Tasks */
static uint8 stack_OsIdle[2048];
static uint8 stack_Task10ms[2048];

GEN_TASK_HEAD = {
    {
        .pid = TASK_ID_OsIdle,
        .name = "OsIdle",
        .entry = OsIdle,
        .prio = 0,
        .proc_type = PROC_BASIC,
        .stack = { .size = sizeof stack_OsIdle, .top = stack_OsIdle },
        .autostart = 1,
        .resourceIntPtr = NULL_PTR,
        .scheduling = FULL,
        .resourceAccess = 0,
        .activationLimit = 1,
        .applOwnerId = APPLICATION_ID_OsApplication,
        .accessingApplMask = 1UL,
    },
    {
        .pid = TASK_ID_Task10ms,
        .name = "Task10ms",
        .entry = Task10ms,
        .prio = 1,
        .proc_type = PROC_BASIC,
        .stack = { .size = sizeof stack_Task10ms, .top = stack_Task10ms },
        .autostart = 0,
        .resourceIntPtr = NULL_PTR,
        .scheduling = FULL,
        .resourceAccess = 0,
        .activationLimit = 1,
        .applOwnerId = APPLICATION_ID_OsApplication,
        .accessingApplMask = 1UL,
    },
};
