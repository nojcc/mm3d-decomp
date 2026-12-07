// The Deep Python of Pinnacle Rock. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dragon/z_en_dragon.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DRAGON_H
#define MM3D_Z_EN_DRAGON_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnDragon {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x648];
    /* 0x840 */ s32 pythonIndex;
    /* 0x844 */ char unk_844[0xC];
    /* 0x850 */ Vec3f burrowEntrancePos;
    /* 0x85C */ char unk_85C[0x4E];
    /* 0x8AA */ s16 action;
    /* 0x8AC */ char unk_8AC[0x4];
    /* 0x8B0 */ s16 grabCsId;
    /* 0x8B2 */ s16 deathCsId;
} EnDragon;

// EnDragon.action, mm's DeepPythonAction.
#define DEEP_PYTHON_ACTION_IDLE 0
#define DEEP_PYTHON_ACTION_EXTEND 1

#ifdef __cplusplus
}
#endif

#endif
