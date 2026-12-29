/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elf/z_en_elf.c.
 * func_8088C9CC (0x411328). `this` is `self`. MM3D's times are for 30 frames a second: the random ones are cut to 16
 * bits and scaled by 3 / 2 + 0.5 (0x4113BC to 0x4113D4, 0x411450 to 0x411468), and mm's 10 is 15 (0x411368). */
#include "game/actors/En_Elf/z_en_elf.h"

extern "C" {

void func_8088C9CC(EnElf* self, PlayState* play) {
    f32 xzDistToPlayer;

    if (self->unk_25C > 0) {
        self->unk_25C--;
    } else {
        xzDistToPlayer = self->actor.xzDistToPlayer;

        if (xzDistToPlayer < 50.0f) {
            if (Rand_ZeroOne() < 0.2f) {
                self->unk_244 = 2;
                self->unk_248 = 0x400;
                self->unk_254 = 2.0f;
                self->actor.speed = 1.5f;
                self->unk_26C = FUN_003ed39c;
                self->unk_25C = (s16)((s32)Rand_ZeroFloat(8.0f) + 4) * 3.0f / 2.0f + 0.5f;
            } else {
                self->unk_25C = 15;
            }
        } else {
            if (xzDistToPlayer > 150.0f) {
                xzDistToPlayer = 150.0f;
            }

            xzDistToPlayer = ((xzDistToPlayer - 50.0f) * 0.95f) + 0.05f;

            if (Rand_ZeroOne() < xzDistToPlayer) {
                self->unk_244 = 3;
                self->unk_248 = 0x200;
                self->unk_254 = (2.0f * xzDistToPlayer) + 1.0f;
                self->unk_26C = FUN_00412090;
                self->unk_25C = (s16)((s32)Rand_ZeroFloat(16.0f) + 16) * 3.0f / 2.0f + 0.5f;
            } else {
                self->unk_25C = 15;
            }
        }
    }

    if (Rand_ZeroOne() < 0.1f) {
        self->unk_244 = 1;
        self->unk_248 = 128;
        self->unk_254 = Rand_ZeroFloat(0.5f) + 0.5f;
        self->unk_24C = Rand_CenteredFloat(0x7FFF);
    }
}
}
