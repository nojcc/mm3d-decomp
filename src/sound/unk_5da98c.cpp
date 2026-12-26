/* RVCT 4.1 b1049 matched TU. */
/* Unk63B520Node's FUN_005da98c (0x5DA98C): starts a channel, its modulations, its envelope and its output. Written from
 * the game's code. */
#include "global.h"
#include "sound/track.h"

extern const f32 D_006394D8;

void Unk63B520Node::FUN_005da98c(const Unk5D60F8Info* info, s32 delay, s32 arg2) {
    this->delay = delay;
    for (s32 i = 0; i < 4; i++) {
        FUN_005dadfc(&unk_0B0[i]);
    }
    FUN_005d442c(&unk_094, D_006394D8);
    unk_168 = 0;
    FUN_005d60f8(unk_1A8, info, arg2);
    FUN_005da6c0(info, arg2);
    FUN_005d61cc(unk_1A8, unk_190);
    FUN_005d61ec(unk_1A8, unk_191);
    FUN_005d6260(unk_1A8, unk_195);
    FUN_005d62e4(unk_1A8);
    unk_135 = 1;
}
