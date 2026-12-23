/* armcc 5.04 b82 matched TU. */
/* func_80A85304 (0x488870): fades between its two models by height, the nearer one last. Written from the game's code.
 */
#include "global.h"
#include "game/actors/Obj_Purify/z_obj_purify.h"

extern "C" {

void func_80A85304(Actor* thisx, PlayState* play) {
    ObjPurify* self = (ObjPurify*)thisx;
    Mtx34 mtx(thisx->modelMtx);
    u8 order[2];
    f32 blend;
    s32 i;

    if (self->unk168[0] > self->unk168[1]) {
        order[0] = 1;
        order[1] = 0;
    } else {
        order[0] = 0;
        order[1] = 1;
    }
    blend = (thisx->home.pos.y - self->unk168[1]) * (1.0f / 70.0f);
    FUN_0020eac4((struct Model*)self->unk_214[2], 4, 2, 0.0f, 0.0f, 0.0f, blend);
    FUN_0020eac4((struct Model*)self->unk_214[3], 4, 2, 0.0f, 0.0f, 0.0f, 1.0f - blend);
    for (i = 0; i < 2; i++) {
        s32 index = order[i];

        CopyF32(&mtx.mf[1][3], &thisx->home.pos.y);
        if (self->unk_214[2 + index] != NULL) {
            FUN_001fe898(self->unk_214[2 + index], &mtx);
            FUN_0020a898(self->unk_214[2 + index], 0);
        }
    }
}
}
