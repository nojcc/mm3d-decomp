// The bees in the Bombers' hideout cutscene. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Char09/z_dm_char09.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_CHAR09_H
#define MM3D_Z_DM_CHAR09_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmChar09;

typedef void (*DmChar09ActionFunc)(struct DmChar09*, PlayState*);

typedef struct DmChar09 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x398];
    /* 0x618 */ DmChar09ActionFunc actionFunc;
    /* 0x61C */ f32 unk_204; // mm's name, after its offset there
    /* 0x620 */ f32 unk_208;
    /* 0x624 */ f32 unk_20C;
    /* 0x628 */ char unk_628[0x18];
    /* 0x640 */ s16 unk_228;
    /* 0x642 */ s16 unk_22A;
    /* 0x644 */ char unk_644[0x2];
    /* 0x646 */ u8 unk_22E;
} DmChar09;

#define DMCHAR09_GET_100(thisx) ((thisx)->params & 0x100)

#define NA_SE_EV_POSTMAN_WALK 0x10004B2 // SFX_FLAG folded in

void DmChar09_HandleCutscene(DmChar09* self, PlayState* play); // 0x2CDAE8
void DmChar09_Update(Actor* thisx, PlayState* play);           // 0x41F290

#ifdef __cplusplus
}
#endif

#endif
