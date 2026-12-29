// Koume, injured in the Woods of Mystery. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Tru/z_en_tru.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TRU_H
#define MM3D_Z_EN_TRU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTru;

typedef void (*EnTruActionFunc)(struct EnTru*, PlayState*);

// One of Koume's dust and magic particles (mm's EnTruUnkStruct).
typedef struct EnTruUnkStruct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x04 */ Vec3f unk_04;
    /* 0x10 */ Vec3f unk_10;
    /* 0x1C */ Vec3f unk_1C;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
} EnTruUnkStruct; // size = 0x30

typedef struct EnTru {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xA90];
    /* 0xD14 */ FaceAnimations faceAnims;
    /* 0xF04 */ EnTruActionFunc actionFunc;
    /* 0xF08 */ ColliderSphere collider;
    /* 0xF70 */ char unk_F70[0x4];
    /* 0xF74 */ s32 msgScriptPos;
    /* 0xF78 */ char unk_F78[0xC];
    /* 0xF84 */ Vec3f unk_1F8; // mm's offset
    /* 0xF90 */ char unk_F90[0x6];
    /* 0xF96 */ u16 unk_34E;
    /* 0xF98 */ char unk_F98[0x4];
    /* 0xF9C */ MsgScript* msgScript;
    /* 0xFA0 */ f32 animPlaySpeed;
    /* 0xFA4 */ char unk_FA4[0x6];
    /* 0xFAA */ s16 unk_362;
    /* 0xFAC */ s16 unk_364;
    /* 0xFAE */ char unk_FAE[0xA];
    /* 0xFB8 */ s16 unk_370;
    /* 0xFBA */ s16 unk_372;
    /* 0xFBC */ s16 csId;
    /* 0xFBE */ char unk_FBE[0x2];
    /* 0xFC0 */ MsgScriptCallback msgScriptCallback;
    /* 0xFC4 */ s32 animIndex;
    /* 0xFC8 */ char unk_FC8[0x10];
    /* 0xFD8 */ s32 unk_390;
    /* 0xFDC */ EnTruUnkStruct unk_394[30];
    /* 0x157C */ void* unk_157C;
    /* 0x1580 */ void* unk_1580;
    /* 0x1584 */ void* unk_1584;
} EnTru;

typedef enum {
    /* 0 */ KOUME_ANIM_INJURED_LYING_DOWN,
    /* 1 */ KOUME_ANIM_INJURED_LYING_DOWN_MORPH,
    /* 2 */ KOUME_ANIM_TRY_GET_UP,
    /* 3 */ KOUME_ANIM_INJURED_RAISE_HEAD,
    /* 4 */ KOUME_ANIM_INJURED_TALK,
    /* 5 */ KOUME_ANIM_INJURED_HEAD_UP,
    /* 6 */ KOUME_ANIM_INJURED_HEAD_UP_MORPH,
    /* 7 */ KOUME_ANIM_TAKE,
    /* 8 */ KOUME_ANIM_SHAKE,
    /* 9 */ KOUME_ANIM_DRINK,
    /* 10 */ KOUME_ANIM_FINISHED_DRINKING,
    /* 11 */ KOUME_ANIM_HEALED,
    /* 12 */ KOUME_ANIM_HOVER1,
    /* 13 */ KOUME_ANIM_TAKE_OFF,
    /* 14 */ KOUME_ANIM_FLY,
    /* 15 */ KOUME_ANIM_HOVER2
} KoumeAnimation;

s32 EnTru_ChangeAnim(EnTru* self, s32 animIndex); // 0x2BB998
s32 func_80A86460(EnTru* self);                   // 0x347CFC
void func_80A881E0(EnTru* self, PlayState* play); // 0x52FFAC
void func_80A87FD0(EnTru* self, PlayState* play); // 0x5300F0
void func_80A85E2C(EnTruUnkStruct* arg0, Vec3f* arg1, Vec3f* arg2, Vec3f* arg3, f32 arg4, f32 arg5, f32 arg6,
                   s32 arg7);                     // 0x2B1F74
s32 FUN_002d583c(Actor* thisx, PlayState* play);  // 0x2D583C
s32 func_80A875AC(Actor* thisx, PlayState* play); // 0x2D58AC
s32 func_80A87880(Actor* thisx, PlayState* play); // 0x2D635C
s32 func_80A87B48(Actor* thisx, PlayState* play); // 0x2D5EE0
s32 func_80A87DC0(Actor* thisx, PlayState* play); // 0x2D5A10

#ifdef __cplusplus
}
#endif

#endif
