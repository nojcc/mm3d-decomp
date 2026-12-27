// The postman (mm's EnPm). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Pm/z_en_pm.h,
// as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PM_H
#define MM3D_Z_EN_PM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnPm {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x968];
    /* 0xB60 */ Path* timePath;
} EnPm;

extern s32 D_00680AA8[]; // 0x00680AA8, a path's limit for each schedule result
s32 func_80AF8ED4(EnPm* self, PlayState* play, ScheduleOutput* scheduleOutput, u8 actorCategory,
                  s16 actorId); // 0x260510

#ifdef __cplusplus
}
#endif

#endif
