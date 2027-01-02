// Japas, the Zora bassist. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Zob/z_en_zob.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ZOB_H
#define MM3D_Z_EN_ZOB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnZob;

typedef void (*EnZobActionFunc)(struct EnZob*, PlayState*);

typedef enum EnZobAnimation {
    /* 0 */ ENZOB_ANIM_0,
    /* 1 */ ENZOB_ANIM_1,
    /* 2 */ ENZOB_ANIM_2,
    /* 3 */ ENZOB_ANIM_3,
    /* 4 */ ENZOB_ANIM_4,
    /* 5 */ ENZOB_ANIM_5,
    /* 6 */ ENZOB_ANIM_6,
    /* 7 */ ENZOB_ANIM_7,
    /* 8 */ ENZOB_ANIM_8,
    /* 9 */ ENZOB_ANIM_MAX
} EnZobAnimation;

typedef struct EnZob {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x888];
    /* 0xB10 */ ColliderCylinder collider;
    /* 0xB68 */ u16 unk_2F4; // mm's name
    /* 0xB6A */ Vec3s headRot;
    /* 0xB70 */ Vec3s torsoRot;
    /* 0xB76 */ s16 animIndex;
    /* 0xB78 */ s16 unk_304; // mm's name
    /* 0xB7A */ s16 csIdList[4];
    /* 0xB82 */ s16 csIdIndex;
    /* 0xB84 */ s16 cueId;
    /* 0xB86 */ s16 unk_312; // mm's name
    /* 0xB88 */ EnZobActionFunc actionFunc;
    /* 0xB8C */ u8 unk_B8C; // FUN_00575780 sets it
} EnZob;

void FUN_0032b668(Actor* thisx, PlayState* play); // 0x32B668, mm's EnZob_Destroy
void func_80BA00BC(EnZob* self, PlayState* play); // 0x25A764
void func_80B9FD24(EnZob* self, PlayState* play); // 0x30E58C
void func_80B9F86C(EnZob* self);                  // 0x2EE9F0
void FUN_002ee9ec(EnZob* self, PlayState* play);  // 0x2EE9EC, mm's func_80BA09E0
void FUN_00259368(EnZob* self, PlayState* play);  // 0x259368, mm's func_80BA0C14
void FUN_00576a18(EnZob* self, PlayState* play);  // 0x576A18, mm's func_80BA0CF4
void func_80BA005C(EnZob* self, PlayState* play); // 0x25E9AC
void func_80B9FF20(EnZob* self, PlayState* play); // 0x28822C
void func_80B9FF80(EnZob* self, PlayState* play); // 0x57A01C
void FUN_0030ea58(EnZob* self, PlayState* play);  // 0x30EA58, mm's func_80B9FE1C
void func_80B9FE5C(EnZob* self, PlayState* play); // 0x259A08
// mm's EnZob_ChangeAnim(this, animIndex, animMode) with the morph frames (mm's -5.0f) as a fourth argument.
void EnZob_ChangeAnim(EnZob* self, s16 animIndex, u8 animMode, f32 morphFrames); // 0x3EDB98
void FUN_00282a34(EnZob* self, PlayState* play);                                 // 0x282A34, mm's func_80BA0A04
void EnZob_Update(Actor* thisx, PlayState* play);                                // 0x3AC824

// 0x575780, where mm has func_80BA0610
void FUN_00575780(EnZob* self, PlayState* play);

// 0x381F78, mm's func_80BA06BC
void FUN_00381f78(EnZob* self, PlayState* play);

void func_80BA0318(EnZob* self, PlayState* play); // 0x30F0CC
void FUN_00589270(EnZob* self, PlayState* play);  // 0x589270, mm's func_80BA0728
void FUN_00585118(EnZob* self, PlayState* play);  // 0x585118, mm's func_80BA0374

#ifdef __cplusplus
}
#endif

#endif
