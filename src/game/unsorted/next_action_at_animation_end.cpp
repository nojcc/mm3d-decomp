/* armcc 5.04 b82 matched TU. */
/* FUN_00443e5c (0x443E5C): faces the player until the animation ends, then plays animation 5. FUN_00443ee8
 * (0x443EE8): changes the actor's action once the animation ends. FUN_004e7aec (0x4E7AEC): once the animation ends,
 * stops the actor for 180 frames with animation 8. FUN_004eeb08 (0x4EEB08): once the animation ends, plays animation
 * 5. Written from the game's code. */
#include "global.h"

typedef void (*Unk443E5CFunc)(Unk443E5C* self, PlayState* play);

// The animation's state inside a SkelAnime, from +0x3C. The game takes its address by itself.
struct AnimState {
    /* 0x00 */ struct AnimationHeader* animation;
    /* 0x04 */ f32 morphWeight;
    /* 0x08 */ f32 morphRate;
    /* 0x0C */ f32 curFrame;
    /* 0x10 */ f32 playSpeed;
    /* 0x14 */ f32 startFrame;
    /* 0x18 */ f32 endFrame;
}; // size = 0x1C

struct Unk443E5C {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[6];
    /* 0x01FE */ s16 timer;
    /* 0x0200 */ char unk_0200[0x4B80];
    /* 0x4D80 */ SkelAnime skelAnime;
    /* 0x4E0C */ char unk_4E0C[0x1018];
    /* 0x5E24 */ Unk443E5CFunc actionFunc;
}; // size = 0x5E28

extern "C" {

void FUN_00443e5c(Unk443E5C* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 dx = player->actor.world.pos.x - self->actor.world.pos.x;
    f32 dz = player->actor.world.pos.z - self->actor.world.pos.z;
    self->actor.world.rot.y = Math_Atan2S(dx, dz);
    SkelAnime* skelAnime = &self->skelAnime;
    AnimState* state = (AnimState*)&self->skelAnime.animation;
    if (FUN_004cfac0(skelAnime, state->endFrame, 1.0f / 1.5f)) {
        Animation_MorphToLoop(skelAnime, (struct AnimationHeader*)5, 0.0f);
        self->actionFunc = FUN_003e8a74;
    }
}

void FUN_00443ee8(Unk443E5C* self) {
    SkelAnime* skelAnime = &self->skelAnime;
    AnimState* state = (AnimState*)&self->skelAnime.animation;
    if (FUN_004cfac0(skelAnime, state->endFrame, 1.0f / 1.5f)) {
        self->actionFunc = FUN_0046cd90;
    }
}

void FUN_004e7aec(Unk443E5C* self) {
    SkelAnime* skelAnime = &self->skelAnime;
    AnimState* state = (AnimState*)&self->skelAnime.animation;
    if (FUN_004cfac0(skelAnime, state->endFrame, 1.0f / 1.5f)) {
        self->timer = 180;
        self->actor.speed = 0.0f;
        Animation_MorphToLoop(skelAnime, (struct AnimationHeader*)8, 0.0f);
        self->actionFunc = FUN_0046cd90;
    }
}

void FUN_004eeb08(Unk443E5C* self) {
    SkelAnime* skelAnime = &self->skelAnime;
    AnimState* state = (AnimState*)&self->skelAnime.animation;
    if (FUN_004cfac0(skelAnime, state->endFrame, 1.0f / 1.5f)) {
        Animation_MorphToLoop(skelAnime, (struct AnimationHeader*)5, 0.0f);
        self->actionFunc = FUN_003e8a74;
    }
}
}
