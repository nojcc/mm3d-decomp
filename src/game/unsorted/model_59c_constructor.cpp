/* armcc 5.04 b82 NON_MATCHING. */
/* Unk1D7194's constructor (0x1D7194): a model's material state at its defaults: white constant colours and two unit
 * matrices. Written from the game's code. */
#include "z3Dmath.h"
#include "global.h"
#include "unk_17f1f4.h"

#ifdef NON_MATCHING
// About 57 words off.
Unk1D7194::Unk1D7194()
    : unk_000(NULL), unk_004(0), unk_005(0), unk_006(0), unk_007(0), unk_068(0), unk_06C(0), unk_06D(0), unk_06E(0),
      unk_06F(0), unk_4E4(0), unk_4E8(1.0f), unk_4EC(10.0f), unk_4F0(0), unk_4F1(0), unk_4F2(1), unk_4F3(1), unk_4F4(0),
      unk_4F5(0), unk_4F6(1), unk_4F7(0), unk_4F9(0), unk_4FA(0), unk_4FC(2), unk_570(0) {
    s32 i;

    unk_4D0 = D_00627A2C;
    FUN_001331f8((u8*)&unk_4E0, (const f32*)&unk_4D0);
    for (i = 0; i < 6; i++) {
        unk_008[i].r = unk_008[i].g = unk_008[i].b = unk_008[i].a = 1.0f;
    }
    FUN_00137e98(&unk_500, &Mtx44::Identity());
    FUN_001fe8a0(&unk_540, &Mtx34::Identity());
    unk_4F8 = 0;
}
#endif
