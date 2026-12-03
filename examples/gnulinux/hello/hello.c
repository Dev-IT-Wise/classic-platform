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
 * gnulinux hello example: a 10 ms task activated by a cyclic alarm on the
 * LINUXOS port. It prints every 100th run, about once a second.
 */
#include <stdio.h>
#include "Os.h"

void InitOS(void);

static unsigned int task10ms_runs;

/* Without the EcuM module, the application starts the OS itself */
void EcuM_Init(void)
{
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
    task10ms_runs++;
    if ((task10ms_runs == 1U) || ((task10ms_runs % 100U) == 0U)) {
        printf("hello: Task10ms ran %u times\n", task10ms_runs);
        fflush(stdout);
    }
    (void)TerminateTask();
}
