// The sound library's archive (docs/sdk.md): the typed tables its blocks hold, the entries two of its lookups return,
// and the records those lead to. Nothing names the types, so the names are placeholders. Written from the game's code.
#ifndef MM3D_SDK_SOUND_ARCHIVE_H
#define MM3D_SDK_SOUND_ARCHIVE_H

#include "global.h"

// What is at an offset from the start of the block that holds this, and its type.
struct Unk1D1E18Entry {
    /* 0x0 */ u16 type;
    /* 0x2 */ u16 unk_2;
    /* 0x4 */ u32 offset;
};

struct Unk1D1E18 {
    // The data of entry index when it is in range and of the type, else NULL.
    void* GetEntry(u32 index, u16 type) {
        if (index < count && entries[index].type == type) {
            return (u8*)this + entries[index].offset;
        }
        return NULL;
    }

    /* 0x0 */ u32 count;
    /* 0x4 */ Unk1D1E18Entry entries[1];
};

// The header of a sound group's block: where its two tables are.
struct Unk198BE8 {
    Unk1D1E18* GetTable0C() {
        return (Unk1D1E18*)((u8*)this + table0COffset);
    }
    Unk1D1E18* GetTable14() {
        return (Unk1D1E18*)((u8*)this + table14Offset);
    }

    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u32 table04Offset; // FUN_00198bdc's
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ u32 table0COffset;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ u32 table14Offset;
};

// The block of information: tables of entries that are found by an id, a kind in the top byte and an index below.
struct Unk1BD4CCEntry {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 offset; // from the table's start
};

struct Unk1BD4CCTable {
    const void* Get(u32 index) const {
        if (index >= count) {
            return NULL;
        }
        return (const u8*)this + entries[index].offset;
    }

    /* 0x0 */ u32 count;
    /* 0x4 */ Unk1BD4CCEntry entries[1];
};

struct Unk1BD4CC {
    // The entry of an id, or NULL for one of another kind.
    const void* GetEntry1(u32 id) const {
        if (id >> 24 != 1) {
            return NULL;
        }
        return ((const Unk1BD4CCTable*)((const u8*)this + table1Offset))->Get(id & 0xFFFFFF);
    }
    const void* GetEntry2(u32 id) const {
        if (id >> 24 != 2) {
            return NULL;
        }
        return ((const Unk1BD4CCTable*)((const u8*)this + table0Offset))->Get(id & 0xFFFFFF);
    }
    const void* GetEntry3(u32 id) const {
        if (id >> 24 != 3) {
            return NULL;
        }
        return ((const Unk1BD4CCTable*)((const u8*)this + tableOffset))->Get(id & 0xFFFFFF);
    }
    const void* GetEntry4(u32 id) const {
        if (id >> 24 != 4) {
            return NULL;
        }
        return ((const Unk1BD4CCTable*)((const u8*)this + table4Offset))->Get(id & 0xFFFFFF);
    }
    const void* GetEntry5(u32 id) const {
        if (id >> 24 != 5) {
            return NULL;
        }
        return ((const Unk1BD4CCTable*)((const u8*)this + table5Offset))->Get(id & 0xFFFFFF);
    }
    const void* GetEntry6(u32 id) const {
        if (id >> 24 != 6) {
            return NULL;
        }
        return ((const Unk1BD4CCTable*)((const u8*)this + table6Offset))->Get(id & 0xFFFFFF);
    }

    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u32 table1Offset;
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ u32 table0Offset;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ u32 tableOffset;
    /* 0x18 */ char unk_18[0x4];
    /* 0x1C */ u32 table5Offset;
    /* 0x20 */ char unk_20[0x4];
    /* 0x24 */ u32 table6Offset;
    /* 0x28 */ char unk_28[0x4];
    /* 0x2C */ u32 table4Offset;
    /* 0x30 */ char unk_30[0x4];
    /* 0x34 */ u32 table2Offset;
    /* 0x38 */ char unk_38[0x4];
    /* 0x3C */ u32 table3COffset; // FUN_00199018's
};

// The archive's reader.
struct Unk1BD798 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u32 version; // FUN_0060d1e8 compares it with 0x2030100
    /* 0x0C */ char unk_0C[0x2C];
    /* 0x38 */ struct Unk60C60C* names;
    /* 0x3C */ Unk1BD4CC* info;
};

// The entry FUN_00198de0 finds for an id of kind 1. Its own kind says what is at the offset, from its start.
struct Unk198DE0 {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ char unk_09[0x3];
    /* 0x0C */ u16 kind;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ u32 offset;
    /* 0x14 */ u32 unk_14; // values FUN_0016a3f8 and others look up by a key
};

// The lookups return the entry in a struct of its own. Their callers test the pointer and leave through one exit, which
// armcc does for a struct and not for a pointer.
struct Unk198DE0Ref {
    /* 0x0 */ Unk198DE0* entry;
};

// What entry 8 of its values points at.
struct Unk60C6F0 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ u8 unk_9;
};

// What the entry leads to, for its three kinds. The last word of each is the start of its values.
struct Unk1BD780 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
};

struct Unk1BD62CTable {
    /* 0x0 */ u32 count;
    /* 0x4 */ s32 values[4];
};

struct Unk1BD78C {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 tableOffset; // of up to four values
    /* 0x8 */ u32 unk_8;
    /* 0xC */ u32 unk_C;
};

struct Unk60C724 {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ u32 unk_18;
};

// The entry FUN_001bd508 finds, and what it leads to.
struct Unk1BD508 {
    /* 0x0 */ u16 kind;
    /* 0x2 */ u16 unk_2;
    /* 0x4 */ s32 offset;
};

struct Unk1BD508Ref {
    /* 0x0 */ Unk1BD508* entry;
};

struct Unk1BD758 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ s32 offset; // -1 for none
    /* 0x8 */ u32 unk_8;
};

// A block whose data is at the offset, when it is of the type asked for.
struct Unk1D1DCC {
    /* 0x0 */ u16 type;
    /* 0x2 */ u16 unk_2;
    /* 0x4 */ u32 offset;
};

// The data of type 0x300: a channel's information, two records one after the other.
struct Unk1CDC1CInfo {
    /* 0x00 */ u16 unk_00[16];
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ u16 unk_24;
}; // size = 0x26

struct Unk1CDC1CLoop {
    /* 0x0 */ u16 unk_0;
    /* 0x2 */ u16 unk_2;
    /* 0x4 */ u16 unk_4;
};

struct Unk1D1DCCData {
    /* 0x00 */ Unk1CDC1CInfo info;
    /* 0x26 */ Unk1CDC1CLoop loop;
};

struct Unk1D1DCCRef {
    /* 0x0 */ Unk1D1DCCData* data;
};

// The data of type 0x4100: a wave's information.
struct Unk1D1DE4Data {
    /* 0x00 */ u8 encoding; // FUN_001cbff8 turns it into 1 to 3
    /* 0x01 */ u8 unk_01[0x3];
    /* 0x04 */ u32 unk_04[13]; // [0] its rate, [1] and [2] where it loops from and ends
}; // size = 0x38

struct Unk1D1DE4Ref {
    /* 0x0 */ Unk1D1DE4Data* data;
};

// A sound's wave: whether it loops back, and two values. What entry FUN_0060c724 or FUN_0060c718 leads to gives them.
struct Unk60D1E8Out {
    /* 0x0 */ bool unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
};

// What FUN_0060ccf8 gives for one of a wave information's channels.
struct Unk60CCF8Out {
    Unk60CCF8Out() : unk_0(0), unk_1(0), unk_2(0), unk_3(0), count(0) {
        memset(channels, 0, sizeof(channels));
    }

    /* 0x0 */ u8 unk_0;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ u8 unk_2;
    /* 0x3 */ u8 unk_3;
    /* 0x4 */ u8 count;
    /* 0x5 */ u8 channels[2];
};

// A wave's reader: its two blocks.
struct Unk1CDC1C {
    /* 0x0 */ void* unk_0;
    /* 0x4 */ void* unk_4;
};

// What FUN_0016aaf0 gives for a sound.
struct Unk180248Out {
    /* 0x00 */ u32 fileId;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x18 */ char unk_18[0x4];
}; // size = 0x1C

// What FUN_0019944c gives for a sound of kind 1: up to four ids among its values.
struct Unk19944COut {
    Unk19944COut() : unk_00(0), unk_14(0), unk_18(0), unk_19(false) {
        for (s32 i = 0; i < 4; i++) {
            unk_04[i] = -1;
        }
    }

    /* 0x00 */ u32 unk_00;
    /* 0x04 */ s32 unk_04[4]; // -1 for none
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ bool unk_19;
};

// Where a file is: in the archive, or outside it with a path.
struct Unk1802A0Out {
    Unk1802A0Out() : size(0xFFFFFFFF), offset(0xFFFFFFFF), path(NULL) {
    }

    /* 0x0 */ u32 size;
    /* 0x4 */ s32 offset; // from the archive's block of files, -1 for none
    /* 0x8 */ const void* path;
};

extern "C" {
bool FUN_0019944c(Unk1BD798* self, u32 id, Unk19944COut* out);           // 0x19944C: an entry of kind 1's ids
s32 FUN_001bd83c(u32* p, u32* out, s32 key);                             // 0x1BD83C: a key's value in a list of them
bool FUN_0016aaf0(Unk1BD798* self, u32 id, Unk180248Out* out);           // 0x16AAF0: an entry of kind 1
s32 FUN_00199244(Unk1BD798* self, u32 id, u32* fileId);                  // 0x199244: one of kind 3
bool FUN_00199314(Unk1BD798* self, u32 id, struct Unk198B04Out* out);    // 0x199314: one of kind 5
bool FUN_001bd798(Unk1BD798* self, u32 id, Unk1802A0Out* out, s32 arg3); // 0x1BD798: where a file is
void* FUN_001bd4cc(Unk1BD4CC* self, u32 id);                             // 0x1BD4CC: the entry of an id of kind 3
void* FUN_001bd534(Unk1BD4CC* self, u32 id);                             // 0x1BD534: the entry of an id of kind 2
Unk1BD508Ref FUN_001bd508(Unk1BD4CC* self, u32 id);          // 0x1BD508: the entry of an id, whatever its kind
s32 FUN_001bd734(Unk1BD508Ref ref);                          // 0x1BD734: 0 or 1 for the entry's kind, else 2
void* FUN_001bd708(Unk1BD508Ref ref);                        // 0x1BD708: the data of kind 1
Unk1BD758* FUN_001bd758(Unk1BD508Ref ref);                   // 0x1BD758: the data of kind 0
s32 FUN_00199118(Unk198DE0Ref ref);                          // 0x199118: 1 to 3 for the entry's kind, else 0
Unk60C6F0* FUN_0060c6f0(Unk198DE0* self);                    // 0x60C6F0
Unk1BD78C* FUN_001bd78c(Unk198DE0Ref ref);                   // 0x1BD78C: the data of kind 1
Unk60C724* FUN_0060c724(Unk198DE0Ref ref);                   // 0x60C724: the data of kind 2, up to version 0x2030100
void* FUN_0060c718(Unk198DE0Ref ref);                        // 0x60C718: the data of kind 2, from then on
Unk1BD780* FUN_001bd780(Unk198DE0Ref ref);                   // 0x1BD780: the data of kind 3
u8 FUN_001bd5b8(Unk1BD780* self);                            // 0x1BD5B8
u8 FUN_001bd5e0(Unk1BD780* self);                            // 0x1BD5E0
void FUN_001bd62c(Unk1BD78C* self, s32* out);                // 0x1BD62C: the four values, -1 for the missing ones
u32 FUN_001bd68c(Unk1BD78C* self);                           // 0x1BD68C
u8 FUN_001bd6ac(Unk1BD78C* self);                            // 0x1BD6AC
bool FUN_001bd6d4(Unk1BD78C* self);                          // 0x1BD6D4
u32 FUN_0060c638(Unk60C724* self);                           // 0x60C638
u32 FUN_0060c658(Unk60C724* self);                           // 0x60C658
bool FUN_0060c6bc(Unk60C724* self);                          // 0x60C6BC
struct Unk60C5E4* FUN_0060c5e4(void* p);                     // 0x60C5E4
void* FUN_00198be8(Unk198BE8* self, u32 index);              // 0x198BE8: the entry of type 0x4900
void* FUN_00198c1c(Unk198BE8* self, u32 index);              // 0x198C1C: the entry of type 0x4902
void* FUN_0060c298(Unk1D1E18* table, u32 index);             // 0x60C298: the entry of type 0x4101
Unk1D1DCC* FUN_001d1e18(Unk1D1E18* table, u32 index);        // 0x1D1E18: the entry of type 0x4102
Unk1D1DCCRef FUN_001d1dcc(Unk1D1DCC* self);                  // 0x1D1DCC: the data of type 0x300
Unk1D1DE4Ref FUN_001d1de4(Unk1D1DCC* self);                  // 0x1D1DE4: the data of type 0x4100
Unk1D1E18* FUN_001d1dfc(void* p);                            // 0x1D1DFC: the table of type 0x101 that p's +0x10 gives
Unk1D1E18* FUN_0060c27c(void* p);                            // 0x60C27C: the same at +0x8
s32 FUN_0060ccc8(Unk1CDC1C* self, Unk1D1DE4Data* out);       // 0x60CCC8: copies the data of type 0x4100
Unk1BD4CCTable* FUN_0060c5a4(Unk1BD4CC* self);               // 0x60C5A4: the table of kind 6 of the information
Unk1BD4CCTable* FUN_0060c5b0(Unk1BD4CC* self);               // 0x60C5B0: the table of kind 5
const void* FUN_0060c328(const Unk1BD4CC* self, u32 id);     // 0x60C328: the entry of an id of kind 6
s32 FUN_0060c364(Unk1BD4CC* self, u32 id);                   // 0x60C364: the index of an id's name, -1 for none
const char* FUN_0060c60c(struct Unk60C60C* self, s32 index); // 0x60C60C: the name of an index
const char* FUN_0060ce0c(Unk1BD798* self, u32 id);           // 0x60CE0C: the name of an id, or NULL
u32 FUN_0060ce50(Unk1BD798* self);                           // 0x60CE50: how many entries of kind 6 there are
u32 FUN_0060cf44(Unk1BD798* self);                           // 0x60CF44: how many of kind 5
bool FUN_0060ce64(Unk1BD798* self, u32 id, struct Unk60B6D8Out* out); // 0x60CE64: an entry of kind 6
bool FUN_0060cef0(Unk1BD798* self, u32 id, Unk60C6F0* out);           // 0x60CEF0: a sound's 3D part
bool FUN_0060cf58(Unk1BD798* self, u32 id, void* out);                // 0x60CF58
bool FUN_0060d1e8(Unk1BD798* self, u32 id, Unk60D1E8Out* out);        // 0x60D1E8: a sound that is a wave
bool FUN_0060ccf8(Unk1CDC1C* self, Unk60CCF8Out* out, s32 index);     // 0x60CCF8: one of a wave information's channels
bool FUN_0060cdbc(Unk1CDC1C* self, Unk1CDC1CInfo* info, Unk1CDC1CLoop* loop, u32 index); // 0x60CDBC
s32 FUN_001cbff8(s32 encoding);     // 0x1CBFF8: 0 and 1 as they are, 3 for any other
bool FUN_0060cd9c(Unk1CDC1C* self); // 0x60CD9C: whether the file's version is at most 2.1.0.0
u32 FUN_0060c1c4(void* self);       // 0x60C1C4: the offset of the file's block of type 0x4002
}

#endif
