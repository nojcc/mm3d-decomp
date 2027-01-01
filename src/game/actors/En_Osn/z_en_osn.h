// The Happy Mask Salesman. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Osn/z_en_osn.h, as far as EnOsn_Update and EnOsn_Draw
// read it, and FUN_002679d4.
// MM3D's collider follows the actor, and the skeleton follows the collider.
#ifndef MM3D_Z_EN_OSN_H
#define MM3D_Z_EN_OSN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnOsn;

typedef void (*EnOsnActionFunc)(struct EnOsn*, PlayState*);

#define ENOSN_GET_TYPE(thisx) ((thisx)->params & 3)

#define OSN_TYPE_CHOOSE 0

#define OSN_STATE_END_CONVERSATION (1 << 5)

#define OSN_ANIM_REMINISCE 3
#define OSN_ANIM_SHAKE_HEAD 7
#define OSN_ANIM_ORGAN_TALK 8
#define OSN_ANIM_ORGAN_PLAY 9
#define OSN_ANIM_CHOKE 11
#define OSN_ANIM_DESPAIR 12
#define OSN_ANIM_FAST_BOWS 13
#define OSN_ANIM_MASK_LOOK_AT 17
#define OSN_ANIM_MASK_LOOK_FROM_START 21
#define OSN_ANIM_MASK_LOOK_FROM_LOOP 22
#define OSN_ANIM_HAND_OUT_2 23

typedef struct EnOsn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ FaceAnimations faceAnims; // MM3D's: the eyes and the mouth
    /* 0x4CC */ EnOsnActionFunc actionFunc;
    /* 0x4D0 */ Vec3s headRot;
    /* 0x4D6 */ Vec3s torsoRot;
    /* 0x4DC */ char unk_4DC[0x6];
    /* 0x4E2 */ u16 stateFlags;
    /* 0x4E4 */ u8 animIndex;
    /* 0x4E5 */ char unk_4E5[0x3];
    /* 0x4E8 */ u8 shouldRotateHead;
    /* 0x4E9 */ char unk_4E9[0x3];
    /* 0x4EC */ u16 textId;
    /* 0x4EE */ char unk_4EE[0x6];
    /* 0x4F4 */ u8 alpha;
} EnOsn;

s32 FUN_002f0688(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx);  // 0x2F0688, the limb callback before
void FUN_002bcf2c(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x2BCF2C, the limb callback after
void EnOsn_Update(Actor* thisx, PlayState* play);                      // 0x3A2224
void EnOsn_Draw(Actor* thisx, PlayState* play);                        // 0x3A1F48
void FUN_00267e88(EnOsn* self, PlayState* play);                       // 0x267E88, the action FUN_002679d4 returns to
void FUN_002679d4(EnOsn* self, PlayState* play);                       // 0x2679D4

#ifdef __cplusplus
}
#endif

#endif
