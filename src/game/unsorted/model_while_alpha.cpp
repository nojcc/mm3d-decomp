/* armcc 5.04 b82 matched TU. */
/* FUN_00457164 (0x457164): makes its model the first time it is seen, and draws it. Written from the game's code. */
#include "global.h"

typedef struct Unk457164 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC];
    /* 0x204 */ f32 alpha;
    /* 0x208 */ char unk_208[0xC];
    /* 0x214 */ Model* model;
} Unk457164;

extern "C" {

void FUN_00457164(Actor* thisx, PlayState* play) {
    Unk457164* self = (Unk457164*)thisx;

    if (self->alpha <= 0.0f) {
        return;
    }
    {
        if (self->alpha > 1.0f) {
            self->alpha = 1.0f;
        }
        if (self->model == NULL) {
            ZARInfo* zarInfo = FUN_001f4fec(thisx, play, &self->model, 5, NULL);
            CmabResource* anim = FUN_001f269c(zarInfo, 1);
            self->model->materialAnim->SetAnim(anim);
            self->model->materialAnim->SetSpeed(1.0f);
            self->model->materialAnim->SetLoop(true);
        }
        if (self->model != NULL) {
            FUN_001fe898(self->model, &thisx->modelMtx);
            FUN_0020a898(self->model, 0);
        }
    }
}
}
