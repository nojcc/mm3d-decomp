/* armcc 5.04 b82 matched TU. */
/* FUN_0016a218 (0x16A218): copies an object's command words, two of the five blocks only when their flags are set, and
 * returns the end. Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "unk_16a218.h"

extern "C" {

u32* FUN_0016a218(const Unk16A218* self, u32* commands) {
    if (self->unk_0E) {
        memcpy(commands, self->unk_028, sizeof(self->unk_028));
        commands += ARRAY_COUNT(self->unk_028);
    }
    memcpy(commands, self->unk_238, sizeof(self->unk_238));
    commands += ARRAY_COUNT(self->unk_238);
    if (self->unk_02) {
        memcpy(commands, self->unk_448, sizeof(self->unk_448));
        commands += ARRAY_COUNT(self->unk_448);
    }
    memcpy(commands, self->unk_658, sizeof(self->unk_658));
    commands += ARRAY_COUNT(self->unk_658);
    memcpy(commands, self->unk_A70, sizeof(self->unk_A70));
    commands += ARRAY_COUNT(self->unk_A70);
    return commands;
}
}
