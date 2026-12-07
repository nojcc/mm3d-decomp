// Link the Goron, Goron Link in mm's names. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ig/z_en_ig.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_IG_H
#define MM3D_Z_EN_IG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnIg;

typedef void (*EnIgActionFunc)(struct EnIg*, PlayState*);

typedef struct EnIg {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x28C];
    /* 0x484 */ EnIgActionFunc actionFunc;
    /* 0x488 */ char unk_488[0x128];
    /* 0x5B0 */ u8 scheduleResult;
    /* 0x5B1 */ char unk_5B1[0x3];
    /* 0x5B4 */ MsgScript* msgScript;
    /* 0x5B8 */ s32 msgScriptPos;
    /* 0x5BC */ char unk_5BC[0x4];
    /* 0x5C0 */ Actor* unk_2A8; // mm's name, after its offset there
    /* 0x5C4 */ char unk_5C4[0x8C8];
    /* 0xE8C */ u16 unk_3D0; // likewise
    /* 0xE8E */ char unk_E8E[0x1C];
    /* 0xEAA */ s16 unk_3EE; // mm's name, after its offset there
    /* 0xEAC */ char unk_EAC[0x8];
    /* 0xEB4 */ MsgScriptCallback msgScriptCallback;
} EnIg;

void func_80BF2AF8(EnIg* self, PlayState* play); // 0x36CCAC

#ifdef __cplusplus
}
#endif

#endif
