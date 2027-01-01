/* armcc 5.04 b82 matched TU. */
/* FUN_00288528 (0x288528): once one of the play state's halfwords at +0xCDFA and +0xCDFC is set, raises the actor to
 * y 0 (from -300 for the value 1 at +0xCDFC), then spawns a Deku Flower (0x288610) and goes on with FUN_002ad104.
 * FUN_002ad104 (0x2AD104): moves the float at +0x2060 towards 0. Written from the game's code. */
#include "global.h"

typedef struct Unk2AD104 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x1D7C];
    /* 0x1F74 */ void (*actionFunc)(struct Unk2AD104* self);
    /* 0x1F78 */ char unk_1F78[0xE8];
    /* 0x2060 */ f32 unk_2060;
    /* 0x2064 */ u8 unk_2064;
} Unk2AD104;

extern "C" {

void FUN_002ad104(Unk2AD104* self); // 0x2AD104

void FUN_00288528(Unk2AD104* self, PlayState* play) {
    if (play->unk_CDFA != 0 || play->unk_CDFC != 0) {
        self->unk_2064 = 1;

        if (play->unk_CDFC == 1) {
            self->actor.world.pos.y = -300.0f;
            self->unk_2060 = 100.0f;
            play->unk_CDFC++;
        }

        Math_SmoothStepToF(&self->actor.world.pos.y, 0.0f, 0.05f, 6.0f, 0.001f);
        Math_SmoothStepToF(&self->unk_2060, 0.0f, 0.01f, 0.5f, 0.4f);

        if ((s32)self->actor.world.pos.y >= 0) {
            gCommonData.save.unk_12CE |= 0x80;
            play->unk_CDFA = 2;
            Actor_Spawn(&play->actorCtx, play, ACTOR_OBJ_ETCETERA, 5.0f, 202.0f, 294.0f, 0, 0, 0, 128, 1);
            self->actionFunc = FUN_002ad104;
        }
    }
}

void FUN_002ad104(Unk2AD104* self) {
    Math_SmoothStepToF(&self->unk_2060, 0.0f, 0.02f, 0.8f, 0.4f);
}
}
