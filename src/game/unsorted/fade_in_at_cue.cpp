/* armcc 5.04 b82 matched TU. */
/* FUN_0025bb48 (0x25BB48): follows its cutscene cue, and appears and fades in by the cue's id. FUN_0057a3e0
 * (0x57A3E0): follows its cutscene cue, and appears and fades in by the cue's id. Written from the game's code. */
#include "global.h"

typedef struct Unk25BB48 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ s16 timer;
    /* 0x1FE */ s16 alpha;
    /* 0x200 */ u16 cueType;
} Unk25BB48;

extern "C" {

void FUN_0025bb48(Unk25BB48* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, self->cueType)) {
        Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, self->cueType));
        switch (play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id) {
            case 2:
                self->actor.draw = FUN_00474f74;
                if (self->alpha < 255) {
                    self->alpha += 7;
                }
                if (self->alpha > 255) {
                    self->alpha = 255;
                }
                self->timer++;
                break;
            case 3:
                self->actor.draw = FUN_00474f74;
                break;
            default:
                self->actor.draw = NULL;
                self->timer = 0;
                break;
        }
    } else {
        self->actor.draw = NULL;
    }
}

void FUN_0057a3e0(Unk25BB48* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, self->cueType)) {
        Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, self->cueType));
        switch (play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id) {
            case 2:
                self->actor.draw = FUN_00474f74;
                if (self->alpha < 255) {
                    self->alpha += 7;
                }
                if (self->alpha > 255) {
                    self->alpha = 255;
                }
                self->timer++;
                break;
            case 3:
                self->actor.draw = FUN_00474f74;
                break;
            default:
                self->actor.draw = NULL;
                self->timer = 0;
                break;
        }
    } else {
        self->actor.draw = NULL;
    }
}
}
