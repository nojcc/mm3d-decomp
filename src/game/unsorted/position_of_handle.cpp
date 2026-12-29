/* armcc 5.04 b82 matched TU. */
/* FUN_001b38e8 (0x1B38E8): the position FUN_001c677c gives for one of the handles at +0x4CC, or 0. Written from
 * the game's code. */
#include "global.h"
#include "unk_1b38e8.h"

typedef struct Unk1B38E8 {
    /* 0x000 */ char unk_000[0x4CC];
    /* 0x4CC */ u32 handles[1];
} Unk1B38E8;

extern "C" {

s32 FUN_001b38e8(Unk1B38E8* self, s32 index) {
    Unk1B38E8Link link(&self->handles[index]);
    Unk1CDC6C info;

    if (link.GetInfo(&info)) {
        return info.unk_4;
    }
    return 0;
}
}
