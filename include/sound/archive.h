// The sound archive as the players use it: the classes whose vtable address points are 0x63B0D4 and 0x63B204, what can
// stand in front of an archive's own lookups, and the memory stream that reads from an archive already in memory.
// Written from the game's code; no assert string names any of this, so the names are placeholders.
#ifndef MM3D_SOUND_ARCHIVE_H
#define MM3D_SOUND_ARCHIVE_H

#include "sdk/sound_archive.h"
#include "sdk/wave_archive.h"
#include "sound/archive_stream.h"

// Which file an item of the archive is in. An id is a kind in the top byte and an index below; what else a lookup gives
// depends on the kind. Unk180248Out (include/sdk/sound_archive.h) is the one for a sound.
struct Unk1801F0Out { // kind 3: a bank
    Unk1801F0Out() : fileId(0xFFFFFFFF) {
    }

    /* 0x0 */ u32 fileId;
};

struct Unk198B04Out { // kind 5: a wave archive
    Unk198B04Out() : fileId(0xFFFFFFFF), unk_8(0) {
    }

    /* 0x0 */ u32 fileId;
    /* 0x4 */ u32 waveCount;
    /* 0x8 */ s8 unk_8; // set: its waves are loaded one by one
};

struct Unk60B6D8Out { // kind 6: a group
    Unk60B6D8Out() : fileId(0xFFFFFFFF), unk_4(0) {
    }

    /* 0x0 */ u32 fileId;
    /* 0x4 */ u32 unk_4;
};

// What can be put in front of an archive. While it is on, each lookup asks it as well.
struct Unk60B6D8Override {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual s32 vfunc_18(u32 id, void* out);
    virtual s32 vfunc_1C(u32 id, void* out);
    virtual void vfunc_20();
    virtual void vfunc_24();
    virtual s32 vfunc_28(u32 id, void* out);
    virtual s32 vfunc_2C(u32 id, void* out);
    virtual s32 vfunc_30(u32 id, void* out, s32 arg3);
    virtual void vfunc_34();
    virtual s32 vfunc_38(u32 id, void* out);
    virtual void vfunc_3C();
    virtual s32 vfunc_40(u32 id, void* out);
    virtual s32 vfunc_44(u32 id, void* out);

    s32 Get18(u32 id, void* out) {
        return isOn ? vfunc_18(id, out) : 0;
    }
    s32 Get1C(u32 id, void* out) {
        return isOn ? vfunc_1C(id, out) : 0;
    }
    s32 Get28(u32 id, void* out) {
        return isOn ? vfunc_28(id, out) : 0;
    }
    s32 Get2C(u32 id, void* out) {
        return isOn ? vfunc_2C(id, out) : 0;
    }
    s32 Get30(u32 id, void* out, s32 arg3 = 0) {
        return isOn ? vfunc_30(id, out, arg3) : 0;
    }
    s32 Get38(u32 id, void* out) {
        return isOn ? vfunc_38(id, out) : 0;
    }
    s32 Get40(u32 id, void* out) {
        return isOn ? vfunc_40(id, out) : 0;
    }
    s32 Get44(u32 id, void* out) {
        return isOn ? vfunc_44(id, out) : 0;
    }

    /* 0x4 */ u8 isOn;
};

// Whether a file's path is under the archive's: a path, and a range that starts out empty.
struct Unk1551F4Range {
    Unk1551F4Range() : unk_0(0), first(0), last(-1) {
    }

    /* 0x0 */ u32 unk_0;
    /* 0x4 */ s32 first;
    /* 0x8 */ s32 last;
};

struct Unk63B0D4Reader {
    Unk63B0D4Reader() : reader(NULL), override(NULL) {
    }

    /* 0x0 */ Unk1BD798* reader;
    /* 0x4 */ Unk60B6D8Override* override;
};

// The archive. The class at 0x63B444 (include/z3Daudio.h) derives from it too.
struct Unk63B0D4 {
    Unk63B0D4();                                                             // 0x1551F4
    virtual ~Unk63B0D4();                                                    // [0] 0x140328, [1] 0
    virtual void* vfunc_08(u32 fileId) = 0;                                  // [2] the file, when it is in memory
    virtual void vfunc_0C() = 0;                                             // [3]
    virtual void* vfunc_10(void* mem, u32 size, u32 offset, u32 length) = 0; // [4] a stream of part of the archive
    virtual void* vfunc_14(void* mem, u32 size, const char* path, s32 arg3, s32 arg4, s32 kind) = 0; // [5]

    s32 FUN_00180248(u32 id, Unk180248Out* out);      // 0x180248: an item of kind 1
    s32 FUN_001801f0(u32 id, Unk1801F0Out* out);      // 0x1801F0: one of kind 3
    s32 FUN_00198b04(u32 id, Unk198B04Out* out);      // 0x198B04: one of kind 5
    s32 FUN_0060b6d8(u32 id, Unk60B6D8Out* out);      // 0x60B6D8: one of kind 6
    s32 FUN_0060b730(u32 id, Unk60C6F0* out);         // 0x60B730
    s32 FUN_0060b788(u32 id, void* out);              // 0x60B788
    s32 FUN_0060b7e0(u32 id, Unk60D1E8Out* out);      // 0x60B7E0
    bool FUN_001802a0(u32 fileId, Unk1802A0Out* out); // 0x1802A0: where a file is
    s32 FUN_001802fc(u32 id, Unk19944COut* out);      // 0x1802FC: the ids an item of kind 1 has
    u32 FUN_0060ce48();                               // 0x60CE48: how many items of kind 6
    u32 FUN_0060cf3c();                               // 0x60CF3C: how many of kind 5

    /* 0x004 */ Unk63B0D4Reader unk_004;
    /* 0x00C */ char path[0x104];
    /* 0x110 */ Unk1551F4Range unk_110;
}; // size = 0x11C

// The stream that reads from memory (vtable address point 0x63B1A4), and its bases.
struct Unk63B1A4Base {
    Unk63B1A4Base() : unk_4(0) {
    }
    virtual void vfunc_00();

    /* 0x4 */ u8 unk_4;
    /* 0x8 */ u32 unk_8;
};

struct Unk63B1A4Base2 : Unk63B1A4Base {
    Unk63B1A4Base2() : unk_0C(0), unk_10(0) {
    }
    virtual void vfunc_00();

    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
};

struct Unk63B1A4 : Unk63B1A4Base2 {
    Unk63B1A4(const u8* data, u32 size) : data(data), size(size), position(0) {
    }
    virtual void vfunc_00();

    /* 0x14 */ const u8* data;
    /* 0x18 */ u32 size;
    /* 0x1C */ u32 position;
}; // size = 0x20

// The archive that is in memory.
struct Unk63B204 : Unk63B0D4 {
    virtual ~Unk63B204();                                                                        // [0] 0x130D44, [1] 0
    virtual void* vfunc_08(u32 fileId);                                                          // [2] 0x60BA04
    virtual void vfunc_0C();                                                                     // [3] 0
    virtual void* vfunc_10(void* mem, u32 size, u32 offset, u32 length);                         // [4] 0x5D1D34
    virtual void* vfunc_14(void* mem, u32 size, const char* path, s32 arg3, s32 arg4, s32 kind); // [5] 0x60B8D4

    void* GetFile(const Unk1802A0Out& file) {
        u8* start = data;
        u32 offset = FUN_001804e0(unk_120) + file.offset;

        return start + offset;
    }

    /* 0x11C */ u8* data;
    /* 0x120 */ char unk_120[0x44];
    /* 0x164 */ void* unk_164;
    /* 0x168 */ OsCriticalSection cs;
    /* 0x174 */ s8 unk_174;
};

// What finds a file by its id, once it is in memory: the second base of the classes at 0x63B168 and 0x63B4A8. Its own
// vtable's address point is 0x63B464 (header at 0x63B45C), with one slot that is not 0. No assert string names it.
struct Unk63B168Lookup {
    Unk63B168Lookup();       // 0x140448
    virtual void vfunc_00(); // [0] 0x14046C
    virtual void Lookup_vfunc_04();
    virtual void* vfunc_0C(u32 fileId, void* file); // [2]: sets it, and gives the old one
    virtual void Lookup_vfunc_0C();
    virtual void* Lookup_vfunc_10(u32 fileId); // [4]: the file, or NULL

    void* Find(u32 index);      // 0x60CA2C: the archive's slot 2, or NULL without one
    void* FUN_0060c948(u32 id); // 0x60C948: the file that the item is in, or NULL

    /* 0x004 */ Unk63B0D4* source;
    /* 0x008 */ char unk_008[0x200];
    /* 0x208 */ u16 unk_208;
    /* 0x20A */ u8 unk_20A;
}; // size = 0x20C

// One of a bank's waves: which archive has it, and its number there.
struct Unk5D5F2CEntry {
    /* 0x0 */ u32 archiveId;
    /* 0x4 */ u32 waveIndex;
};

// The waves of a bank: a count, then that many.
struct Unk5D5F2CTable {
    const Unk5D5F2CEntry* Get(u32 index) const {
        if (index >= count) {
            return NULL;
        }
        return &entries[index];
    }

    /* 0x0 */ u32 count;
    /* 0x4 */ Unk5D5F2CEntry entries[1];
};

// Which file a wave is in, and where that is in memory.
struct Unk5D5F2C {
    Unk5D5F2C(); // 0x1B4F24
    void Set(u32 id, const void* file) {
        fileId = id;
        data = file;
    }
    // 0x5D5F2C: finds it for the first item of a bank's table: 0 when it is there and so is the wave, 1 for an empty
    // table, 2 without the wave, -1 without the file and -2 without a table.
    s32 FUN_005d5f2c(s8* on, const void* bank, Unk63B0D4* archive, Unk63B168Lookup* lookup);

    /* 0x0 */ u32 fileId;
    /* 0x4 */ const void* data;
}; // size = 0x8

// What a wave's voice is to load: a sound's file, and what it belongs to.
struct Unk1B5CD8Files {
    Unk1B5CD8Files() : archive(NULL), files(NULL), owner(NULL), unk_14(NULL) {
    }

    /* 0x00 */ Unk63B0D4* archive;
    /* 0x04 */ struct Unk63B168* files;
    /* 0x08 */ struct Unk5D1114* owner;
    /* 0x0C */ Unk5D5F2C item;
    /* 0x14 */ void* unk_14;
}; // size = 0x18

// The same for a sequence, with its banks.
struct Unk1B5E04Files {
    Unk1B5E04Files() : archive(NULL), files(NULL), owner(NULL) {
    }

    /* 0x00 */ Unk63B0D4* archive;
    /* 0x04 */ struct Unk63B168* files;
    /* 0x08 */ struct Unk5D1114* owner;
    /* 0x0C */ Unk5D5F2C sequence;
    /* 0x14 */ Unk5D5F2C banks[4];
}; // size = 0x34

// A reader of a wave sound file, "CWSD", and what it gives for one of the sounds.
struct Unk17CF94 {
    Unk17CF94(const void* file); // 0x17CF94

    /* 0x0 */ void* unk_0;
    /* 0x4 */ void* unk_4;
};

struct Unk1805E8Envelope {
    Unk1805E8Envelope(u8 a = 0, u8 b = 0, u8 c = 0, u8 d = 0, u8 e = 0)
        : unk_0(a), unk_1(b), unk_2(c), unk_3(d), unk_4(e) {
    }

    /* 0x0 */ u8 unk_0;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ u8 unk_2;
    /* 0x3 */ u8 unk_3;
    /* 0x4 */ u8 unk_4;
};

struct Unk1805E8Out {
    /* 0x00 */ u32 archiveId;
    /* 0x04 */ u32 waveIndex;
    /* 0x08 */ Unk1805E8Envelope envelope;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ f32 unk_14;
};

// A reader of a bank, "CBNK".
struct Unk180420 {
    Unk180420(const void* file); // 0x17C978

    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ struct Unk199584* file;
    /* 0x8 */ u8 isLoaded;
};

// A reader of a group, a file that holds others. The table: a count, then (offset, word) pairs; each offset leads from
// the table's start to an entry.
struct Unk18048CTable {
    /* 0x0 */ u32 count;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ struct {
        u32 offset;
        u32 unk_4;
    } entries[1];
};

struct Unk18048C {
    Unk18048C(const void* file); // 0x17C9DC

    /* 0x0 */ Unk18048CTable* table;
    /* 0x4 */ u8* data;
    /* 0x8 */ void* unk_8;
};

struct Unk18048CResult {
    /* 0x0 */ u32 id;
    /* 0x4 */ u8* data;
};

extern "C" {
char* FUN_00180420(Unk180420* self);                                    // 0x180420: what a bank plays, a Unk5D5F2CTable
bool FUN_0018048c(Unk18048C* self, Unk18048CResult* result, u32 index); // 0x18048C: a file of a group
u32 FUN_00180700(Unk63B0D4* archive, u32 id);                           // 0x180700: an item's file id
bool FUN_0016a880(Unk63B168Lookup* self, u32 archiveId, u32 waveIndex); // 0x16A880: loads a wave, or all with -1
s32 FUN_001805e8(Unk17CF94* self, Unk1805E8Out* out, s32 index, s32 arg3); // 0x1805E8
// 0x155954: loads the item and what it uses, up to kind, for the entry
bool FUN_00155954(Unk63B168Lookup* self, u32 id, struct Unk5D1114Entry* entry, s32 kind, s32 arg4);
// 0x17CDD8: loads a file for the entry, and gives it
void* FUN_0017cdd8(Unk63B168Lookup* self, u32 fileId, struct Unk5D1114Entry* entry, s32 arg3, s32 arg4);
bool FUN_0016639c(Unk63B168Lookup* self, u32 id, struct Unk5D1114Entry* entry, s32 kind, s32 arg4); // 0x16639C
bool FUN_005d580c(Unk63B168Lookup* self, const void* bank, struct Unk5D1114Entry* entry); // 0x5D580C: a bank's waves
bool FUN_005d592c(void* self, const void* file, s32 index, void* pool); // 0x5D592C: loads the wave of a wave sound
void* FUN_005d6054(const void* file, s32 index, Unk63B0D4* archive, Unk63B168Lookup* lookup); // 0x5D6054: that wave
s32 FUN_0017cbe0(void* self, u32 archiveId, u32 waveIndex, void* pool, s32 arg4, void* arg5); // 0x17CBE0: loads a wave
}

#endif
