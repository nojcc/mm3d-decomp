/* FUN_001bafe4 (0x1BAFE4) and FUN_001baffc (0x1BAFFC): store two floats in the first and third words of one of two
 * three-float members (+0x174 and +0x168) of PlayState's unk_0100 object, and the first in the second word too when
 * the second float is 1 or more (Cutscene_ProcessCommands and Scene_CommandSkyboxSettings call both). Written from
 * the game's code: no zeldaret counterpart. */
#include "global.h"

extern "C" void FUN_001bafe4(PlayUnk100* self, f32 a, f32 b) {
    self->unk_174.unk_8 = b;
    self->unk_174.unk_0 = a;
    if (b >= 1.0f) {
        self->unk_174.unk_4 = a;
    }
}

extern "C" void FUN_001baffc(PlayUnk100* self, f32 a, f32 b) {
    self->unk_168.unk_8 = b;
    self->unk_168.unk_0 = a;
    if (b >= 1.0f) {
        self->unk_168.unk_4 = a;
    }
}
