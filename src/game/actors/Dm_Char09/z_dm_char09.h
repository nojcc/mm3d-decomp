// The bees in the Bombers' hideout cutscene. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Char09/z_dm_char09.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_CHAR09_H
#define MM3D_Z_DM_CHAR09_H

#include "global.h"
#include "grezzo/class_0063a3b8.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmChar09;

typedef void (*DmChar09ActionFunc)(struct DmChar09*, PlayState*);

typedef struct DmChar09 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk63A3B8 skelAnime;
    /* 0x258 */ char unk_258[0x3C0];
    /* 0x618 */ DmChar09ActionFunc actionFunc;
    /* 0x61C */ f32 unk_204; // mm's name, after its offset there
    /* 0x620 */ f32 unk_208;
    /* 0x624 */ f32 unk_20C;
    /* 0x628 */ f32 speed;
    /* 0x62C */ s32 unk_214;
    /* 0x630 */ s32 unk_218;
    /* 0x634 */ s32 unk_21C;
    /* 0x638 */ s32 unk_220;
    /* 0x63C */ Vec3s* pathPoints;
    /* 0x640 */ s16 unk_228;
    /* 0x642 */ s16 unk_22A;
    /* 0x644 */ char unk_644[0x2];
    /* 0x646 */ u8 unk_22E;
    /* 0x647 */ u8 cueId;
} DmChar09;

#define DMCHAR09_GET_PATH_INDEX(thisx) (((thisx)->params >> 4) & 0xF)
#define DMCHAR09_GET_100(thisx) ((thisx)->params & 0x100)
#define DMCHAR09_GET_F(thisx) ((thisx)->params & 0xF)

#define NA_SE_EV_POSTMAN_WALK 0x10004B2 // SFX_FLAG folded in

void DmChar09_HandleCutscene(DmChar09* self, PlayState* play); // 0x2CDAE8
void DmChar09_Update(Actor* thisx, PlayState* play);           // 0x41F290
void func_80AB1FDC(DmChar09* self, PlayState* play);           // 0x57DEA0
void DmChar09_DoNothing(DmChar09* self, PlayState* play);      // 0x2D0A54

#ifdef __cplusplus
}
#endif

#endif
