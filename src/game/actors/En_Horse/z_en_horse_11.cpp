/* armcc 5.04 b82 matched TU. */
/* FUN_0039c234 (0x39C234): sets its skeleton up once its object is loaded. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

void FUN_0039c234(Actor* thisx, PlayState* play) {
    EnHorse* self = (EnHorse*)thisx;

    if (Object_IsLoaded(&play->objectCtx, self->objectSlot)) {
        thisx->objectSlot = self->objectSlot;
        Actor_SetObjectDependency(play, thisx);
        thisx->update = FUN_002b5ccc;
        if (self->unk_1EC & 1) {
            if (self->type == 3) {
                FUN_004e7848(thisx, play, &self->skelAnime, (void*)0, NULL, (SkelJoint*)self->jointTable,
                             (SkelJoint*)self->morphTable, 26);
            } else {
                FUN_004e7848(thisx, play, &self->skelAnime, (void*)1, NULL, (SkelJoint*)self->jointTable,
                             (SkelJoint*)self->morphTable, 26);
            }
        } else {
            FUN_004e7848(thisx, play, &self->skelAnime, (void*)0, sAnimationHeaders[self->type][0],
                         (SkelJoint*)self->jointTable, (SkelJoint*)self->morphTable, 25);
        }
        FUN_0050f550(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]);
    }
}
}
