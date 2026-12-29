/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_004f9120 (0x4F9120): makes a trail's draw list, by its flags, its draw mode and whether it has a texture, and its
 * drawer (z_eff_blure.cpp(1119) to (1213)). Written from the game's code. */
#include "z3Deffect.h"
#include "global.h"
#include "grezzo/class_0063c030.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_79cec0.h"
#include <new>

extern "C" {

#ifdef NON_MATCHING
// About 33 words off.
void FUN_004f9120(EffectBlure* self, PlayState* play) {
    self->unk_270 = NULL;
    self->unk_26C = NULL;

    if (self->flags == 0) {
        if (self->unk_286 == 0) {
            self->unk_26C =
                new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_blure_cpp_1119)) Unk79CEC0(&D_0066B804);
            FUN_001f1a94(self->unk_26C);
        } else {
            if (self->unk_286 == 27) {
                self->unk_286 = 7;
            }
            self->unk_26C =
                new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_blure_cpp_1131)) Unk79CEC0(&D_0066B91C);
            FUN_001f1a94(self->unk_26C);
            FUN_0050d164(play, self->unk_286);
            FUN_001f1e90(self->unk_26C, 0, (u32)D_007987D8[self->unk_286 - 1]);
        }
    } else {
        switch (self->drawMode) {
            case 0:
                self->unk_26C =
                    new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_blure_cpp_1146)) Unk79CEC0(&D_0066B5D4);
                FUN_001f1a94(self->unk_26C);
                break;

            case 1:
                if (self->unk_286 == 27) {
                    self->unk_286 = 8;
                }
                self->unk_26C =
                    new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_blure_cpp_1158)) Unk79CEC0(&D_0066B6EC);
                FUN_001f1a94(self->unk_26C);
                FUN_0050d164(play, self->unk_286);
                FUN_001f1e90(self->unk_26C, 0, (u32)D_007987D8[self->unk_286 - 1]);
                break;

            case 2:
                if (self->unk_286 == 0) {
                    self->unk_26C = new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_blure_cpp_1171))
                        Unk79CEC0(&D_0066B3A4);
                    FUN_001f1a94(self->unk_26C);
                } else {
                    if (self->unk_286 == 27) {
                        self->unk_286 = 1;
                    }
                    self->unk_26C = new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_blure_cpp_1183))
                        Unk79CEC0(&D_0066B4BC);
                    FUN_001f1a94(self->unk_26C);
                    FUN_0050d164(play, self->unk_286);
                    FUN_001f1e90(self->unk_26C, 0, (u32)D_007987D8[self->unk_286 - 1]);
                }
                break;

            case 3:
                if (self->unk_286 == 27) {
                    self->unk_286 = 8;
                }
                self->unk_26C =
                    new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_blure_cpp_1201)) Unk79CEC0(&D_0066B6EC);
                FUN_001f1a94(self->unk_26C);
                FUN_0050d164(play, self->unk_286);
                FUN_001f1e90(self->unk_26C, 0, (u32)D_007987D8[self->unk_286 - 1]);
                break;

            case 4:
                self->unk_26C =
                    new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_blure_cpp_1213)) Unk79CEC0(&D_0066BA34);
                FUN_001f1a94(self->unk_26C);
                FUN_0050d164(play, self->unk_286);
                FUN_001f1e90(self->unk_26C, 0, (u32)D_007987D8[self->unk_286 - 1]);
                break;
        }
    }

    if (self->unk_26C != NULL) {
        self->unk_270 = FUN_00167120(FUN_001df8b8(), self->unk_26C, NULL, 1);
        self->unk_270->unk_240 = 0;
    }
}
#endif
}
