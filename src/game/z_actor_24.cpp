/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_actor.c.
 * Actor_Destroy is FUN_00191238, by its place among z_actor.cpp's functions, with MM3D's additions. It is a file of
 * its own: func_800BA798 (z_actor.cpp) calls it and does not match with it in the same file. */
#include "global.h"
#include "unk_17f1f4.h"

extern "C" {

// FUN_00191238 (0x191238): mm's Actor_Destroy. MM3D's also deletes the actor's models (the array at 0x180, 0x19127C,
// and the one at 0x1D0, 0x19129C) and its material (0x1912A8), and clears the actor from every camera's focalActor
// and target, the last camera first (0x1912D4 to 0x191360), and from two of the sub-cameras' focal actors
// (FUN_0018eb1c, FUN_0018efb0).
void FUN_00191238(Actor* actor, PlayState* play) {
    Unk1097F4* mgr;
    Camera* camera;
    u32 i;
    s32 camId;

    if (actor->init == NULL) {
        if (actor->destroy != NULL) {
            actor->destroy(actor, play);
            actor->destroy = NULL;
        }
    }

    mgr = FUN_001f19e8();
    for (i = 0; i < ARRAY_COUNT(actor->unk_180); i++) {
        FUN_001ee4b4(mgr, actor->unk_180[i]);
        actor->unk_180[i] = NULL;
    }
    FUN_001ee4b4(mgr, actor->unk_1D0);
    actor->unk_1D0 = NULL;
    actor->unk_1D4 = 3;

    if (actor->unk_17C != NULL) {
        ((Unk1D7194*)actor->unk_17C)->~Unk1D7194();
        FUN_001dace8(D_0072F7F0, actor->unk_17C);
        actor->unk_17C = NULL;
    }

    for (camId = CAMERA_COUNT - 1; camId >= 0; camId--) {
        camera = play->cameraPtrs[camId];
        if (camera != NULL) {
            if (camera->focalActor == actor) {
                camera->focalActor = NULL;
            }
            if (camera->target == actor) {
                camera->target = NULL;
            }
        }
    }

    FUN_0018eb1c(actor);
    FUN_0018efb0(actor);
}
}
