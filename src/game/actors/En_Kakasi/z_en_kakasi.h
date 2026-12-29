// Pierre the Scarecrow. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Kakasi/z_en_kakasi.h, as far as it is used.
#ifndef MM3D_Z_EN_KAKASI_H
#define MM3D_Z_EN_KAKASI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SUB_CAM_ID_DONE 0
#define ENKAKASI_ABOVE_GROUND_TYPE 2
#define KAKASI_GET_ABOVE_GROUND(thisx) ((thisx)->params & 0x1)

#define EVENTINF_17 0x17                                    // mm's
#define WEEKEVENTREG_83_01 PACK_WEEKEVENTREG_FLAG(83, 0x01) // mm's

struct EnKakasi;

typedef void (*EnKakasiActionFunc)(struct EnKakasi*, PlayState*);

typedef enum EnKakasiAnimation {
    /* 0 */ ENKAKASI_ANIM_ARMS_CROSSED_ROCKING, // arms crossed and rocking back and forth
    /* 1 */ ENKAKASI_ANIM_SIDEWAYS_SHAKING,
    /* 2 */ ENKAKASI_ANIM_HOPPING_REGULAR,    // bounce bounce bounce (repeat)
    /* 3 */ ENKAKASI_ANIM_SPIN_REACH_OFFER,   // spin and then reaching toward player
    /* 4 */ ENKAKASI_ANIM_TWIRL,              // slower cinimatic twirl
    /* 5 */ ENKAKASI_ANIM_ARMS_CROSSED_STILL, // arms crossed but still, also some noise sfx
    /* 6 */ ENKAKASI_ANIM_WAVE,               // "wave" short sideways shake, stops early, partial? unused?
    /* 7 */ ENKAKASI_ANIM_SLOWROLL,           // partial bounch, ends looking left, OFFER anim takes over
    /* 8 */ ENKAKASI_ANIM_IDLE,               // slow stretching wiggle, ends in regular position
    /* 9 */ ENKAKASI_ANIM_MAX
} EnKakasiAnimation;

typedef struct EnKakasi {
    /* 0x000 */ Actor actor;       // mm's picto.actor
    /* 0x1F8 */ char unk_1F8[0x4]; // mm's picto.validationFunc
    /* 0x1FC */ EnKakasiActionFunc actionFunc;
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x28C */ s16 unk_28C;
    /* 0x28E */ s16 postTeachTimer;
    /* 0x290 */ s16 aboveGroundStatus;
    /* 0x292 */ s16 unkState196;
    /* 0x294 */ char unk_294[0x8];
    /* 0x29C */ s32 animIndex;
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ s32 unkState1A8; // mm's name
    /* 0x2A8 */ s16 talkState;
    /* 0x2AA */ s16 csIdList[3];
    /* 0x2B0 */ f32 animEndFrame;
    /* 0x2B4 */ f32 unkHeight;
    /* 0x2B8 */ Vec3f unk1BC; // set by post limbdraw func for one limb
    /* 0x2C4 */ char unk_2C4[0x60];
    /* 0x324 */ s16 unk204;
    /* 0x326 */ char unk_326[0x2];
    /* 0x328 */ s16 subCamId;
    /* 0x32C */ f32 subCamFov;
    /* 0x330 */ f32 subCamFovNext;
    /* 0x334 */ Vec3f subCamEye;
    /* 0x340 */ Vec3f subCamAt;
    /* 0x34C */ Vec3f unk22C; // mm's name, after its offset there
    /* 0x358 */ Vec3f subCamEyeNext;
    /* 0x364 */ Vec3f subCamAtNext;
    /* 0x370 */ f32 songSummonDist;
    /* 0x374 */ ColliderCylinder collider;
} EnKakasi;

void func_8096FAAC(EnKakasi* self, PlayState* play);                   // 0x26B888
void EnKakasi_RisingOutOfGround(EnKakasi* self, PlayState* play);      // 0x3E8D2C
void EnKakasi_Draw(Actor* thisx, PlayState* play);                     // 0x429C5C
void FUN_003fd348(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x3FD348, EnKakasi_Draw's limb callback
void EnKakasi_Update(Actor* thisx, PlayState* play);                   // 0x429CA0
void EnKakasi_SetupIdleRisen(EnKakasi* self);                          // 0x443FA0
void FUN_0037c16c(EnKakasi* self, PlayState* play);                    // 0x37C16C, mm's EnKakasi_IdleStanding
void FUN_003d0d18(Actor* thisx, PlayState* play);                      // 0x3D0D18, mm's EnKakasi_Destroy
void EnKakasi_TimeSkipDialogue(EnKakasi* self, PlayState* play);       // 0x37CB20
void FUN_0037bc00(EnKakasi* self, PlayState* play);                    // 0x37BC00, mm's EnKakasi_RegularDialogue
void FUN_0046c9bc(EnKakasi* self);                                     // 0x46C9BC, mm's EnKakasi_SetupIdleStanding
s32 FUN_00260e40(PlayState* play, Actor* thisx);                       // 0x260E40 mm's EnKakasi_ValidatePictograph
void EnKakasi_IdleRisen(EnKakasi* self, PlayState* play);              // 0x33ADF4
void EnKakasi_RisenDialogue(EnKakasi* self, PlayState* play);          // 0x46CDDC
void EnKakasi_ChangeAnim(EnKakasi* self, s32 animIndex);               // 0x2F6EB4
void EnKakasi_DiggingAway(EnKakasi* self, PlayState* play);            // 0x37B914
void EnKakasi_DancingNightAway(EnKakasi* self, PlayState* play);       // 0x4AE264
void EnKakasi_DancingRemark(EnKakasi* self, PlayState* play);          // 0x46C874
void EnKakasi_OcarinaRemark(EnKakasi* self, PlayState* play);          // 0x4D254C
void EnKakasi_TeachingSong(EnKakasi* self, PlayState* play);           // 0x4FF3F4
void EnKakasi_PostSongLearnDialogue(EnKakasi* self, PlayState* play);  // 0x4ADD3C
void EnKakasi_PostSongLearnTwirl(EnKakasi* self, PlayState* play);     // 0x50B304
void EnKakasi_SetupRiseOutOfGround(EnKakasi* self, PlayState* play);

#ifdef __cplusplus
}
#endif

#endif
