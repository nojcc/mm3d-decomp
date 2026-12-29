// The Deku Butler. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dno/z_en_dno.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DNO_H
#define MM3D_Z_EN_DNO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDno;

typedef void (*EnDnoActionFunc)(struct EnDno*, PlayState*);

typedef struct EnDno {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnDnoActionFunc actionFunc;
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ ColliderCylinder collider;
    /* 0x2E0 */ char unk_2E0[0xA98];
    /* 0xD78 */ s32 animIndex;
    /* 0xD7C */ char unk_D7C[0x80];
    /* 0xDFC */ u16 unk_3B0; // mm's names, after their offsets there
    /* 0xDFE */ char unk_DFE[0x36];
    /* 0xE34 */ s8 unk_44E;
    /* 0xE35 */ char unk_E35[0x3];
    /* 0xE38 */ s16 unk_452;
    /* 0xE3A */ char unk_E3A[0x2];
    /* 0xE3C */ f32 unk_454;
    /* 0xE40 */ s32 getItemId;
    /* 0xE44 */ char unk_E44[0x4];
    /* 0xE48 */ Actor* unk_460; // mm's name, after its offset there
    /* 0xE4C */ char unk_E4C[0x2];
    /* 0xE4E */ s16 unk_466; // mm's name, after its offset there
    /* 0xE50 */ u8 cueId;
} EnDno;

#define NA_SE_EV_CLOSE_AMBRELLA 0x10003B4

#define EN_DNO_GET_RACE_STARTED_SWITCH_FLAG(thisx) (((thisx)->params >> 7) & 0x7F)

#define EN_DNO_ANIM_START_RACE_START 0
#define EN_DNO_ANIM_PRAYER_LOOP 6
#define EN_DNO_ANIM_CLOSE_PARASOL 7
#define EN_DNO_ANIM_IDLE 13

#define QUEST_SONG_SONATA 0x06
#define WEEKEVENTREG_27_01 PACK_WEEKEVENTREG_FLAG(27, 0x01)
#define EN_DNO_ANIM_IDLE_WITH_CANDLE 14
#define EN_DNO_ANIM_SHOCK_START 17
#define EN_DNO_ANIM_SHOCK_LOOP 18
#define EN_DNO_ANIM_GRIEVE 19

extern AnimationSpeedInfo sEnDnoAnimationSpeedInfo[]; // 0x00673C98, mm's sAnimationSpeedInfo

void func_80A71B04(EnDno* self, PlayState* play);                                    // 0x309884
void EnDno_DoNothing(EnDno* self, PlayState* play);                                  // 0x56470C
void func_80A71B68(EnDno* self, PlayState* play);                                    // 0x4F7FB0
void func_80A71C3C(EnDno* self, PlayState* play);                                    // 0x4C451C
void func_80A72438(EnDno* self, PlayState* play);                                    // 0x4C44C8
void func_80A724B8(EnDno* self, PlayState* play);                                    // 0x414840
void func_80A72598(EnDno* self, PlayState* play);                                    // 0x4AEC38
void func_80A725E0(EnDno* self, PlayState* play);                                    // 0x3E9DF4
void FUN_002c9418(EnDno* self, PlayState* play);                                     // 0x2C9418, mm's func_80A725F8
void func_80A732C8(EnDno* self, PlayState* play);                                    // 0x559204
s32 EnDno_ActorPathing_UpdateActorInfo(PlayState* play, ActorPathing* actorPath);    // 0x418B18
void EnDno_Update(Actor* thisx, PlayState* play);                                    // 0x396960
void EnDno_Draw(Actor* thisx, PlayState* play);                                      // 0x39681C
s32 EnDno_OverrideLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x411B50
void FUN_003e26bc(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x3E26BC: EnDno_Draw's post limb draw

#ifdef __cplusplus
}
#endif

#endif
