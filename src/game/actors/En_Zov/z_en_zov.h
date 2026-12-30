// Lulu, the Zora singer. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Zov/z_en_zov.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ZOV_H
#define MM3D_Z_EN_ZOV_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnZov;

typedef void (*EnZovActionFunc)(struct EnZov*, PlayState*);

// Lulu's animations; from zeldaret/mm's z_en_zov.c. MM3D's func_80BD187C also tests an index 15, which mm lacks.
typedef enum LuluAnimation {
    /*  -1 */ LULU_ANIM_NONE = -1,
    /* 0x0 */ LULU_ANIM_LOOK_DOWN,
    /* 0x1 */ LULU_ANIM_PUT_HANDS_DOWN,
    /* 0x2 */ LULU_ANIM_LOOK_FORWARD_AND_DOWN,
    /* 0x3 */ LULU_ANIM_LOOK_AROUND,
    /* 0x4 */ LULU_ANIM_ANGLE_HEAD,
    /* 0x5 */ LULU_ANIM_NOD,
    /* 0x6 */ LULU_ANIM_PUT_HANDS_DOWN_2,
    /* 0x7 */ LULU_ANIM_LOOK_AROUND_2,
    /* 0x8 */ LULU_ANIM_SING_START,
    /* 0x9 */ LULU_ANIM_SING_LOOP,
    /* 0xA */ LULU_ANIM_LOOK_FORWARDS_AND_LEFT,
    /* 0xB */ LULU_ANIM_LOOK_LEFT_LOOP,
    /* 0xC */ LULU_ANIM_TURN_AND_WALK,
    /* 0xD */ LULU_ANIM_WALK_LOOP,
    /* 0xE */ LULU_ANIM_MAX
} LuluAnimation;

#define ENZOV_GET_FE00(thisx) (((thisx)->params & 0xFE00) >> 9)

typedef struct EnZov {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x28C */ char unk_28C[0xAE0];
    /* 0xD6C */ Vec3f unk_D6C; // MM3D's own: the head pictograph's position, where mm passes actor.focus.pos
    /* 0xD78 */ ColliderCylinder collider;
    /* 0xDD0 */ s16 unk_DD0; // mm's unk_2EC
    /* 0xDD2 */ s16 unk_2EE; // mm's name, after its offset there
    /* 0xDD4 */ Vec3s headRot;
    /* 0xDDA */ Vec3s torsoRot;
    /* 0xDE0 */ char unk_DE0[0xC];
    /* 0xDEC */ Vec3f unk_308; // mm's name, after its offset there; likewise below
    /* 0xDF8 */ Vec3f unk_314;
    /* 0xE04 */ u16 unk_320;
    /* 0xE06 */ s16 animIndex;
    /* 0xE08 */ s16 unk_324;
    /* 0xE0A */ s16 cueId;
    /* 0xE0C */ s16 csIdList[2];
    /* 0xE10 */ s16 csIdIndex;
    /* 0xE14 */ EnZovActionFunc actionFunc;
} EnZov;

void func_80BD1764(EnZov* self);                                                     // 0x247F00
s32 EnZov_ValidatePictograph(PlayState* play, Actor* thisx);                         // 0x260EB0
s32 EnZov_OverrideLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x26B5E4
void func_80BD19FC(EnZov* self, PlayState* play);                                    // 0x283958
void EnZov_ChangeAnim(EnZov* self, s16 animIndex, u8 animMode, f32 morphFrames);     // 0x419384
void func_80BD1BF0(EnZov* self, PlayState* play);                                    // 0x576B30
void func_80BD187C(EnZov* self, PlayState* play);                                    // 0x585834
void func_80BD1C84(EnZov* self, PlayState* play);                                    // 0x5897F0
void func_80BD1C38(EnZov* self, PlayState* play);                                    // 0x259530
void func_80BD1D94(EnZov* self, PlayState* play);                                    // 0x247EFC
void func_80BD1DB8(EnZov* self, PlayState* play);                                    // 0x282C48
void func_80BD1F1C(EnZov* self, PlayState* play);                                    // 0x2830E0
void EnZov_Update(Actor* thisx, PlayState* play);                                    // 0x3ADC50

#ifdef __cplusplus
}
#endif

#endif
