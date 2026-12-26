/* RVCT 4.1 b1049 matched TU. */
/* The parts of a sound archive's file that its reader (include/sdk/sound_archive.h) goes through:
 *   FUN_0060c328 (0x60C328)   the entry of an id of kind 6
 *   FUN_0060c364 (0x60C364)   the index of the name of an id's entry
 *   FUN_0060c5c8 (0x60C5C8)   the block of type 0x101 at an offset
 *   FUN_0060c5e4 (0x60C5E4)   the values of a sound that is a wave, when they are of type 0x2210
 *   FUN_0060c60c (0x60C60C)   the name of an index
 *   FUN_0060c6a0 (0x60C6A0)   the block of type 0x101 at an offset, for another caller
 *   FUN_0060c738 (0x60C738)   the id of a name
 *   FUN_0060ccf8 (0x60CCF8)   one of a wave information's channels
 *   FUN_0060ce50 (0x60CE50)   how many entries of kind 6 there are
 *   FUN_0060cf44 (0x60CF44)   how many of kind 5
 * No assert string names the file. Written from the game's code. */
#include "sdk/sound_archive.h"
#include "sdk/srv.h"

// An offset, from the block's start, and the type of what is there.
struct Unk60C5C8 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u16 type;
    /* 0x6 */ u16 unk_6;
    /* 0x8 */ u32 offset;
};

struct Unk60C5E4Entry {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ u16 type;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ s32 offset; // -1 for none
};

// The archive's block of names: where the table of them is.
struct Unk60C60CEntry {
    /* 0x0 */ u16 type;
    /* 0x2 */ u16 unk_2;
    /* 0x4 */ u32 offset;
    /* 0x8 */ u32 size;
};

struct Unk60C60CTable {
    /* 0x0 */ u32 count;
    /* 0x4 */ Unk60C60CEntry entries[1];
};

struct Unk60C60C {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 tableOffset;
};

struct Unk60C738Name {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 id;
    /* 0x8 */ u32 unk_8;
    /* 0xC */ char name[1];
};

struct Unk60C738Table {
    const Unk60C738Name* Get(u32 index) const {
        if (index >= count) {
            return NULL;
        }
        return (const Unk60C738Name*)((const u8*)this + entries[index].offset);
    }

    /* 0x0 */ s32 count;
    /* 0x4 */ struct {
        u32 unk_0;
        u32 offset;
    } entries[1];
};

// One of a wave information's channels: four bytes, then the offset, from its start, of which outputs it plays on.
struct Unk60CCF8Channels {
    /* 0x0 */ u32 count;
    /* 0x4 */ u8 channels[1];
};

struct Unk60CCF8Entry {
    const Unk60CCF8Channels* GetChannels() const {
        return (const Unk60CCF8Channels*)(offset + (u32)this);
    }

    /* 0x0 */ u8 unk_0;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ u8 unk_2;
    /* 0x3 */ u8 unk_3;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 offset;
};

// An entry of the information, whose values start at the offset. Key 0 is the index of its name.
template <int offset> struct Unk60C364Entry {
    s32 GetName() {
        u32 index;

        if (!FUN_001bd83c(&values, &index, 0)) {
            return -1;
        }
        return index;
    }

    char unk_0[offset];
    u32 values;
};

extern "C" {

const void* FUN_0060c328(const Unk1BD4CC* self, u32 id) {
    return self->GetEntry6(id);
}

s32 FUN_0060c364(Unk1BD4CC* self, u32 id) {
    s32 name = -1;

    switch (id >> 24) {
        case 1: {
            Unk60C364Entry<0x14>* entry = (Unk60C364Entry<0x14>*)self->GetEntry1(id);

            if (entry != NULL) {
                name = entry->GetName();
            }
            break;
        }
        case 3: {
            Unk60C364Entry<0xC>* entry = (Unk60C364Entry<0xC>*)self->GetEntry3(id);

            if (entry != NULL) {
                name = entry->GetName();
            }
            break;
        }
        case 5: {
            Unk60C364Entry<0x8>* entry = (Unk60C364Entry<0x8>*)self->GetEntry5(id);

            if (entry != NULL) {
                name = entry->GetName();
            }
            break;
        }
        case 2: {
            Unk60C364Entry<0x18>* entry = (Unk60C364Entry<0x18>*)self->GetEntry2(id);

            if (entry != NULL) {
                name = entry->GetName();
            }
            break;
        }
        case 6: {
            Unk60C364Entry<0x4>* entry = (Unk60C364Entry<0x4>*)self->GetEntry6(id);

            if (entry != NULL) {
                name = entry->GetName();
            }
            break;
        }
        case 4: {
            Unk60C364Entry<0x4>* entry = (Unk60C364Entry<0x4>*)self->GetEntry4(id);

            if (entry != NULL) {
                name = entry->GetName();
            }
            break;
        }
    }
    return name;
}

const void* FUN_0060c5c8(const Unk60C5C8* self) {
    if (self->type != 0x101) {
        return NULL;
    }
    return (const u8*)self + self->offset;
}

Unk60C5E4* FUN_0060c5e4(void* p) {
    Unk60C5E4Entry* self = (Unk60C5E4Entry*)p;

    if (self->offset == -1) {
        return NULL;
    }
    if (self->type != 0x2210) {
        return NULL;
    }
    return (Unk60C5E4*)((u8*)self + self->offset);
}

const char* FUN_0060c60c(Unk60C60C* self, s32 index) {
    if (index == -1) {
        return NULL;
    }

    Unk60C60CTable* table = (Unk60C60CTable*)((u8*)self + self->tableOffset);

    if (table == NULL) {
        return NULL;
    }
    return (const char*)table + table->entries[index].offset;
}

const void* FUN_0060c6a0(const Unk60C5C8* self) {
    if (self->type != 0x101) {
        return NULL;
    }
    return (const u8*)self + self->offset;
}

bool FUN_0060c738(const Unk60C738Table* self, const char* name, u32* id) {
    u32 length = strlen(name);

    for (s32 i = 0; i < self->count; i++) {
        const Unk60C738Name* entry = self->Get(i);

        if (strncmp(name, entry->name, length) == 0) {
            *id = entry->id;
            return true;
        }
    }
    return false;
}

bool FUN_0060ccf8(Unk1CDC1C* self, Unk60CCF8Out* out, s32 index) {
    s32* table = (s32*)FUN_0060c27c(self->unk_4);

    if (table == NULL) {
        return false;
    }
    if (index >= *table) {
        return false;
    }

    const Unk60CCF8Entry* entry = (const Unk60CCF8Entry*)FUN_0060c298((Unk1D1E18*)table, index);

    out->unk_0 = entry->unk_0;
    out->unk_1 = entry->unk_1;
    out->unk_2 = entry->unk_2;
    out->unk_3 = entry->unk_3;

    u8 count = entry->GetChannels()->count;

    out->count = count;

    u32 n = count > 2 ? 2 : count;

    for (u32 i = 0; i < n; i++) {
        const Unk60CCF8Channels* channels = entry->GetChannels();

        out->channels[i] = channels->channels[i];
    }
    return true;
}

u32 FUN_0060ce50(Unk1BD798* self) {
    return *(u32*)FUN_0060c5a4((char*)self->info);
}

u32 FUN_0060cf44(Unk1BD798* self) {
    return *(u32*)FUN_0060c5b0((char*)self->info);
}
}
