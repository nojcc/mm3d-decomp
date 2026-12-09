/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigpamet/z_en_bigpamet.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's read of the
 * snapper's current frame, FUN_004d19ec, which func_80A2855C calls once into a local where mm reads
 * snapperSkelAnime.curFrame three times. func_80A28618 is static because MM3D inlines it. func_80A282C8 keeps
 * kicking up dust while unk_29E > 23 (mm: >= 16, the count scaled to 30 frames a second) and inlines func_80A28378
 * (static). */
#include "game/actors/En_Bigpamet/z_en_bigpamet.h"

extern "C" {

static void func_80A28378(EnBigpamet* self) {
    self->actor.parent->params = GEKKO_INIT_SNAPPER;
    self->actor.speed = 0.0f;
    self->actionFunc = func_80A283A0;
}

void func_80A282C8(EnBigpamet* self, PlayState* play) {
    if (Math_SmoothStepToF(&self->actor.world.pos.y, self->actor.floorHeight, 0.7f, 30.0f, 10.0f) < 1.0f) {
        self->unk_29E--;
        if (self->unk_29E > 23) {
            func_80A27970(self, play);
        }
        if (self->unk_29E == 0) {
            func_80A28378(self);
        }
    } else {
        func_80A27970(self, play);
    }
}

static void func_80A28618(EnBigpamet* self) {
    self->actor.draw = func_80A2966C;
    self->unk_CD8 = 0.5f;
    self->actor.speed = 0.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_PAMET_CUTTER_ON);
    self->actionFunc = func_80A2866C;
}

void func_80A2855C(EnBigpamet* self, PlayState* play) {
    if (SkelAnime_Update(&self->snapperSkelAnime)) {
        func_80A28618(self);
    } else {
        f32 curFrame = FUN_004d19ec(&self->snapperSkelAnime);

        if (curFrame > 2.0f) {
            self->unk_CD8 = 1.5f - ((curFrame - 2.0f) * 0.23333333f);
            self->unk_CD4 = 1.5f - ((curFrame - 2.0f) * 0.083333336f);
        } else {
            self->unk_CD4 = self->unk_CD8 = (0.25f * curFrame) + 1.0f;
        }
    }
}
}
