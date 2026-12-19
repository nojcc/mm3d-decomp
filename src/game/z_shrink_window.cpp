/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_shrink_window.c.
 * MM3D's file data has two floats of Grezzo's before mm's two statics, read only by ShrinkWindow_Draw (the alpha of
 * each pair of bars). The game has no copy of the getters and setters nothing calls. ShrinkWindow_Update's step is
 * 30.0f / framerateDivisor / 3.0f, rounded, for mm's 30 / framerateDivisor, and FUN_0019138c is its Math_StepToIGet.
 * ShrinkWindow_Draw draws the bars with two calls each to FUN_001798f4 (rectangles on the 400x240 top screen) in
 * place of mm's display list.
 * FUN_0014efd0, FUN_001b2628 and FUN_001d8b8c are mm's ShrinkWindow_Destroy, ShrinkWindow_Letterbox_SetSize and
 * ShrinkWindow_Letterbox_GetSizeTarget, named FUN_ for their look-alikes.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"

extern "C" {

void FUN_0019138c(s32* pValue, s32 target, s32 step); // 0x19138C

typedef struct {
    /* 0x0 */ s8 letterboxTarget;
    /* 0x1 */ s8 letterboxSize;
    /* 0x2 */ s8 pillarboxTarget;
    /* 0x3 */ s8 pillarboxSize;
} ShrinkWindow; // size = 0x4

f32 sLetterboxAlpha = 1.0f;
f32 sPillarboxAlpha = 1.0f;
ShrinkWindow sShrinkWindow;
ShrinkWindow* sShrinkWindowPtr;

void ShrinkWindow_Letterbox_SetSizeTarget(s32 target) {
    sShrinkWindowPtr->letterboxTarget = target;
}

s32 FUN_001d8b8c(void) {
    return sShrinkWindowPtr->letterboxTarget;
}

void FUN_001b2628(s32 size) {
    sShrinkWindowPtr->letterboxSize = size;
}

void ShrinkWindow_Init(void) {
    sShrinkWindowPtr = &sShrinkWindow;
    bzero(sShrinkWindowPtr, sizeof(sShrinkWindow));
}

void FUN_0014efd0(void) {
    sShrinkWindowPtr = NULL;
}

#ifdef NON_MATCHING
// The game keeps the step in r4 and the data base in r5; armcc swaps them.
void ShrinkWindow_Update(s32 framerateDivisor) {
    s32 step = (framerateDivisor == 3) ? 10 : (s32)(30.0f / framerateDivisor / 3.0f + 0.5f);
    s32 nextSize;

    nextSize = sShrinkWindowPtr->letterboxSize;
    FUN_0019138c(&nextSize, sShrinkWindowPtr->letterboxTarget, step);
    sShrinkWindowPtr->letterboxSize = nextSize;

    nextSize = sShrinkWindowPtr->pillarboxSize;
    FUN_0019138c(&nextSize, sShrinkWindowPtr->pillarboxTarget, step);
    sShrinkWindowPtr->pillarboxSize = nextSize;
}

typedef struct {
    /* 0x0 */ f32 top;
    /* 0x4 */ f32 bottom;
    /* 0x8 */ f32 left;
    /* 0xC */ f32 right;
} ShrinkWindowRect; // size = 0x10

void FUN_001798f4(void* obj, s32 lane, const Color_RGBAf* color, const ShrinkWindowRect* rect, s32 order); // 0x1798F4

// The game stores the colour twice, first as (1, 0, 1, 0) and then its red, blue and alpha; armcc drops the first
// stores, so the stack and the registers differ throughout.
void ShrinkWindow_Draw(void) {
    s8 letterboxSize = sShrinkWindowPtr->letterboxSize;
    s8 pillarboxSize = sShrinkWindowPtr->pillarboxSize;
    ShrinkWindowRect rect;
    Color_RGBAf color;

    if (letterboxSize > 0) {
        rect.top = 0.0f;
        rect.bottom = letterboxSize;
        rect.left = 0.0f;
        rect.right = 400.0f;
        color.r = 1.0f / 255.0f;
        color.g = 0.0f;
        color.b = 1.0f / 255.0f;
        CopyF32(&color.a, &sLetterboxAlpha);
        FUN_001798f4(func_00175BE4(), 2, &color, &rect, 2);
        rect.top = 240 - letterboxSize;
        rect.bottom = 240.0f;
        FUN_001798f4(func_00175BE4(), 2, &color, &rect, 2);
    }
    if (pillarboxSize > 0) {
        rect.top = 0.0f;
        rect.bottom = 240.0f;
        rect.left = 0.0f;
        rect.right = pillarboxSize;
        color.r = 1.0f / 255.0f;
        color.g = 0.0f;
        color.b = 1.0f / 255.0f;
        CopyF32(&color.a, &sPillarboxAlpha);
        FUN_001798f4(func_00175BE4(), 2, &color, &rect, 2);
        rect.left = 400 - pillarboxSize;
        rect.right = 400.0f;
        FUN_001798f4(func_00175BE4(), 2, &color, &rect, 2);
    }
}
#endif
}
