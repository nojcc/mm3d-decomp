/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Prz/z_en_prz.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_80A76634 waits
 * 15 frames where mm's waits 10 (30 frames a second, 0x27CBFC). func_80A762C0 is static (MM3D inlines it).
 * FUN_00542598 is mm's func_80A76070 and FUN_00561ec8 its func_80A763E8. */
#include "game/actors/En_Prz/z_en_prz.h"

extern "C" {

static s32 func_80A762C0(EnPrz* self, PlayState* play) {
    CollisionPoly* sp54;
    Vec3f sp48;
    s32 bgId;
    Vec3f sp38;

    Math_Vec3f_Copy(&sp38, &self->actor.world.pos);

    sp38.x += Math_SinS(self->actor.world.rot.y) * 40.0f;
    sp38.z += Math_CosS(self->actor.world.rot.y) * 40.0f;

    if (BgCheck_EntityLineTest1(&play->colCtx, &self->actor.world.pos, &sp38, &sp48, &sp54, true, false, false, true,
                                &bgId)) {
        return true;
    }
    return false;
}

void func_80A76634(EnPrz* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    FUN_00542598(self, self->unk_1E4, play);

    if (ABS_ALT(BINANG_SUB(self->actor.world.rot.y, self->unk_1E4)) < 0x100) {
        if (func_80A762C0(self, play) != 0) {
            self->unk_1E4 += 0x1500;
            self->unk_1E4 += TRUNCF_BINANG(Rand_ZeroFloat(5000.0f));
        } else if ((player->stateFlags1 & PLAYER_STATE1_8000000) && (player->actor.floorHeight < 30.0f)) {
            self->actionFunc = FUN_00561ec8;
        } else {
            self->unk_1EE = 15;
            self->unk_1EA = 1;
            self->actionFunc = FUN_00561ec8;
        }
    }
}
}
