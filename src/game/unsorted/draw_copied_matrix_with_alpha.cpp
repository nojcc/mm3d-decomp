/* armcc 5.04 b82 matched TU. */
/* FUN_00498f9c (0x498F9C): draws the model with its alpha. Written from the game's code.
 *
 * FUN_002ac5ac (0x2AC5AC): from zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Demo_Moonend/z_demo_moonend.c,
 * func_80C17B60, with `this` as `self`. MM3D's: FUN_00498f9c is where mm has func_80C17FCC, cue 2 also sets the alpha
 * to 1 (0x2AC638), there is a cue 3 (0x2AC640), and while it lasts the alpha rises by 1/150 a frame up to 1
 * (0x2AC670-0x2AC6A0). */
#include "global.h"

typedef struct Unk498F9C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* model;
    /* 0x1FC */ char unk_1FC[0x18];
    /* 0x214 */ u16 cueType; // mm's name
    /* 0x216 */ u16 cueId;   // mm's name
    /* 0x218 */ char unk_218[0x4];
    /* 0x21C */ f32 alpha;
} Unk498F9C;

extern "C" {

void FUN_00498f9c(Unk498F9C* self, PlayState* play) {
    Mtx34 mtx(self->actor.modelMtx);

    FUN_0020eac4((struct Model*)self->model, 4, 0, 1.0f, 1.0f, 1.0f, self->alpha);
    FUN_001fe898(self->model, &mtx);
    FUN_0020a898(self->model, 0);
}

void FUN_002ac5ac(Unk498F9C* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, self->cueType)) {
        u16 cueId = play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id;

        Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, self->cueType));
        if (self->cueId != cueId) {
            self->cueId = cueId;
            switch (self->cueId) {
                case 1:
                    self->actor.draw = NULL;
                    break;

                case 2:
                    self->actor.draw = (ActorFunc)FUN_00498f9c;
                    self->alpha = 1.0f;
                    break;

                case 3:
                    self->actor.draw = (ActorFunc)FUN_00498f9c;
                    break;

                default:
                    break;
            }
        }
        if ((self->cueId == 2) || (self->cueId == 3)) {
            Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_RAINBOW);
            if ((self->cueId == 3) && (self->alpha < 1.0f)) {
                self->alpha += 1.0f / 150.0f;
                self->alpha = CLAMP_MAX(self->alpha, 1.0f);
            }
        }
    } else {
        self->actor.draw = NULL;
    }
}
}
