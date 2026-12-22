/* armcc 5.04 b82 matched TU. */
/* FUN_0046c118 (0x46C118): starts an object's first material animation, looping and stopped, on a model of type 1.
 * Written from the game's code. */
#include "global.h"

struct Unk46C118 {
    /* 0x000 */ char unk_000[0x15C];
    /* 0x15C */ char unk_15C[4];
}; // size = 0x160

struct B46C118 {
    /* 0x00 */ u8 type;
    /* 0x01 */ char unk_01[0x17];
    /* 0x18 */ struct Model* model;
}; // size = 0x1C

extern "C" {

void FUN_0046c118(Unk46C118* self, B46C118* part) {
    Model* model = part->model;
    if (model != NULL && part->type == 1) {
        AnimPlayer* player = model->materialAnim;
        player->SetAnim((CmabResource*)FUN_001f269c((ZARInfo*)self->unk_15C, 0));
        player->SetLoop(1);
        player->SetSpeed(0.0f);
    }
}
}
