/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Goroiwa/z_en_goroiwa.c.
 * func_8093FC00 in its own unit: z_en_goroiwa.cpp calls it, so defining it there would inline it.
 * func_8093ED80, func_8093ECD4 and func_8093EE64 are inlined. */
#include "game/actors/En_Goroiwa/z_en_goroiwa.h"

extern "C" {

#ifdef NON_MATCHING
// 8 off, same size. The stepped index stays in r3 and the constant 1 in ip; the game keeps the index in ip and 1 in r3.
static void func_8093ECD4(EnGoroiwa* self) {
    s32 params = ENGOROIWA_GET_300(&self->actor);

    if (self->unk_1D8 < 0) {
        if ((params == ENGOROIWA_300_0) || (params == ENGOROIWA_300_1)) {
            self->unk_1D8 = self->unk_1D4 - 1;
            self->unk_1DA = -1;
            self->unk_1D6 = self->unk_1D4;
        } else if (params == ENGOROIWA_300_3) {
            self->unk_1D6 = 0;
            self->unk_1D8 = 1;
            self->unk_1DA = 1;
        }
    } else if (self->unk_1D4 < self->unk_1D8) {
        if ((params == ENGOROIWA_300_0) || (params == ENGOROIWA_300_1)) {
            self->unk_1D6 = 0;
            self->unk_1D8 = 1;
            self->unk_1DA = 1;
        } else if (params == ENGOROIWA_300_3) {
            self->unk_1D6 = self->unk_1D4;
            self->unk_1D8 = self->unk_1D4 - 1;
            self->unk_1DA = -1;
        }
    }
}

static void func_8093ED80(EnGoroiwa* self) {
    self->unk_1D6 = self->unk_1D8;
    self->unk_1D8 += self->unk_1DA;
    func_8093ECD4(self);
}

static void func_8093EE64(EnGoroiwa* self, s32 index) {
    Vec3s* point = &self->pathPoints[index];

    self->actor.world.pos.x = point->x;
    self->actor.world.pos.y = point->y;
    self->actor.world.pos.z = point->z;
}

void func_8093FC00(EnGoroiwa* self) {
    s32 params = ENGOROIWA_GET_300(&self->actor);

    func_8093ED80(self);
    if (((params == ENGOROIWA_300_0) || (params == ENGOROIWA_300_1)) &&
        ((self->unk_1D6 == 0) || (self->unk_1D6 == self->unk_1D4))) {
        func_8093EE64(self, self->unk_1D6);
    }
}
#endif
}
