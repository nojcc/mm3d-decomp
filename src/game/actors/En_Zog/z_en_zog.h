// A Zora found on the beach. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Zog/z_en_zog.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ZOG_H
#define MM3D_Z_EN_ZOG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnZog;

typedef void (*EnZogActionFunc)(struct EnZog*, PlayState*);

#define ENZOG_GET_PATH_INDEX(thisx) (((thisx)->params & 0xFC00) >> 0xA)

// MM3D's animations are indices into the skeleton's list; these are mm's sAnimations entries by that index.
#define ENZOG_ANIM_4 4
#define ENZOG_ANIM_5 5
#define ENZOG_ANIM_6 6
#define ENZOG_ANIM_6_INDEX 26 // mm's sAnimations[ENZOG_ANIM_6], object_zog_Anim_01A06C

typedef struct EnZog {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ SkelAnime skelAnime;
    /* 0x2E0 */ char unk_2E0[0x9A8];
    /* 0xC88 */ Vec3f unk_C88; // not in mm; EnZog_PostLimbDraw puts the origin of limb 0 here
    /* 0xC94 */ Vec3f unk_C94; // not in mm; func_80B93310 reads it where mm reads actor.focus.pos
    /* 0xCA0 */ u8 unk_CA0;    // not in mm; func_80B94A00 clears it
    /* 0xCA1 */ char unk_CA1[0x3];
    /* 0xCA4 */ Path* path;
    /* 0xCA8 */ s32 unk_2EC;
    /* 0xCAC */ Vec3f unk_2F0;
    /* 0xCB8 */ s16 unk_2FC;
    /* 0xCBA */ s16 unk_2FE;
    /* 0xCBC */ s16 unk_300;
    /* 0xCBE */ s16 unk_302;
    /* 0xCC0 */ s16 animIndex;
    /* 0xCC2 */ s16 cueId;
    /* 0xCC4 */ s16 unk_308;
    /* 0xCC6 */ u16 unk_30A;
    /* 0xCC8 */ s16 csIdList[7];
    /* 0xCD6 */ s16 csIdIndex;
    /* 0xCD8 */ s16 unk_31C;
    /* 0xCDA */ s16 unk_31E;
    /* 0xCDC */ s16 unk_320;
    /* 0xCDE */ s16 unk_322;
    /* 0xCE0 */ s16 unk_324;
    /* 0xCE4 */ EnZogActionFunc actionFunc;
    /* 0xCE8 */ u8 unk_CE8; // not in mm; func_80B9451C sets it when the Song of Healing is played in a mask
    /* 0xCEA */ s16 unk_CEA;
} EnZog;

void func_80B93DE8(Vec3f* arg0, PlayState* play, s32 arg2);                  // 0x405B5C
void EnZog_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x247828
void func_80B93310(Actor* thisx, struct Lights* mapper, PlayState* play);    // 0x49507C
s32 func_80B93BE0(EnZog* self, PlayState* play);                             // 0x331DDC
void func_80B94470(EnZog* self, PlayState* play);                            // 0x25E920
void func_80B94A00(EnZog* self, PlayState* play);                            // 0x590898
void func_80B94D0C(EnZog* self, PlayState* play);                            // 0x58564C

void func_80B93A48(EnZog* self, PlayState* play); // 0x2EEBDC
void func_80B9451C(EnZog* self, PlayState* play); // 0x3C0364
void func_80B943C0(EnZog* self, PlayState* play); // 0x3EB494
void func_80B94E34(EnZog* self, PlayState* play); // 0x57D9DC
void func_80B948A8(EnZog* self, PlayState* play); // 0x2ACF2C
void func_80B946FC(EnZog* self, PlayState* play); // 0x25E770
void FUN_00382330(EnZog* self, PlayState* play);  // 0x382330
void FUN_00259cb8(EnZog* self, PlayState* play);  // 0x259CB8: the action FUN_00382330 sets

#ifdef __cplusplus
}
#endif

#endif
