/* armcc 5.04 b82 matched TU. */
/* FUN_0041364c (0x41364C): at its animation's end spawns the actor 0x211 and gives it the focus. Written from the
 * game's code. */
#include "global.h"
#include "game/actors/En_Bomjima/z_en_bomjima.h"

// The actor 0x211 it adds, as far as FUN_0041364c writes it.
typedef struct Unk41364CChild {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ s16 unk_200;
    /* 0x204 */ f32 unk_204;
} Unk41364CChild;

extern "C" {

void FUN_0041364c(EnBomjima* self, PlayState* play) {
    if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
        Unk41364CChild* child = (Unk41364CChild*)Actor_Spawn(&play->actorCtx, play, 0x211, self->unk_B8C.x,
                                                             self->unk_B8C.y, self->unk_B8C.z, 0, 0, 0, 0, 1);

        if (child != NULL) {
            child->unk_204 = 0.0f;
            child->unk_200 = self->unk_BD0;
            Actor_ChangeFocus(&self->actor, play, &child->actor);
            CLEAR_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(83, 0x04));
            self->unk_2BC = 0;
            self->unk_2C0 = 0;
            self->unk_2BE = 0;
            self->unk_2A2 = 0;
            self->unk_290 = 0;
            self->unk_29A = 0;
            Message_CloseTextbox(play);
            self->actionFunc = func_80BFEA94;
        }
    }
}
}
