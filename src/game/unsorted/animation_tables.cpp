/* armcc 5.04 b82 matched TU. */
/* FUN_002f71f4 (0x2F71F4): plays one of the actor's animations, the second from its last frame. FUN_002f7280
 * (0x2F7280): plays one of the actor's animations; 2 and 3 give way to 8 or to one still playing. FUN_003ed6fc
 * (0x3ED6FC): plays one of the actor's 12 animations. FUN_003edca4 (0x3EDCA4): plays one of the actor's animations.
 * Written from the game's code. */
#include "global.h"

struct Unk2F71F4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x3C8];
    /* 0x64C */ s32 animIndex;
    /* 0x650 */ char unk_650[8];
    /* 0x658 */ f32 animEndFrame;
}; // size = 0x65C

struct Unk2F7280 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x698];
    /* 0x91C */ s32 animIndex;
    /* 0x920 */ f32 animEndFrame;
}; // size = 0x924

struct Unk3ED6FC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x60];
    /* 0x258 */ SkelAnime skelAnime;
    /* 0x2E4 */ char unk_2E4[0xA28];
    /* 0xD0C */ s16 animIndex;
}; // size = 0xD10

struct Unk3EDCA4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ SkelAnime skelAnime;
    /* 0x2E0 */ char unk_2E0[0x9C0];
    /* 0xCA0 */ u8 unk_CA0;
    /* 0xCA1 */ char unk_CA1[0x1F];
    /* 0xCC0 */ s16 animIndex;
}; // size = 0xCC4

extern "C" {

void FUN_002f71f4(Unk2F71F4* self, s32 animIndex) {
    f32 startFrame = 0.0f;
    f32 morphFrames = -4.0f;
    self->animIndex = animIndex;
    self->animEndFrame = FUN_00240c08(&self->skelAnime, *D_00678C74[animIndex]);
    if (self->animIndex == 1) {
        startFrame = self->animEndFrame;
        morphFrames = 0.0f;
    }
    FUN_0048e844(&self->skelAnime, D_00678C74[self->animIndex], 1.0f, startFrame, self->animEndFrame,
                 D_00678C98[self->animIndex], morphFrames);
}

void FUN_002f7280(Unk2F7280* self, s32 animIndex, s32 force) {
    u8 mode;
    if (animIndex == 2 || animIndex == 3) {
        if (self->animIndex == 6 || self->animIndex == 5) {
            animIndex = 8;
        } else if (self->animIndex == 8 && self->skelAnime.unk_3C.curFrame < self->skelAnime.unk_3C.endFrame &&
                   !force) {
            return;
        }
    }
    self->animIndex = animIndex;
    self->animEndFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_006251E8[animIndex]);
    mode = 2;
    if (animIndex >= 2 && animIndex != 4 && animIndex != 8) {
        mode = 0;
        if (self->skelAnime.unk_3C.animation == (struct AnimationHeader*)D_006251E8[animIndex]) {
            return;
        }
    }
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)D_006251E8[animIndex], 1.0f, 0.0f, self->animEndFrame, mode,
                 D_006251F4[animIndex]);
}

void FUN_003ed6fc(Unk3ED6FC* self, s32 animIndex, u8 mode, f32 morphFrames) {
    u8 animations[] = { 8, 7, 6, 2, 3, 4, 1, 0, 5, 10, 11, 0 };
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)animations[animIndex], 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)animations[animIndex]), mode, morphFrames);
    self->animIndex = animIndex;
}

void FUN_003edca4(Unk3EDCA4* self, s32 animIndex, u8 mode) {
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)D_00625380[animIndex][0], 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_00625380[animIndex][0]), mode, -5.0f);
    self->unk_CA0 = mode == 0 ? true : false;
    self->animIndex = animIndex;
}
}
