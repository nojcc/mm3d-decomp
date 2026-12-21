/* armcc 5.04 b82 matched TU. */
/* FUN_00610908 (0x610908): the address of item [item] of group [group]: 0x180-byte groups at the pointer +0x4, each
 * with 0x10-byte items from +0x4 (callers 0x5E2E0C, 0x5E44BC, 0x5E63E0). How many items a group holds is not known;
 * 23 is what fits. Written from the game's code: no zeldaret counterpart. No assert string names the file, so the
 * name is a placeholder. */
#include "global.h"

typedef struct Unk610908Item {
    /* 0x0 */ char unk_0[0x10];
} Unk610908Item; // size = 0x10

typedef struct Unk610908Group {
    /* 0x000 */ char unk_000[0x4];
    /* 0x004 */ Unk610908Item items[23];
    /* 0x174 */ char unk_174[0xC];
} Unk610908Group; // size = 0x180

typedef struct Unk610908 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk610908Group* groups;
} Unk610908;

extern "C" Unk610908Item* FUN_00610908(Unk610908* self, s32 group, s32 item) {
    return &self->groups[group].items[item];
}
