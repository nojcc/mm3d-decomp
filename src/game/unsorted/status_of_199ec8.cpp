/* armcc 5.04 b82 matched TU. */
/* FUN_00182288 (0x182288): returns 1 with no object, 14 when FUN_00199ec8 finds nothing for its word at +4 or the
 * result has nothing at +0x10, 20 when FUN_001976ac fails on that, else 0. Written from the game's code.
 * FUN_0018218c (0x18218C): what an entry says of itself, by its type; 1 with no object, 14 when there is no such
 * entry, 7 for a type it does not know. */
#include "global.h"

typedef struct Unk182288Entry {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u32 type;
    /* 0x08 */ char unk_08[0x8];
    /* 0x10 */ void* unk_10;
    /* 0x14 */ char unk_14[0x4];
} Unk182288Entry; // the fields past 0x18 depend on the type

struct Unk18218CType1 : Unk182288Entry { // types 1 and 3
    /* 0x18 */ u8 unk_18;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u8 unk_22;
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ u8 unk_24; // type 3 only
    /* 0x25 */ u8 unk_25; // type 3 only
};

struct Unk18218CType2 : Unk182288Entry {
    /* 0x18 */ u8 unk_18;
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ u32 unk_20;
};

struct Unk18218CType4 : Unk182288Entry {
    /* 0x18 */ u32 unk_18;
};

struct Unk18218COut {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ u32 unk_24;
}; // size = 0x28

typedef struct Unk182288 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ void* unk_4;
} Unk182288;

extern "C" {

s32 FUN_001976ac(void* p); // 0x1976AC

s32 FUN_00182288(Unk182288* self, u32 index) {
    Unk182288Entry* entry;

    if (self == NULL) {
        return 1;
    }
    entry = FUN_00199ec8(self->unk_4, index);
    if (entry == NULL || entry->unk_10 == NULL) {
        return 14;
    }
    if (FUN_001976ac(entry->unk_10) == 0) {
        return 20;
    }
    return 0;
}

s32 FUN_0018218c(Unk182288* self, u32 index, Unk18218COut* out) {
    Unk182288Entry* entry;

    if (self == NULL) {
        return 1;
    }
    entry = FUN_00199ec8(self->unk_4, index);
    if (entry == NULL) {
        return 14;
    }
    switch (entry->type) {
        case 1:
        case 3: {
            Unk18218CType1* info = static_cast<Unk18218CType1*>(entry);

            out->unk_00 = 0;
            out->unk_04 = info->unk_18;
            out->unk_0C = info->unk_1A;
            out->unk_10 = info->unk_1C;
            out->unk_14 = info->unk_1E;
            out->unk_18 = info->unk_20;
            out->unk_1C = info->unk_22;
            out->unk_20 = info->unk_23;
            if (info->type == 3) {
                out->unk_08 = info->unk_24;
                out->unk_24 = info->unk_25;
            } else {
                out->unk_08 = 6;
                out->unk_24 = 0;
            }
            break;
        }
        case 2: {
            Unk18218CType2* info = static_cast<Unk18218CType2*>(entry);

            out->unk_00 = 1;
            out->unk_04 = info->unk_18;
            out->unk_08 = info->unk_1C;
            out->unk_0C = info->unk_20;
            break;
        }
        case 4:
            out->unk_00 = 2;
            out->unk_04 = static_cast<Unk18218CType4*>(entry)->unk_18;
            break;
        default:
            return 7;
    }
    return 0;
}
}
