/* armcc 5.04 b82 matched TU. */
/* FUN_00129264 (0x129264): calls FUN_0011add0 with its second argument, then FUN_00129288 with the entry its signed
 * byte at +1 indexes. Written from the game's code. */
#include "global.h"

typedef struct Unk129264 {
    /* 0x0 */ char unk_0[0x1];
    /* 0x1 */ s8 index;
    /* 0x2 */ char unk_2[0x2];
    /* 0x4 */ void* entries[1];
} Unk129264;

extern "C" {

void FUN_0011add0(void* arg);   // 0x11ADD0
void FUN_00129288(void* entry); // 0x129288

void FUN_00129264(Unk129264* self, void* arg) {
    FUN_0011add0(arg);
    FUN_00129288(self->entries[self->index]);
}
}
