// The Guay that drops rupees. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ruppecrow/z_en_ruppecrow.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RUPPECROW_H
#define MM3D_Z_EN_RUPPECROW_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRuppecrow;

typedef void (*EnRuppecrowActionFunc)(struct EnRuppecrow*, PlayState*);

#define ENRUPPECROW_EFFECT_NONE 0
#define ENRUPPECROW_EFFECT_ICE 10

#define ENRUPPECROW_BODYPART_MAX 4

#define ENRUPPECROW_GET_PATH_INDEX(thisx) (((thisx)->params & 0xFC00) >> 0xA)
#define ENRUPPECROW_PATH_INDEX_NONE 0x3F
#define OBJECT_CROW_LIMB_MAX 8

typedef struct EnRuppecrow {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x50];
    /* 0x248 */ SkelAnime skelAnime;
    /* 0x2D4 */ SkelJoint jointTable[8];
    /* 0x474 */ SkelJoint morphTable[8];
    /* 0x614 */ EnRuppecrowActionFunc actionFunc;
    /* 0x618 */ char unk_618[0x4];
    /* 0x61C */ Path* path;
    /* 0x620 */ s32 currentPoint;
    /* 0x624 */ ColliderJntSph collider;
    /* 0x644 */ ColliderJntSphElement colliderElements[1];
    /* 0x694 */ u16 isGoingCounterClockwise;
    /* 0x696 */ char unk_696[0x2];
    /* 0x698 */ f32 speedModifier;
    /* 0x69C */ char unk_69C[0x4];
    /* 0x6A0 */ s16 yOffset;
    /* 0x6A2 */ char unk_6A2[0x4];
    /* 0x6A6 */ u8 currentEffect;
    /* 0x6A8 */ f32 unk_2C8; // mm's name, after its offset there
    /* 0x6AC */ f32 unk_2CC; // likewise
    /* 0x6B0 */ f32 iceSfxTimer;
    /* 0x6B4 */ Vec3f bodyPartsPos[ENRUPPECROW_BODYPART_MAX];
} EnRuppecrow;

void EnRuppecrow_UpdatePosition(EnRuppecrow* self, PlayState* play);     // 0x52EC38
void EnRuppecrow_HandleSongCutscene(EnRuppecrow* self, PlayState* play); // 0x32F27C
void FUN_0045e008(Actor* thisx, PlayState* play);                        // 0x45E008, mm's EnRuppecrow_Destroy
void FUN_004a48b4(Actor* thisx, PlayState* play);                        // 0x4A48B4, mm's EnRuppecrow_Draw

#ifdef __cplusplus
}
#endif

#endif
