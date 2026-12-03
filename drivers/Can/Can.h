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
 * Simulated Can driver of the gnulinux board.
 *
 * Each started controller is connected to a user-space CAN bus: a Unix
 * domain socket of type SOCK_SEQPACKET at
 *
 *     $ARC_CAN_SIM_DIR/<CanSimBusName>.sock   (ARC_CAN_SIM_DIR default /tmp)
 *
 * served by a broker that forwards every frame it receives to all other
 * connected nodes. One packet is one frame in Linux SocketCAN layout:
 * struct can_frame (16 bytes) for classic CAN, struct canfd_frame (72
 * bytes) for CAN FD, with CAN_EFF_FLAG set for an extended identifier.
 * No kernel module and no privilege is needed.
 *
 * Processing is polled: Can_MainFunction_Read delivers received frames,
 * Can_MainFunction_Write confirms sent ones and Can_MainFunction_Mode
 * indicates mode changes to CanIf. A controller whose bus socket cannot be
 * reached starts anyway and drops what it sends (each write is still
 * confirmed), so an ECU runs without a bus.
 */
#ifndef CAN_H_
#define CAN_H_

#include "Std_Types.h"
#include "Can_GeneralTypes.h"

#define CAN_VENDOR_ID               60u
#define CAN_MODULE_ID               80u
#define CAN_AR_RELEASE_MAJOR_VERSION 4u
#define CAN_AR_RELEASE_MINOR_VERSION 0u
#define CAN_AR_RELEASE_REVISION_VERSION 3u
#define CAN_SW_MAJOR_VERSION        1u
#define CAN_SW_MINOR_VERSION        0u
#define CAN_SW_PATCH_VERSION        0u

/* Development errors (Det) */
#define CAN_E_PARAM_POINTER         0x01u
#define CAN_E_PARAM_HANDLE          0x02u
#define CAN_E_PARAM_DLC             0x03u
#define CAN_E_PARAM_CONTROLLER      0x04u
#define CAN_E_UNINIT                0x05u
#define CAN_E_TRANSITION            0x06u

/* Service ids */
#define CAN_INIT_SERVICE_ID                 0x00u
#define CAN_MAINFUNCTION_WRITE_SERVICE_ID   0x01u
#define CAN_SETCONTROLLERMODE_SERVICE_ID    0x03u
#define CAN_WRITE_SERVICE_ID                0x06u
#define CAN_MAINFUNCTION_READ_SERVICE_ID    0x08u
#define CAN_MAINFUNCTION_MODE_SERVICE_ID    0x0cu

typedef enum {
    CAN_OBJECT_TYPE_RECEIVE,
    CAN_OBJECT_TYPE_TRANSMIT
} Can_ObjectTypeType;

/* A hardware object: a receive object takes every frame of its controller
 * (BASIC CAN; CanIf filters by identifier), a transmit object holds one
 * frame until Can_MainFunction_Write confirms it. */
typedef struct {
    Can_HwHandleType CanObjectId;
    Can_ObjectTypeType CanObjectType;
    uint8 CanControllerRef;
} Can_HardwareObjectType;

typedef struct {
    uint8 CanControllerId;
    /* Name of the simulated bus the controller joins */
    const char *CanSimBusName;
} Can_ControllerConfigType;

typedef struct {
    const Can_ControllerConfigType *CanController;
    uint8 CanControllerCount;
    const Can_HardwareObjectType *CanHardwareObject;
    uint16 CanHardwareObjectCount;
} Can_ConfigSetType;

typedef struct {
    const Can_ConfigSetType *CanConfigSet;
} Can_ConfigType;

/* The project's Can_Cfg.h: CAN_DEV_ERROR_DETECT, CAN_MAX_CONTROLLERS,
 * CAN_MAX_HARDWARE_OBJECTS and the configuration's name */
#include "Can_Cfg.h"

void Can_Init(const Can_ConfigType *Config);
void Can_DeInit(void);
void Can_GetVersionInfo(Std_VersionInfoType *versioninfo);
Can_ReturnType Can_SetControllerMode(uint8 Controller, Can_StateTransitionType Transition);
void Can_DisableControllerInterrupts(uint8 Controller);
void Can_EnableControllerInterrupts(uint8 Controller);
Can_ReturnType Can_CheckWakeup(uint8 Controller);
Can_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType *PduInfo);
void Can_MainFunction_Write(void);
void Can_MainFunction_Read(void);
void Can_MainFunction_BusOff(void);
void Can_MainFunction_Wakeup(void);
void Can_MainFunction_Mode(void);

#endif /* CAN_H_ */
