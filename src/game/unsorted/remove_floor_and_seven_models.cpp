/* armcc 5.04 b82 matched TU. */
/* FUN_00328508 (0x328508): removes its floor, stops its animation and frees its models. Written from the game's code.
 */
#include "global.h"

class Unk328508Part {
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct Unk328508 { /* 0x000 */
    DynaPolyActor dyna;
    char part[0x794 - 0x20C];
    void* models[7];
    char p[0x934 - 0x7B0];
    ColliderCylinder collider;
};

extern "C" {

void FUN_00328508(Unk328508* self, PlayState* play) {
    s32 i;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyCylinder(play, &self->collider);
    ((Unk328508Part*)self->part)->v6();
    for (i = 0; i < 7; i++) {
        func_0048E654(&self->models[i]);
    }
}
}
