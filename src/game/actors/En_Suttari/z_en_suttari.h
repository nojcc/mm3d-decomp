// The Sakon's Hideout thief in town. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Suttari/z_en_suttari.h, as far as it is used.
#ifndef MM3D_Z_EN_SUTTARI_H
#define MM3D_Z_EN_SUTTARI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSuttari;

typedef void (*EnSuttariActionFunc)(struct EnSuttari*, PlayState*);

typedef struct EnSuttari {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ EnSuttariActionFunc actionFunc;
    /* 0x200 */ char unk_200[0x4];
    /* 0x204 */ SkelAnime skelAnime;
    /* 0x28C */ char unk_28C[0x688];
    /* 0x914 */ ColliderCylinder collider;
    /* 0x96C */ u16 flags1;
    /* 0x96E */ u16 flags2;
    /* 0x970 */ u16 textId;
    /* 0x972 */ char unk_972[0x2];
    /* 0x974 */ Path* paths[2];
    /* 0x97C */ char unk_97C[0x28];
    /* 0x9A4 */ Vec3s headRot;
    /* 0x9AA */ char unk_9AA[0x110];
    /* 0xABA */ s16 unk3F2; // mm's name, after its offset there
    /* 0xABC */ char unk_ABC[0x2];
    /* 0xABE */ s16 unk3F6; // mm's name, after its offset there
    /* 0xAC0 */ char unk_AC0[0x58];
    /* 0xB18 */ s32 animIndex;
    /* 0xB1C */ char unk_B1C[0x2];
    /* 0xB1E */ s16 csIdList[2];
    /* 0xB22 */ s16 csIdIndex;
    /* 0xB24 */ Vec3f unk_B24; // MM3D's: where func_80BACD2C puts the Bomb Shop thief back off a ledge
    /* 0xB30 */ u8 unk_B30;    // MM3D's: set where mm moves the actor with gravity
} EnSuttari;

#define SUTTARI_ANIM_1 1
#define SUTTARI_ANIM_7 7
#define SUTTARI_ANIM_8 8

extern AnimationInfo sEnSuttariAnimationInfo[]; // 0x00683FD0, mm's sAnimationInfo

void func_80BADA9C(EnSuttari* self, PlayState* play); // 0x389094
#define WEEKEVENTREG_SAKON_DEAD PACK_WEEKEVENTREG_FLAG(79, 0x40)
#define ENSUTTARI_GET_PATH_INDEX(thisx) (((thisx)->params & 0x7E00) >> 9)
#define ENSUTTARI_PATH_INDEX_NONE 0x3F

void EnSuttari_Init(Actor* thisx, PlayState* play);   // 0x402B64
void func_80BAC6E8(EnSuttari* self, PlayState* play); // 0x2B18C4
void func_80BAAB78(EnSuttari* self, PlayState* play); // 0x4198F8
void func_80BADD0C(EnSuttari* self, PlayState* play); // 0x3EE34C
void func_80BACA14(EnSuttari* self, PlayState* play); // 0x2B1718
void func_80BACBB0(EnSuttari* self, PlayState* play); // 0x317478
void func_80BACE4C(EnSuttari* self, PlayState* play); // 0x2B16B8
void func_80BAD004(EnSuttari* self, PlayState* play); // 0x347190
void func_80BAD5F8(EnSuttari* self, PlayState* play); // 0x3C25E0
void func_80BAD7F8(EnSuttari* self, PlayState* play); // 0x3EDF30
void func_80BADF3C(EnSuttari* self, PlayState* play); // 0x317214

#ifdef __cplusplus
}
#endif

#endif
