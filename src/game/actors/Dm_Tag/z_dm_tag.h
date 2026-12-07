// A cutscene and dialogue tag. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Tag/z_dm_tag.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_TAG_H
#define MM3D_Z_DM_TAG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmTag;

typedef void (*DmTagActionFunc)(struct DmTag*, PlayState*);

typedef struct DmTag {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x40];
    /* 0x238 */ DmTagActionFunc actionFunc;
    /* 0x23C */ u16 unk_23C; // mm's unk_18C
    /* 0x23E */ char unk_23E[0x2];
    /* 0x240 */ MsgScript* msgScript;
    /* 0x244 */ s32 msgScriptPos;
    /* 0x248 */ char unk_248[0xC];
    /* 0x254 */ s16 unk_1A4; // mm's name, after its offset there: the step of func_80C224D8's cutscene
    /* 0x256 */ char unk_256[0x2];
    /* 0x258 */ MsgScriptCallback msgScriptCallback;
} DmTag;

void func_80C229AC(DmTag* self, PlayState* play); // 0x52FD5C
s32 func_80C224D8(Actor* thisx, PlayState* play); // 0x373BB4

#ifdef __cplusplus
}
#endif

#endif
