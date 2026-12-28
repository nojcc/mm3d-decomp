/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Fireshield/z_obj_fireshield.c.
 * func_80A4CC54, and func_80A4CCBC (NON_MATCHING; it takes play, as the action function it is), whose next action
 * is FUN_0046b834 (mm's func_80A4CD28, an empty function the game shares). `this` is `self`. The two flag words are the
 * adjacent tables at 0x7AB9D8.
 * FUN_004a88c4 is mm's ObjFireshield_Destroy; MM3D also frees the model at +0x26C (func_0048E654, 0x4A88E4). */
#include "game/actors/Obj_Fireshield/z_obj_fireshield.h"

extern "C" {

s32 D_80A4D884[] = { 0, 0, 0, 0 };
s32 D_80A4D894[] = { 0, 0, 0, 0 };

void func_80A4CC54(ObjFireshield* self) {
    s32 flags = OBJFIRESHIELD_GET_FLAGS(&self->actor);
    s32 bit = 1 << (flags & 0x1F);

    self->actionFunc = func_80A4CCBC;
    D_80A4D884[(flags & ~0x1F) >> 5] |= bit;
    D_80A4D894[(flags & ~0x1F) >> 5] |= bit;
}

#ifdef NON_MATCHING
// 15 words off: register allocation. The game loads the first flag word into r4 (saved) before shifting the bit;
// armcc fits it in r0 to r3 and ip.
void func_80A4CCBC(ObjFireshield* self, PlayState* play) {
    s32 flags = OBJFIRESHIELD_GET_FLAGS(&self->actor);

    self->actionFunc = FUN_0046b834;
    D_80A4D884[(flags & ~0x1F) >> 5] &= ~(1 << (flags & 0x1F));
    D_80A4D894[(flags & ~0x1F) >> 5] &= ~(1 << (flags & 0x1F));
}
#endif

void FUN_0046b834(ObjFireshield* self, PlayState* play) {
}

void FUN_004a88c4(Actor* thisx, PlayState* play) {
    ObjFireshield* self = (ObjFireshield*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    func_0048E654(&self->model);
}
}
