// The Moon's children actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Js/z_en_js.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_JS_H
#define MM3D_Z_EN_JS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnJs;

typedef void (*EnJsActionFunc)(struct EnJs*, PlayState*);

// MM3D's skeleton animations are indices; mm's gMoonChildStandingAnim is the fifth.
#define ENJS_ANIM_RUNNING ((struct AnimationHeader*)0) // mm's gMoonChildRunningAnim
#define ENJS_ANIM_STANDING ((struct AnimationHeader*)4)

#define ENJS_GET_TYPE(thisx) ((thisx)->params & 0xF)
#define ENJS_GET_EXIT_INDEX(thisx) (((thisx)->params & 0x3F0) >> 4)

// MM3D's: the sound as a Moon child sends the player into the Moon's dungeons (func_80969898); not in mm.
#define ENJS_SFX_ENTER_DUNGEON 0x100079F

typedef struct EnJs {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ ColliderCylinder collider;
    /* 0x2E0 */ char unk_2E0[0x6F4];
    /* 0x9D4 */ u16 unk_2B8;
    /* 0x9D6 */ char unk_9D6[0x4];
    /* 0x9DA */ s16 csIdList[2];
    /* 0x9DE */ s16 csIdIndex;
    /* 0x9E0 */ EnJsActionFunc actionFunc;
} EnJs;

s32 func_80968E38(s32 arg0);                     // 0x2F20C4
s32 func_809692A8(s32 arg0);                     // 0x521D8C
void func_8096A38C(EnJs* self, PlayState* play); // 0x30F9A0
void func_8096A1E8(EnJs* self, PlayState* play); // 0x2AC0B8
void func_8096A2C0(EnJs* self, PlayState* play); // 0x30F8D0
void func_80968A5C(EnJs* self);                  // 0x2D5770
s32 EnJs_GetRemainingMasks(void);                // 0x46AA58
void func_8096971C(EnJs* self, PlayState* play); // 0x5872B8
void func_80969748(EnJs* self, PlayState* play); // 0x30F19C
void func_80969898(EnJs* self, PlayState* play); // 0x2ABA5C
void func_80969B5C(EnJs* self, PlayState* play); // 0x5228F0

// Starts an animation; running is half as fast again and sets the skeleton's byte at +0x89. Inlined; the name is ours.
static inline void EnJsSkeleton_MorphToLoop(SkelAnime* skeleton, struct AnimationHeader* animation, f32 morphFrames) {
    Animation_MorphToLoop(skeleton, animation, morphFrames);
    if (animation == ENJS_ANIM_RUNNING) {
        skeleton->unk_3C.playSpeed *= 1.5f;
        SkelAnime_SetUnk89(skeleton, true);
    } else {
        SkelAnime_SetUnk89(skeleton, false);
    }
}

#ifdef __cplusplus
}
#endif

#endif
