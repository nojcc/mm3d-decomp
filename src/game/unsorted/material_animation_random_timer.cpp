/* armcc 5.04 b82 matched TU. */
/* FUN_003dbdd4 (0x3DBDD4): picks its first frame at random and makes its model with its looping material animation.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk3DBDD4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC];
    /* 0x204 */ u8 unk_204;
    /* 0x205 */ char unk_205[0x1];
    /* 0x206 */ s16 unk_206;
    /* 0x208 */ Model* model;
} Unk3DBDD4;

extern "C" {

void FUN_003dbdd4(Actor* thisx, PlayState* play) {
    Unk3DBDD4* self = (Unk3DBDD4*)thisx;

    self->unk_206 = Rand_S16Offset(0, 59);
    self->unk_204 = 0;
    ZARInfo* zarInfo = FUN_001f4fec(thisx, play, &self->model, 3, NULL);
    CmabResource* anim = FUN_001f269c(zarInfo, 2);
    self->model->materialAnim->SetAnim(anim);
    self->model->materialAnim->SetLoop(true);
    self->model->materialAnim->SetSpeed(1.0f);
}
}
