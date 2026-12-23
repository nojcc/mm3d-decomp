/* armcc 5.04 b82 matched TU. */
/* FUN_0045c398 (0x45C398): as mm's EnNimotsu_Draw: draws its model and its shadow. Written from the game's code. */
#include "global.h"

typedef struct Unk45C398 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xA0];
    /* 0x298 */ Model* model;
} Unk45C398;

extern "C" {

void FUN_0045c398(Actor* thisx, PlayState* play) {
    Unk45C398* self = (Unk45C398*)thisx;

    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
        Vec3f pos;
        Vec3f scale;

        pos.x = self->actor.world.pos.x + 7.0f;
        CopyF32(&pos.y, &self->actor.world.pos.y);
        pos.z = self->actor.world.pos.z + 2.0f;
        scale.x = scale.y = scale.z = 0.2f;
        func_800BC620(&pos, &scale, 255, play);
    }
}
}
