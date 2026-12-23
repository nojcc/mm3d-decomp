/* armcc 5.04 b82 matched TU. */
/* FUN_003a7dc4 (0x3A7DC4): frees the cylinder, an effect object and three models. Written from the game's code. */
#include "global.h"

typedef struct Unk3A7DC4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x78];
    /* 0x270 */ ColliderCylinder collider;
    /* 0x2C8 */ void* model1;
    /* 0x2CC */ void* model2;
    /* 0x2D0 */ void* model3;
    /* 0x2D4 */ void* unk_2D4;
} Unk3A7DC4;

extern "C" {

void FUN_003a7dc4(Actor* thisx, PlayState* play) {
    Unk3A7DC4* self = (Unk3A7DC4*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    if (self->unk_2D4 != NULL) {
        FUN_005db6dc(FUN_00110220(), self->unk_2D4);
        self->unk_2D4 = NULL;
    }
    FUN_00208e4c(&self->model3);
    FUN_004d196c(thisx, &self->model1, &self->model2, NULL);
}
}
