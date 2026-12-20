/* armcc 5.04 b82 matched TU. */
/* The lighter skeleton class at vtable 0x63A3B8 (include/grezzo/class_0063a3b8.h): its constructor, slot 6, its change
 * of animation by index and its last frame by index, and Unk63A514's change of animation (0x5B62E8), which passes no
 * morph frames and keeps the mode in unk_5D. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart; FUN_005a9350 is mm's Animation_Change by index. The destructor is
 * not defined here, so this file does not emit the vtable.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"
#include "grezzo/class_0063a3b8.h"

Unk63A3B8::Unk63A3B8() {
    zarInfo = NULL;
    animZarInfo = NULL;
    model = NULL;
    jointTable = NULL;
    morphTable = NULL;
    animation = 0;
    limbCount = 0;
    startFrame = 0.0f;
    endFrame = 0.0f;
    playSpeed = 0.0f;
    curFrame = 0.0f;
    unk_4C = 0.5f;
    unk_59 = 0;
    unk_5A = 1;
    unk_5B = 1;
}

void Unk63A3B8::vfunc_18() {
    if (model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), model);
        model = NULL;
    }
    if (limbCallbackPtr != NULL) {
        limbCallbackPtr->~Unk63A9A4();
        limbCallbackPtr = NULL;
    }
}

extern "C" void FUN_005a9350(Unk63A3B8* skelAnime, s32 animation, u8 mode, f32 loopStart, f32 endFrame, f32 startFrame,
                             f32 playSpeed, f32 morphFrames) {
    FUN_005a901c(skelAnime, animation, loopStart, endFrame, startFrame, playSpeed, morphFrames);
    skelAnime->mode = mode;
}

extern "C" s32 FUN_0060a69c(Unk63A3B8* skelAnime, s32 animation) {
    if (skelAnime->animZarInfo != NULL) {
        CsabResource* csab = (CsabResource*)FUN_0022dd3c(skelAnime->animZarInfo, animation);

        if (csab != NULL) {
            CsabHeader* file = csab->file;
            CsabAnim* anim = (CsabAnim*)((u8*)file + file->animOffset);

            return anim->frameCount;
        }
    }
    return -1;
}

#ifdef NON_MATCHING
// 1 word off: the game reads playSpeed through r4, the copy of skelAnime, and the other fields through r0. A
// full loop running backwards past -1 doubles endFrame and adds 1 to it, as the game's bytes do.
extern "C" s32 FUN_005a916c(Unk63A3B8* skelAnime, PlayState* play) {
    s32 ret = false;
    f32 frame;

    skelAnime->curFrame += 2.0f * (skelAnime->playSpeed * skelAnime->unk_4C);
    if (skelAnime->mode == 0 || skelAnime->mode == 1) {
        if (skelAnime->playSpeed < 0.0f && skelAnime->curFrame <= -1.0f) {
            skelAnime->endFrame += skelAnime->endFrame + 1.0f;
        } else if (skelAnime->playSpeed >= 0.0f && skelAnime->endFrame < skelAnime->curFrame) {
            skelAnime->curFrame -= skelAnime->endFrame + 1.0f;
        }
    } else if (skelAnime->mode == 4 || skelAnime->mode == 5) {
        if (skelAnime->playSpeed < 0.0f && skelAnime->curFrame < skelAnime->startFrame - 1.0f) {
            skelAnime->curFrame = skelAnime->curFrame - skelAnime->startFrame + 1.0f + skelAnime->endFrame;
        } else if (skelAnime->curFrame >= skelAnime->endFrame) {
            skelAnime->curFrame = skelAnime->curFrame - skelAnime->endFrame - 1.0f + skelAnime->startFrame;
        }
    } else {
        if (skelAnime->playSpeed >= 0.0f && skelAnime->endFrame < skelAnime->curFrame) {
            skelAnime->curFrame = skelAnime->endFrame;
            ret = true;
        } else if (0.0f > skelAnime->playSpeed && skelAnime->curFrame <= -1.0f) {
            CopyF32(&skelAnime->curFrame, &skelAnime->endFrame);
            ret = true;
        }
    }
    if (skelAnime->unk_5C == 1) {
        frame = (s32)(skelAnime->curFrame + 0.5f);
    } else {
        frame = skelAnime->curFrame;
    }
    FUN_005a89fc(skelAnime, skelAnime->jointTable, skelAnime->animation, frame);
    skelAnime->morphWeight -= 2.0f * (skelAnime->morphRate * skelAnime->unk_4C);
    if (skelAnime->morphWeight > 0.0f) {
        FUN_005a8d70(skelAnime, skelAnime->jointTable, skelAnime->morphTable, skelAnime->limbCount);
    } else {
        skelAnime->morphWeight = 0.0f;
        skelAnime->morphRate = 0.0f;
    }
    return ret;
}
#endif

extern "C" void FUN_005b62e8(Unk63A514* skelAnime, s32 animation, u8 mode, f32 loopStart, f32 endFrame, f32 startFrame,
                             f32 playSpeed) {
    FUN_005a901c(skelAnime, animation, loopStart, endFrame, startFrame, playSpeed, 0.0f);
    skelAnime->unk_5D = mode;
}
