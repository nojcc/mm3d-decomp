/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elf/z_en_elf.c.
 * func_8088C9CC (0x411328). `this` is `self`. MM3D's times are for 30 frames a second: the random ones are cut to 16
 * bits and scaled by 3 / 2 + 0.5 (0x4113BC to 0x4113D4, 0x411450 to 0x411468), and mm's 10 is 15 (0x411368).
 * FUN_00412090 (0x412090), FUN_003ed39c (0x3ED39C) and FUN_003337f8 (0x3337F8) are mm's func_8088C858, func_8088C920
 * and func_8088CC48, with func_8088C804, func_8088CBAC and EnElf_SetupAction inlined. MM3D's: func_8088CC48's disappear
 * timer is 360 (0x3338F0; mm: 240), FUN_002cea54 is set where mm sets func_8088DD34, and unk_224 is copied through a
 * core register (0x333850 to 0x333864), which CopyVec3f gives. FUN_00412090 and FUN_003337f8 are NON_MATCHING: see
 * the comments on them. */
#include "game/actors/En_Elf/z_en_elf.h"
#include "copy_vec3f.h"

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

static s32 func_8088C804(Vec3f* arg0, Vec3f* arg1, f32 arg2) {
    return SQ(arg2) < SQ(arg1->x - arg0->x) + SQ(arg1->z - arg0->z);
}

#ifdef NON_MATCHING
// 3 words off: the game keeps the two x of func_8088C804 in each other's registers (0x4120B4, 0x4120C0, 0x4120CC).
void FUN_00412090(EnElf* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (!func_8088C804(&self->actor.world.pos, &player->actor.world.pos, 30.0f)) {
        self->unk_254 = 0.5f;
    } else {
        self->unk_254 = 2.0f;
    }
    if (self->unk_25C > 0) {
        self->unk_25C--;
    } else {
        self->unk_244 = 1;
        self->unk_248 = 128;
        self->unk_254 = Rand_ZeroFloat(1.0f) + 0.5f;
        self->unk_24C = Rand_CenteredFloat(0x7FFF);
        self->unk_26C = func_8088C9CC;
    }
}
#endif

void FUN_003ed39c(EnElf* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (func_8088C804(&self->actor.world.pos, &player->actor.world.pos, 50.0f)) {
        if (self->unk_25C > 0) {
            self->unk_25C--;
        } else {
            self->unk_244 = 1;
            self->unk_248 = 128;
            self->unk_254 = Rand_ZeroFloat(1.0f) + 0.5f;
            self->unk_24C = Rand_CenteredFloat(0x7FFF);
            self->unk_26C = func_8088C9CC;
        }
    }
}

#ifdef NON_MATCHING
// 7 words off: the values of func_8088C804 are in other registers of s1 to s3 (0x333894 to 0x3338C0).
static void func_8088CBAC(EnElf* self, PlayState* play) {
    f32 phi_f0;

    if (self->fairyFlags & 0x4000) {
        phi_f0 = 0.0f;
    } else {
        phi_f0 = 100.0f;
    }

    if (func_8088C804(&self->unk_224, &self->actor.world.pos, phi_f0)) {
        self->unk_244 = 0;
        self->unk_248 = 0x200;
        self->unk_254 = 1.5f;
        self->unk_26C = func_8088C9CC;
    } else {
        self->unk_26C(self, play);
    }
}

void FUN_003337f8(EnElf* self, PlayState* play) {
    EnElf_SetupAction(self, FUN_002cea54);
    self->unk_250 = Rand_ZeroFloat(10.0f) + 10.0f;
    self->unk_246 = 0;
    self->unk_24A = (s32)Rand_ZeroFloat(1048.0f) + 0x200;
    CopyVec3f(&self->unk_224, &self->actor.world.pos);
    self->unk_258 = Rand_CenteredFloat(0x7FFF);
    self->unk_26C = func_8088C9CC;
    func_8088CBAC(self, play);
    self->unk_25C = 0;
    self->disappearTimer = 360;
    if ((self->fairyFlags & 0x400) && Flags_GetCollectible(play, self->collectibleFlag)) {
        Actor_Kill(&self->actor);
    }
}
#endif
}
