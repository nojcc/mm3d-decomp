// A postbox. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Pst/z_en_pst.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PST_H
#define MM3D_Z_EN_PST_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPst;

typedef void (*EnPstActionFunc)(struct EnPst*, PlayState*);

typedef struct EnPst {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x1B8];
    /* 0x3B0 */ u8 scheduleResult;
    /* 0x3B1 */ char unk_3B1[0xB];
    /* 0x3BC */ u16 stateFlags;
} EnPst;

typedef enum {
    /* 0 */ POSTBOX_SCH_NONE,
    /* 1 */ POSTBOX_SCH_AVAILABLE,
    /* 2 */ POSTBOX_SCH_CHECKED_BY_POSTMAN
} PostboxScheduleResult;

extern ScheduleScript* sEnPstScheduleScripts[]; // 0x00681BE4, mm's sScheduleScripts

void EnPst_FollowSchedule(EnPst* self, PlayState* play); // 0x3B5240

#ifdef __cplusplus
}
#endif

#endif
