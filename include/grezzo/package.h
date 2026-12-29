// The class whose vtable address point is 0x63AB4C, in Package.cpp (src/game/grezzo/package.cpp has the evidence for
// the file). Slot 2 passes its arguments on to FUN_005c5a30 with one of its two members at 0x1C and 0x30. Nothing names
// the class itself.
#ifndef MM3D_PACKAGE_H
#define MM3D_PACKAGE_H

#include "global.h"
#include "grezzo/class_0063aa3c.h"
#include "zar_info.h"

extern "C" int strcmp(const char* a, const char* b);

// The header of a package's archive.
struct Unk63AB4CArchiveHeader {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u16 typeCount;
};

// What the archive keeps for each of its files.
struct Unk63AB4CFileInfo {
    /* 0x00 */ u32 size;
    /* 0x04 */ char unk_04[0x8];
}; // size = 0xC

// An open archive, laid out as ZARInfo from its +0x4.
struct Unk63AB4CSub {
    // The index of the file type with this name, or -1.
    s32 FindType(const char* name) {
        s32 typeIndex = -1;

        for (u32 i = 0; i < header->typeCount; i++) {
            if (strcmp(name, (const char*)buf + fileTypes[i].typeNameOffset) == 0) {
                typeIndex = i;
                break;
            }
        }
        return typeIndex;
    }

    /* 0x00 */ u8* buf; // the archive; the offsets count from here
    /* 0x04 */ Unk63AB4CArchiveHeader* header;
    /* 0x08 */ ZARFileTypeEntry* fileTypes;
    /* 0x0C */ Unk63AB4CFileInfo* fileInfos;
    /* 0x10 */ u32* fileOffsets;
}; // size = 0x14

// What an entry is: made for a type, then handed the file.
struct Unk63AB4CResource {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(const void* data, u32 size);

    /* 0x4 */ u16 type;
    /* 0x6 */ u16 id;
    /* 0x8 */ s32 unk_08; // FUN_005c5a30's last argument, which it moves through a float register (0x5C5A54, 0x5C5B4C)
};

// Gives an entry's size for a type and makes one.
struct Unk63AB4CFactory {
    virtual u32 vfunc_00(s32 type);
    virtual Unk63AB4CResource* vfunc_04(void* mem, u32 size, s32 type, s32 arg);
};

// Gives the archive's name for a type.
struct Unk63AB4CTypeNames {
    virtual const char* vfunc_00(s32 type);
};

struct Unk63AB4CHeader {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u16 count;
};

// "mfl", in the literal pool of 0x13BEC4, which 0x12CB44 loads the address of.
extern "C" const char D_0013bfcc[];

struct Unk63AB4C {
    void FUN_005c5bcc(s32 a1, Unk63AB4CHeader* header, u16 id); // [0] 0x5C5BCC: allocates count entries, cleared
    // 0x5C5A30: the entry id, made from file index of a type
    void FUN_005c5a30(Unk63AB4CSub* sub, s32 id, s32 type, s32 index, s32 arg5);
    void FUN_005c5b88(s32 id, s32 type, s32 index, s32 alt, s32 arg5); // [2] 0x5C5B88
    void FUN_0012cb44();                                               // 0x12CB44: makes unk_54 from the "mfl" files

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x6]; // the loader's listener starts here
    /* 0x0A */ u16 id;
    /* 0x0C */ char unk_0C[0x10];
    /* 0x1C */ Unk63AB4CSub unk_1C;
    /* 0x30 */ Unk63AB4CSub unk_30;
    /* 0x44 */ char unk_44[0xC];
    /* 0x50 */ s32 unk_50; // how many of unk_54
    /* 0x54 */ Unk63AA3C* unk_54;
    /* 0x58 */ s32 count;
    /* 0x5C */ Unk63AB4CResource** entries; // slot 0 allocates count of them from heap, recording Package.cpp:558
    /* 0x60 */ void* heap;
    /* 0x64 */ char unk_64[0x8];
    /* 0x6C */ Unk63AB4CFactory* factory;
    /* 0x70 */ Unk63AB4CTypeNames* typeNames;
    /* 0x74 */ char unk_74[0x4];
    /* 0x78 */ s32 unk_78; // the unk_54 being read
};

#endif
