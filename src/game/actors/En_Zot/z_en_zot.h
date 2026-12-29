// A Zora in the Zora Hall. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Zot/z_en_zot.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ZOT_H
#define MM3D_Z_EN_ZOT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnZot;

typedef void (*EnZotActionFunc)(struct EnZot*, PlayState*);

#define ENZOT_GET_SWITCH_FLAG(thisx) (((thisx)->home.rot.z) & 0x7F)

typedef struct EnZot {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ ColliderCylinder collider;
    /* 0x2E0 */ char unk_2E0[0x888];
    /* 0xB68 */ u8 unk_B68; // the three slots FUN_001fdb54 frees
    /* 0xB69 */ char unk_B69[0x1EF];
    /* 0xD58 */ Vec3s headRot;
    /* 0xD5E */ Vec3s torsoRot;
    /* 0xD64 */ Actor* unk_2D8[5]; // mm's unk_2D8
    /* 0xD78 */ s16 unk_D78;       // mm's unk_2EC
    /* 0xD7A */ s16 unk_D7A;       // mm's unk_2EE
    /* 0xD7C */ Path* path;        // mm's path
    /* 0xD80 */ s16 unk_D80;       // mm's unk_2D4, an s32 there
    /* 0xD82 */ s16 animIndex;
    /* 0xD84 */ u16 unk_D84; // mm's unk_2F2
    /* 0xD86 */ s16 unk_D86; // counts up in func_80B980FC
    /* 0xD88 */ EnZotActionFunc actionFunc;
} EnZot;

void func_80B98F94(EnZot* self, PlayState* play); // 0x3856C0
void func_80B990A4(EnZot* self, PlayState* play); // 0x288064
void func_80B97D6C(EnZot* self, PlayState* play); // 0x385114
void func_80B97194(EnZot* self, PlayState* play); // 0x282694
void func_80B97240(EnZot* self, PlayState* play); // 0x28273C
void func_80B97708(EnZot* self, PlayState* play); // 0x312770
void func_80B98348(EnZot* self, PlayState* play); // 0x48ECDC
void func_80B98728(EnZot* self, PlayState* play); // 0x3EAC9C
void func_80B9854C(EnZot* self, PlayState* play); // 0x3EAC10
void func_80B985EC(EnZot* self, PlayState* play); // 0x4458D4
void func_80B98998(EnZot* self, PlayState* play); // 0x2CF974
void func_80B9849C(EnZot* self, PlayState* play); // 0x3831AC
void func_80B98AD0(EnZot* self, PlayState* play); // 0x3430C4
void func_80B98CA8(EnZot* self, PlayState* play); // 0x25B214
void func_80B992C0(EnZot* self, PlayState* play); // 0x287700
void func_80B97E4C(EnZot* self, PlayState* play); // 0x3851C4
void func_80B97CC8(EnZot* self, PlayState* play); // 0x3446E8
void func_80B97C40(EnZot* self, PlayState* play); // 0x4467E4

void func_80B96D4C(EnZot* self);                                // 0x3B77D0
void func_80B973BC(EnZot* self, PlayState* play);               // 0x4474F8
void func_80B990A4(EnZot* self, PlayState* play);               // 0x288064
void func_80B979DC(EnZot* self, PlayState* play);               // 0x30F154
void func_80B97A44(EnZot* self, PlayState* play);               // 0x38253C
void func_80B97B5C(EnZot* self, PlayState* play);               // 0x284A5C
void func_80B980FC(EnZot* self, PlayState* play);               // 0x542818
void FUN_005897ec(EnZot* self, PlayState* play);                // 0x5897EC, where mm sets func_80B97100
s32 func_80B96E5C(EnZot* self);                                 // 0x2A2714
void EnZot_ChangeAnim(EnZot* self, s16 animIndex, u8 animMode); // 0x3EDDEC
void EnZot_Update(Actor* thisx, PlayState* play);               // 0x3AD8CC
void EnZot_Destroy(Actor* thisx, PlayState* play);              // 0x32C7F4

typedef enum EnZotAnimation {
    /* 0 */ ENZOT_ANIM_0,
    /* 1 */ ENZOT_ANIM_1,
    /* 2 */ ENZOT_ANIM_2,
    /* 3 */ ENZOT_ANIM_3,
    /* 4 */ ENZOT_ANIM_4,
    /* 5 */ ENZOT_ANIM_5,
    /* 6 */ ENZOT_ANIM_6,
    /* 9 */ ENZOT_ANIM_9 = 9 // mm's ENZOT_ANIM_9
} EnZotAnimation;

#ifdef __cplusplus
}
#endif

#endif
