/* armcc 5.04 b82 matched TU. */
/* FUN_003b8a18 (0x3B8A18): plays one of four sounds for how large it is. Written from the game's code. */
#include "global.h"

struct Unk3B8A18 { /* 0x000 */
    Actor actor;
    char unk_1F8[0x114];
    f32 unk_30C;
};

extern "C" {

void FUN_003b8a18(Unk3B8A18* self, s32 arg1) {
    u8 size = self->unk_30C * 2.0f;
    u32 sfxId;

    if (arg1 != 0) {
        if (size >= 50) {
            sfxId = 0x10002E0;
        } else {
            sfxId = 0x100025E;
        }
    } else {
        if (size >= 50) {
            sfxId = 0x10002DF;
        } else {
            sfxId = 0x100026D;
        }
    }
    Actor_PlaySfx(&self->actor, sfxId);
}
}
