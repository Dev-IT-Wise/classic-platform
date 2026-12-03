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
 * Simulated Can driver of the gnulinux board: see Can.h for the bus.
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <linux/can.h>

#include "Can.h"
#include "CanIf_Types.h"
#include "CanIf_Cbk.h"
#if (CAN_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#define CAN_DET(_api, _err) (void)Det_ReportError(CAN_MODULE_ID, 0u, (_api), (_err))
#else
#define CAN_DET(_api, _err)
#endif

#define EXT_ID_BIT (1ul << 31)
#define FD_BIT     (1ul << 30)
#define NO_PDU     0xFFFFu

typedef enum {
    CTRL_UNINIT,
    CTRL_STOPPED,
    CTRL_STARTED,
    CTRL_SLEEP
} CtrlStateType;

typedef struct {
    CtrlStateType state;
    int fd;                 /* bus socket, -1 without a bus */
    boolean indicate;       /* a mode change waits for Can_MainFunction_Mode */
    boolean warned;
} CtrlType;

static const Can_ConfigSetType *canCfg = NULL;
static CtrlType ctrl[CAN_MAX_CONTROLLERS];
/* Per hardware object: the PDU handle waiting for its tx confirmation */
static PduIdType pendingTx[CAN_MAX_HARDWARE_OBJECTS];

static const Can_HardwareObjectType *findHoh(Can_HwHandleType id)
{
    uint16 i;
    for (i = 0u; i < canCfg->CanHardwareObjectCount; i++) {
        if (canCfg->CanHardwareObject[i].CanObjectId == id) {
            return &canCfg->CanHardwareObject[i];
        }
    }
    return NULL;
}

static sint16 ctrlIndex(uint8 controller)
{
    uint8 i;
    for (i = 0u; i < canCfg->CanControllerCount; i++) {
        if (canCfg->CanController[i].CanControllerId == controller) {
            return (sint16)i;
        }
    }
    return -1;
}

static void busConnect(uint8 idx)
{
    struct sockaddr_un addr;
    const char *dir = getenv("ARC_CAN_SIM_DIR");
    int fd;

    if ((dir == NULL) || (dir[0] == '\0')) {
        dir = "/tmp";
    }
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    (void)snprintf(addr.sun_path, sizeof(addr.sun_path), "%s/%s.sock", dir,
                   canCfg->CanController[idx].CanSimBusName);
    fd = socket(AF_UNIX, SOCK_SEQPACKET | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
    if ((fd >= 0) && (connect(fd, (struct sockaddr *)&addr, sizeof(addr)) != 0)) {
        (void)close(fd);
        fd = -1;
    }
    if ((fd < 0) && !ctrl[idx].warned) {
        fprintf(stderr, "Can: no bus at %s, frames of controller %u are dropped\n",
                addr.sun_path, (unsigned)canCfg->CanController[idx].CanControllerId);
        ctrl[idx].warned = TRUE;
    }
    ctrl[idx].fd = fd;
}

static void busClose(uint8 idx)
{
    if (ctrl[idx].fd >= 0) {
        (void)close(ctrl[idx].fd);
        ctrl[idx].fd = -1;
    }
}

void Can_Init(const Can_ConfigType *Config)
{
    uint16 i;

    if ((Config == NULL) || (Config->CanConfigSet == NULL)) {
        CAN_DET(CAN_INIT_SERVICE_ID, CAN_E_PARAM_POINTER);
        return;
    }
    canCfg = Config->CanConfigSet;
    for (i = 0u; i < CAN_MAX_CONTROLLERS; i++) {
        ctrl[i].state = CTRL_STOPPED;
        ctrl[i].fd = -1;
        ctrl[i].indicate = FALSE;
        ctrl[i].warned = FALSE;
    }
    for (i = 0u; i < CAN_MAX_HARDWARE_OBJECTS; i++) {
        pendingTx[i] = NO_PDU;
    }
}

void Can_DeInit(void)
{
    uint8 i;
    if (canCfg == NULL) {
        return;
    }
    for (i = 0u; i < canCfg->CanControllerCount; i++) {
        busClose(i);
        ctrl[i].state = CTRL_UNINIT;
    }
    canCfg = NULL;
}

void Can_GetVersionInfo(Std_VersionInfoType *versioninfo)
{
    if (versioninfo != NULL) {
        versioninfo->vendorID = CAN_VENDOR_ID;
        versioninfo->moduleID = CAN_MODULE_ID;
        versioninfo->sw_major_version = CAN_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = CAN_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = CAN_SW_PATCH_VERSION;
    }
}

Can_ReturnType Can_SetControllerMode(uint8 Controller, Can_StateTransitionType Transition)
{
    sint16 idx;
    CtrlType *c;

    if (canCfg == NULL) {
        CAN_DET(CAN_SETCONTROLLERMODE_SERVICE_ID, CAN_E_UNINIT);
        return CAN_NOT_OK;
    }
    idx = ctrlIndex(Controller);
    if (idx < 0) {
        CAN_DET(CAN_SETCONTROLLERMODE_SERVICE_ID, CAN_E_PARAM_CONTROLLER);
        return CAN_NOT_OK;
    }
    c = &ctrl[idx];
    switch (Transition) {
    case CAN_T_START:
        if (c->state != CTRL_STOPPED) {
            CAN_DET(CAN_SETCONTROLLERMODE_SERVICE_ID, CAN_E_TRANSITION);
            return CAN_NOT_OK;
        }
        busConnect((uint8)idx);
        c->state = CTRL_STARTED;
        break;
    case CAN_T_STOP:
        if ((c->state != CTRL_STARTED) && (c->state != CTRL_STOPPED)) {
            CAN_DET(CAN_SETCONTROLLERMODE_SERVICE_ID, CAN_E_TRANSITION);
            return CAN_NOT_OK;
        }
        busClose((uint8)idx);
        c->state = CTRL_STOPPED;
        break;
    case CAN_T_SLEEP:
        if ((c->state != CTRL_STOPPED) && (c->state != CTRL_SLEEP)) {
            CAN_DET(CAN_SETCONTROLLERMODE_SERVICE_ID, CAN_E_TRANSITION);
            return CAN_NOT_OK;
        }
        c->state = CTRL_SLEEP;
        break;
    case CAN_T_WAKEUP:
        if ((c->state != CTRL_SLEEP) && (c->state != CTRL_STOPPED)) {
            CAN_DET(CAN_SETCONTROLLERMODE_SERVICE_ID, CAN_E_TRANSITION);
            return CAN_NOT_OK;
        }
        c->state = CTRL_STOPPED;
        break;
    default:
        CAN_DET(CAN_SETCONTROLLERMODE_SERVICE_ID, CAN_E_TRANSITION);
        return CAN_NOT_OK;
    }
    c->indicate = TRUE;
    return CAN_OK;
}

/* The simulated controller has no interrupts: processing is polled */
void Can_DisableControllerInterrupts(uint8 Controller)
{
    (void)Controller;
}

void Can_EnableControllerInterrupts(uint8 Controller)
{
    (void)Controller;
}

Can_ReturnType Can_CheckWakeup(uint8 Controller)
{
    (void)Controller;
    return CAN_NOT_OK;
}

Can_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType *PduInfo)
{
    const Can_HardwareObjectType *hoh;
    sint16 idx;
    struct canfd_frame frame;
    size_t size;
    boolean fd;

    if (canCfg == NULL) {
        CAN_DET(CAN_WRITE_SERVICE_ID, CAN_E_UNINIT);
        return CAN_NOT_OK;
    }
    if ((PduInfo == NULL) || ((PduInfo->sdu == NULL) && (PduInfo->length > 0u))) {
        CAN_DET(CAN_WRITE_SERVICE_ID, CAN_E_PARAM_POINTER);
        return CAN_NOT_OK;
    }
    hoh = findHoh(Hth);
    if ((hoh == NULL) || (hoh->CanObjectType != CAN_OBJECT_TYPE_TRANSMIT) ||
        (Hth >= CAN_MAX_HARDWARE_OBJECTS)) {
        CAN_DET(CAN_WRITE_SERVICE_ID, CAN_E_PARAM_HANDLE);
        return CAN_NOT_OK;
    }
    fd = ((PduInfo->id & FD_BIT) != 0u) ? TRUE : FALSE;
    if (PduInfo->length > (fd ? CANFD_MAX_DLEN : CAN_MAX_DLEN)) {
        CAN_DET(CAN_WRITE_SERVICE_ID, CAN_E_PARAM_DLC);
        return CAN_NOT_OK;
    }
    idx = ctrlIndex(hoh->CanControllerRef);
    if ((idx < 0) || (ctrl[idx].state != CTRL_STARTED)) {
        return CAN_NOT_OK;
    }
    if (pendingTx[Hth] != NO_PDU) {
        return CAN_BUSY;
    }

    memset(&frame, 0, sizeof(frame));
    if ((PduInfo->id & EXT_ID_BIT) != 0u) {
        frame.can_id = (PduInfo->id & CAN_EFF_MASK) | CAN_EFF_FLAG;
    } else {
        frame.can_id = PduInfo->id & CAN_SFF_MASK;
    }
    frame.len = PduInfo->length;
    if (PduInfo->length > 0u) {
        memcpy(frame.data, PduInfo->sdu, PduInfo->length);
    }
    size = fd ? sizeof(struct canfd_frame) : sizeof(struct can_frame);
    if (fd) {
        frame.flags = CANFD_FDF;
    }
    if (ctrl[idx].fd >= 0) {
        if (send(ctrl[idx].fd, &frame, size, MSG_DONTWAIT | MSG_NOSIGNAL) < 0) {
            if ((errno == EAGAIN) || (errno == EWOULDBLOCK) || (errno == ENOBUFS)) {
                return CAN_BUSY;
            }
            /* The bus went away: drop frames from now on */
            busClose((uint8)idx);
        }
    }
    pendingTx[Hth] = PduInfo->swPduHandle;
    return CAN_OK;
}

void Can_MainFunction_Write(void)
{
    uint16 i;
    PduIdType pdu;

    if (canCfg == NULL) {
        return;
    }
    for (i = 0u; i < CAN_MAX_HARDWARE_OBJECTS; i++) {
        if (pendingTx[i] != NO_PDU) {
            pdu = pendingTx[i];
            pendingTx[i] = NO_PDU;
            CanIf_TxConfirmation(pdu);
        }
    }
}

static const Can_HardwareObjectType *rxObject(uint8 controller)
{
    uint16 i;
    for (i = 0u; i < canCfg->CanHardwareObjectCount; i++) {
        const Can_HardwareObjectType *h = &canCfg->CanHardwareObject[i];
        if ((h->CanObjectType == CAN_OBJECT_TYPE_RECEIVE) && (h->CanControllerRef == controller)) {
            return h;
        }
    }
    return NULL;
}

void Can_MainFunction_Read(void)
{
    uint8 i;
    struct canfd_frame frame;
    ssize_t n;
    Can_IdType id;
    const Can_HardwareObjectType *hrh;

    if (canCfg == NULL) {
        return;
    }
    for (i = 0u; i < canCfg->CanControllerCount; i++) {
        if ((ctrl[i].state != CTRL_STARTED) || (ctrl[i].fd < 0)) {
            continue;
        }
        hrh = rxObject(canCfg->CanController[i].CanControllerId);
        for (;;) {
            n = recv(ctrl[i].fd, &frame, sizeof(frame), MSG_DONTWAIT);
            if (n == 0) {
                busClose(i);    /* the broker closed the bus */
                break;
            }
            if (n < 0) {
                if ((errno != EAGAIN) && (errno != EWOULDBLOCK) && (errno != EINTR)) {
                    busClose(i);
                }
                break;
            }
            if ((hrh == NULL) || ((n != (ssize_t)sizeof(struct can_frame)) &&
                                  (n != (ssize_t)sizeof(struct canfd_frame)))) {
                continue;       /* no receive object, or not a frame */
            }
            if ((frame.can_id & (CAN_RTR_FLAG | CAN_ERR_FLAG)) != 0u) {
                continue;
            }
            if ((frame.can_id & CAN_EFF_FLAG) != 0u) {
                id = (frame.can_id & CAN_EFF_MASK) | EXT_ID_BIT;
            } else {
                id = frame.can_id & CAN_SFF_MASK;
            }
            if (n == (ssize_t)sizeof(struct canfd_frame)) {
                id |= FD_BIT;
                if (frame.len > CANFD_MAX_DLEN) {
                    continue;
                }
            } else if (frame.len > CAN_MAX_DLEN) {
                continue;
            }
            CanIf_RxIndication(hrh->CanObjectId, id, frame.len, frame.data);
        }
    }
}

void Can_MainFunction_BusOff(void)
{
}

void Can_MainFunction_Wakeup(void)
{
}

void Can_MainFunction_Mode(void)
{
    uint8 i;
    CanIf_ControllerModeType mode;

    if (canCfg == NULL) {
        return;
    }
    for (i = 0u; i < canCfg->CanControllerCount; i++) {
        if (!ctrl[i].indicate) {
            continue;
        }
        ctrl[i].indicate = FALSE;
        switch (ctrl[i].state) {
        case CTRL_STARTED:
            mode = CANIF_CS_STARTED;
            break;
        case CTRL_SLEEP:
            mode = CANIF_CS_SLEEP;
            break;
        default:
            mode = CANIF_CS_STOPPED;
            break;
        }
        CanIf_ControllerModeIndication(canCfg->CanController[i].CanControllerId, mode);
    }
}
