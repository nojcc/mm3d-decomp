/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Um/z_obj_um.c.
 * func_80B781DC (FUN_00469694) is NON_MATCHING: see the comment on it. */
#include "game/actors/Obj_Um/z_obj_um.h"
#include "game/actors/En_Horse/z_en_horse.h"
#include "copy_vec3f.h"

extern "C" {

#ifdef NON_MATCHING
// Positions are copied through core registers.
// MM3D's table has bytes for its first three fields. About 34 words off: the game also keeps the 0 it returns on the
// stack (0x4696C8), and the registers of the loop differ (0x4696A0).
s32 FUN_00469694(ObjUm* self, EnHorse* bandit1, EnHorse* bandit2, PlayState* play) {
    s32 phi_s3 = -1;
    s32 phi_s4 = 0;
    s32 phi_s2 = 0;
    f32 phi_f20 = 0.0f;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_0068CC64); i++) {
        if (bandit1->unk_550 == D_0068CC64[i].unk_00) {
            if (bandit2->unk_550 != D_0068CC64[i].unk_04) {
                if (D_0068CC64[i].unk_00 != 3) {
                    if ((D_0068CC64[i].unk_04 != 3) || (Player_GetMask(play) != PLAYER_MASK_CIRCUS_LEADER)) {
                        phi_s3 = D_0068CC64[i].unk_04;
                        phi_s4 = D_0068CC64[i].unk_08;
                        phi_f20 = D_0068CC64[i].unk_0C;
                        phi_s2 = D_0068CC64[i].unk_10;
                    }
                } else if (((bandit1->unk_54C != 5) || (D_0068CC64[i].unk_04 != 2)) &&
                           ((bandit1->unk_54C != 7) || (D_0068CC64[i].unk_04 != 4))) {
                    phi_s3 = D_0068CC64[i].unk_04;
                    phi_s4 = D_0068CC64[i].unk_08;
                    phi_f20 = D_0068CC64[i].unk_0C;
                    if ((2.0f * Rand_ZeroOne()) < 1.0f) {
                        phi_f20 *= -1.0f;
                    }
                    phi_s2 = D_0068CC64[i].unk_10;
                }
            }
        }
    }

    if (phi_s3 == -1) {
        return 0;
    }

    CopyVec3f(&bandit1->unk_540, &bandit1->actor.world.pos);
    bandit1->unk_54C = bandit1->unk_550;
    bandit1->unk_550 = phi_s3;
    bandit1->unk_55C = phi_s2;
    bandit1->unk_560 = phi_s2;
    bandit1->unk_564 = phi_s4;
    bandit1->unk_568 = phi_f20;

    if (phi_s3 == 3) {
        f32 rand = Rand_ZeroOne();

        bandit1->unk_558 = (s32)(rand * 3.0f);
    } else {
        bandit1->unk_558 = 0;
    }

    return 0;
}
#endif
}
