/* armcc 5.04 b82 matched TU. */
/* FUN_004bf068 (0x4BF068): destroys the collider and frees the model and the other two when there are any. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk4BF068 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ ColliderJntSph collider;
    /* 0x218 */ char unk_218[0x50];
    /* 0x268 */ void* model1;
    /* 0x26C */ void* model2;
    /* 0x270 */ void* model3;
} Unk4BF068;

extern "C" {

void FUN_004bf068(Actor* thisx, PlayState* play) {
    Unk4BF068* self = (Unk4BF068*)thisx;

    Collider_DestroyJntSph(play, &self->collider);
    FUN_004d196c(thisx, &self->model1, NULL);
    if (self->model2 != NULL) {
        FUN_004d196c(thisx, &self->model2, NULL);
    }
    if (self->model3 != NULL) {
        FUN_004d196c(thisx, &self->model3, NULL);
    }
}
}
