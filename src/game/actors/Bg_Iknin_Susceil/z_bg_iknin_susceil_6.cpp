/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Iknin_Susceil/z_bg_iknin_susceil.c.
 * func_80C0AB44, with func_80C0A740 and func_80C0AB88 inlined. `this` is `self`; FUN_002ad28c is func_80C0ABA8, and
 * mm's unused `pad2` in func_80C0A740 is left out. The limit of 960 is the second word of the object at 0x65D99C
 * (0x523568), where mm has a word of padding and then D_80C0B0E4: the two words are one object. Its type isn't known;
 * it is a Vec2f here, as mm's D_80C0B0E8 beside it. */
#include "game/actors/Bg_Iknin_Susceil/z_bg_iknin_susceil.h"

extern "C" {

static Vec2f D_0065D99C = { 0.0f, 960.0f };
static Vec2f D_80C0B0E8 = { -320.0f, 0.0f };

static bool func_80C0A740(BgIkninSusceil* self, PlayState* play) {
    Vec3f offset;
    Player* player = GET_PLAYER(play);

    Actor_WorldToActorCoords(&self->dyna.actor, &offset, &player->actor.world.pos);

    return (D_80C0B0E8.x < offset.z) && (offset.z < D_80C0B0E8.z) && (offset.x > -240.0f) && (offset.x < D_0065D99C.z);
}

static void func_80C0AB88(BgIkninSusceil* self) {
    self->actionFunc = FUN_002ad28c;
    self->dyna.actor.velocity.y = -10.0f;
}

void func_80C0AB44(BgIkninSusceil* self, PlayState* play) {
    if (self->timer > 0) {
        self->timer -= 1;
        return;
    }

    if (func_80C0A740(self, play)) {
        func_80C0AB88(self);
    }
}
}
