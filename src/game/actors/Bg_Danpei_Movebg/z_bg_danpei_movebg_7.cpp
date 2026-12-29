/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Danpei_Movebg/z_bg_danpei_movebg.c.
 * func_80AF6EA8. mm's `this` is `self`. MM3D's: the mesh and the model are taken by index (0x4431C0, 0x4431F8), and
 * mm's gSegments line is absent. */
#include "game/actors/Bg_Danpei_Movebg/z_bg_danpei_movebg.h"

extern "C" {

#ifdef NON_MATCHING
// About 15 words off: the order in which the path's arguments are loaded (0x44320C to 0x443240).
void func_80AF6EA8(BgDanpeiMovebg* self, PlayState* play) {
    Actor* thisx = &self->dyna.actor;

    if (SubS_IsObjectLoaded(self->objectSlot, play)) {
        self->dyna.actor.objectSlot = self->objectSlot;
        self->dyna.actor.draw = FUN_004e0c0c;
        Actor_ProcessInitChain(thisx, D_0065C7C0);
        DynaPolyActor_LoadMesh(play, &self->dyna,
                               (CollisionHeader*)FUN_00334434(thisx, play, D_0065C7BC[BGDANPEIMOVEBG_GET_TYPE(thisx)]));
        FUN_001f4fec(thisx, play, &self->model, D_0065C7B8[BGDANPEIMOVEBG_GET_TYPE(thisx)], NULL);

        if (BGDANPEIMOVEBG_GET_TYPE(thisx) == 0) {
            self->dyna.actor.gravity = 0.0f;
            self->dyna.actor.speed = 1.0f;
            FUN_003b8bec(play, &thisx->world.pos, thisx, &self->actorPath, play->setupPathList,
                         BGDANPEIMOVEBG_GET_PATH_INDEX(thisx), 0, 0, 0, 0);
            self->actionFunc = func_80AF70FC;
        }
    }
}
#endif
}
