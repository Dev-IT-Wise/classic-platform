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
 * Types shared by the Can driver, CanIf and CanTrcv (AUTOSAR 4.0.3
 * Can_GeneralTypes.h), for the simulated Can driver of the gnulinux board.
 */
#ifndef CAN_GENERALTYPES_H_
#define CAN_GENERALTYPES_H_

#include "ComStack_Types.h"

/* A CAN identifier. Bit 31 set: extended (29-bit) identifier; bit 30 set:
 * CAN FD frame (AUTOSAR 4.3 CAN416, as CanIf sets them). */
typedef uint32 Can_IdType;

/* A hardware object handle (HRH or HTH): CanObjectId of the configuration */
typedef uint16 Can_HwHandleType;

typedef struct {
    PduIdType swPduHandle;
    uint8 length;
    Can_IdType id;
    uint8 *sdu;
} Can_PduType;

typedef struct {
    Can_IdType CanId;
    Can_HwHandleType Hoh;
    uint8 ControllerId;
} Can_HwType;

typedef enum {
    CAN_T_START,
    CAN_T_STOP,
    CAN_T_SLEEP,
    CAN_T_WAKEUP
} Can_StateTransitionType;

typedef enum {
    CAN_OK,
    CAN_NOT_OK,
    CAN_BUSY
} Can_ReturnType;

/* ArcCore extension: the error a driver reports to CanIf. The simulated
 * bus has no error states, so the driver never reports one. */
typedef uint32 Can_Arc_ErrorType;

#endif /* CAN_GENERALTYPES_H_ */
