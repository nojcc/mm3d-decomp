// The Real Bombchu. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Rat/z_en_rat.h, as far
// as the functions in this directory read it.
#ifndef MM3D_Z_EN_RAT_H
#define MM3D_Z_EN_RAT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRat;

typedef void (*EnRatActionFunc)(struct EnRat*, PlayState*);

#define EN_RAT_ANIM_SPOTTED ((struct AnimationHeader*)0) // the spotted animation, an index
#define EN_RAT_ANIM_RUN 1                                // MM3D's index of gRealBombchuRunAnim
#define EN_RAT_GET_TYPE(thisx) ((thisx)->params)
#define EN_RAT_TYPE_OVERWORLD 1

typedef struct EnRat {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x3A8];
    /* 0x62C */ struct Model* unk_62C; // MM3D's: EnRat_Draw draws it with the skeleton's model
    /* 0x630 */ EnRatActionFunc actionFunc;
    /* 0x634 */ u8 hasLostTrackOfPlayer;
    /* 0x635 */ u8 shouldRotateOntoSurfaces;
    /* 0x636 */ s16 animLoopCounter;
    /* 0x638 */ s16 timer;
    /* 0x63A */ s16 stunTimer; // of mm's damageReaction union
    /* 0x63C */ Vec3f axisForwards;
    /* 0x648 */ Vec3f axisUp;
    /* 0x654 */ Vec3f axisLeft;
    /* 0x660 */ char unk_660[0xC];
    /* 0x66C */ Vec3f sparkOffsets[2];
    /* 0x684 */ char unk_684[0x4];
    /* 0x688 */ f32 attackRange;
    /* 0x68C */ f32 revivePosY;
} EnRat;

s32 EnRat_IsOnCollisionPoly(PlayState* play, Vec3f* posA, Vec3f* posB, Vec3f* posResult, CollisionPoly** poly,
                            s32* bgId); // 0x269B3C
// MM3D only: what EnRat_Draw calls after it sets a model's material up.
void FUN_00200db4(PlayState* play, Actor* actor, struct ModelMaterial* material); // 0x200DB4
void FUN_001feb28(PlayState* play, Actor* actor, struct ModelMaterial* material); // 0x1FEB28
void FUN_002af2cc(void);                                                          // 0x2AF2CC, the limb override
void FUN_002af310(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor);            // 0x2AF310, the post limb draw
void EnRat_Draw(Actor* thisx, PlayState* play);                                   // 0x3A525C
void EnRat_Idle(EnRat* self, PlayState* play);                                    // 0x55F098
void EnRat_SpottedPlayer(EnRat* self, PlayState* play);                           // 0x5581B4
void EnRat_ChasePlayer(EnRat* self, PlayState* play);                             // 0x24E8E8
void EnRat_Revive(EnRat* self, PlayState* play);                                  // 0x26FE54
void EnRat_PostDetonation(EnRat* self, PlayState* play);                          // 0x2A567C
void EnRat_Bounced(EnRat* self, PlayState* play);                                 // 0x2A7E28
void EnRat_Explode(EnRat* self, PlayState* play);                                 // 0x3BBF58
void EnRat_InitializeAxes(EnRat* self);                                           // 0x4B07E8

#ifdef __cplusplus
}
#endif

#endif
