/* armcc 5.04 b82 matched TU. */
/* FUN_005d7b44 (0x5D7B44): counts every voice's delay down, and starts the ones that are due. Written from the
 * game's code. */
#include "global.h"

struct Unk5D7B44N {
    char x[0x94];
    u8 state;
    char y[0xA2];
    u8 unk_137;
    char z[0x54];
    s32 delay;
    char w[0x1C];
    Unk5D7B44N* next;
};
typedef struct Unk5D7B44 {
    /* 0x000 */ char unk_000[0x5];
    /* 0x005 */ u8 on;
    /* 0x006 */ char unk_006[0x7C];
    /* 0x082 */ u8 paused;
    /* 0x083 */ char unk_083[0xAD];
    /* 0x130 */ Unk5D7B44N* nodes;
} Unk5D7B44;

extern "C" {

static inline void Start(Unk5D7B44N* n, Unk5D7B44* self) {
    if (n->delay == 0 && n->state != 4 && self->paused == 0) {
        FUN_005daa34((struct Unk5DAA34*)n);
    }
}
void FUN_005d7b44(Unk5D7B44* self) {
    if (self->on != 0) {
        for (Unk5D7B44N* node = self->nodes; node != NULL; node = node->next) {
            if (node->delay > 0) {
                node->delay--;
            }
            Start(node, self);
            if (node->unk_137 == 0) {
                FUN_005da600((struct Unk5DA600*)node, 1);
            }
        }
    }
}
}
