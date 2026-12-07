// The Hiploop. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Pp/z_en_pp.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PP_H
#define MM3D_Z_EN_PP_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPp;

typedef void (*EnPpActionFunc)(struct EnPp*, PlayState*);

typedef struct EnPp {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC58];
    /* 0xE50 */ EnPpActionFunc actionFunc;
    /* 0xE54 */ char unk_E54[0x4];
    /* 0xE58 */ s16 action;
    /* 0xE5A */ s16 timer;
    /* 0xE5C */ s16 secondaryTimer;
    /* 0xE5E */ char unk_E5E[0x4];
    /* 0xE62 */ union {
        s16 isCharging;
    } actionVar;
    /* 0xE64 */ char unk_E64[0x11E];
    /* 0xF82 */ s16 drawDmgEffTimer;
    /* 0xF84 */ s16 drawDmgEffType;
    /* 0xF86 */ char unk_F86[0x12];
    /* 0xF98 */ Vec3f bodyPartsPos[11];
} EnPp;

#define EN_PP_BODYPART_MAX 11
#define EN_PP_ANIM_TURN_TO_FACE_PLAYER 7
#define EN_PP_ACTION_CHARGE 1

void EnPp_ChangeAnim(EnPp* self, s32 animIndex); // 0x2F746C
void EnPp_Charge(EnPp* self, PlayState* play);   // 0x54095C

#ifdef __cplusplus
}
#endif

#endif
