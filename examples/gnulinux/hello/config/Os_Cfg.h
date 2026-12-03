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
 * Os configuration of the gnulinux hello example (LINUXOS).
 * Written by hand: one OsIdle task, one 10 ms task, one counter driven by
 * the OS tick and one cyclic alarm.
 */
#ifndef OS_CFG_H_
#define OS_CFG_H_


#define OS_NUM_CORES                    1
#define OS_CORE_0_MAIN_APPLICATION      APPLICATION_ID_OsApplication

/* Applications: the headers compile only with OS_USE_APPLICATIONS on */
#define OS_USE_APPLICATIONS             STD_ON
#define APPLICATION_ID_OsApplication    ((ApplicationType)0)
#define OS_APPLICATION_CNT              1

/* Tasks */
#define TASK_ID_OsIdle                  ((TaskType)0)
#define TASK_ID_Task10ms                ((TaskType)1)
#define OS_TASK_CNT                     2

void OsIdle(void);
void Task10ms(void);

/* Counters */
#define COUNTER_ID_OsTick               ((CounterType)0)
#define OS_COUNTER_CNT                  1
#define OSMAXALLOWEDVALUE_OsTick        0xFFFFUL
#define OSTICKSPERBASE_OsTick           1UL
#define OSMINCYCLE_OsTick               1UL
#define OS_TICKS2NS_OsTick(_ticks)      ((_ticks) * 1000000UL)
#define OS_TICKS2US_OsTick(_ticks)      ((_ticks) * 1000UL)
#define OS_TICKS2MS_OsTick(_ticks)      (_ticks)
#define OS_TICKS2SEC_OsTick(_ticks)     ((_ticks) / 1000UL)

/* Alarms */
#define ALARM_ID_Alarm10ms              ((AlarmType)0)
#define OS_ALARM_CNT                    1

/* Unused object kinds */
#define OS_RESOURCE_CNT                 0
#define OS_LINKED_RESOURCE_CNT          0
#define OS_SCHTBL_CNT                   0
#define OS_ISR_CNT                      0
#define OS_ISR2_CNT                     0
#define OS_ISR_MAX_CNT                  10
#define OS_SPINLOCK_CNT                 0
#define OS_MESSAGE_CNT                  0
#define OS_EVENTS_CNT                   0
#define OS_SERVICE_CNT                  0

/* Scalability class 1, standard status, no hooks but pre/post task */
#define OS_SC1                          STD_ON
#define OS_SC2                          STD_OFF
#define OS_SC3                          STD_OFF
#define OS_SC4                          STD_OFF
#define OS_STATUS_STANDARD              STD_ON
#define OS_STATUS_EXTENDED              STD_OFF
#define OS_USE_GET_SERVICE_ID           STD_ON
#define OS_USE_PARAMETER_ACCESS         STD_ON
#define OS_RES_SCHEDULER                STD_ON
#define OS_STACK_MONITORING             STD_OFF
#define OS_STARTUP_HOOK                 STD_OFF
#define OS_SHUTDOWN_HOOK                STD_OFF
#define OS_ERROR_HOOK                   STD_OFF
#define OS_PROTECTION_HOOK              STD_OFF
#define OS_PRE_TASK_HOOK                STD_ON
#define OS_POST_TASK_HOOK               STD_ON

#endif /* OS_CFG_H_ */
