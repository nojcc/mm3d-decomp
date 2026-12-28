// Shiro, the Stone Tower soldier. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Stone_heishi/z_en_stone_heishi.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_STONE_HEISHI_H
#define MM3D_Z_EN_STONE_HEISHI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnStoneheishi;

typedef void (*EnStoneheishiActionFunc)(struct EnStoneheishi*, PlayState*);

typedef struct EnStoneheishi {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x680];
    /* 0x908 */ EnStoneheishiActionFunc actionFunc;
    /* 0x90C */ char unk_90C[0xC];
    /* 0x918 */ s32 animIndex;
    /* 0x91C */ char unk_91C[0x4];
    /* 0x920 */ f32 animEndFrame;
    /* 0x924 */ s16 action;
    /* 0x926 */ s16 textIdIndex;
    /* 0x928 */ char unk_928[0x14];
    /* 0x93C */ ColliderCylinder collider;
    /* 0x994 */ char unk_994[0x12];
    /* 0x9A6 */ u8 unk_9A6;
} EnStoneheishi;

#define EN_STONE_ACTION_1 1

void EnStoneheishi_ChangeAnim(EnStoneheishi* self, s32 animIndex); // 0x2F73C4
void func_80BC9680(EnStoneheishi* self, PlayState* play);          // 0x569C14
void func_80BC9E50(EnStoneheishi* self, PlayState* play);          // 0x443CB8
void FUN_004bbbb4(Actor* thisx, PlayState* play);                  // 0x4BBBB4, mm's EnStoneheishi_Destroy

#ifdef __cplusplus
}
#endif

#endif
