/* armcc 5.04 b82 matched TU. */
/* FUN_0020ac94 (0x20AC94): sets the value of each of its entries of an id that is of kind 2, and says whether there was
 * any. Written from the game's code. */
#include "global.h"

struct Unk20AC94Entry {
    s32 unk_00;
    s32 id;
    char unk_08[0x10];
    f32 value;
    char unk_1C[4];
    u8 kind;
    char p[3];
};
struct Unk20AC94 {
    s32 unk_0;
    u32 count;
    Unk20AC94Entry entries[1];
};

extern "C" {

s32 FUN_0020ac94(Unk20AC94* self, s32 id, f32 value) {
    s32 found;
    u32 i;

    if (self->count == 0) {
        return false;
    }
    found = 0;
    for (i = 0; i < self->count; i++) {
        Unk20AC94Entry* entry = &self->entries[i];

        if (entry->id == id && entry->kind == 2) {
            entry->value = value;
            found++;
        }
    }
    if (found == 0) {
        return false;
    }
    return true;
}
}
