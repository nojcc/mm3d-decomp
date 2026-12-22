// The game's globals, as far as decompiled code refers to them. Addresses are in
// symbols/data.csv.
#ifndef MM3D_VARIABLES_H
#define MM3D_VARIABLES_H

#include "z3D.h"

#ifdef __cplusplus
extern "C" {
#endif

extern Color_RGBA8 gWhiteColor;
extern Vec3f gZeroVec3f; // 0x0076F51C
extern Vec3s gZeroVec3s; // 0x00656BA4
extern u16 sATan2Tbl[];  // sys_math_atan.c's arctangent table
// mm's sAnimationInfo of z_en_akindonuts.c; the Akindonuts, Sellnuts and Scopenuts code all read this one
// table.
extern AnimationInfoS sEnAkindonutsAnimationInfo[]; // 0x00682DB0
extern AnimationInfoS sEnTrtAnimationInfo[];        // 0x00686508, mm's sAnimationInfo of z_en_trt.c
extern s16 gDungeonBossWarpSceneId;                 // 0x006688AA, the boss room the player left by a blue warp

// A global object at 0x006A3A48 whose type is not known yet. The fields are the ones matched code reads or writes:
// FUN_001ccdb4 and FUN_00105e34 load and store the allocator at +0, and global_word_loads.cpp has a getter
// for each word after it. Its size is not known; the next symbol is at 0x006A3DD8.
typedef struct UnkData_006A3A48 {
    /* 0x00 */ struct Unk63BB04* unk_00; // the allocator
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ void* unk_14;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ struct Unk1097F4* unk_20; // what makes the models (FUN_001f19e8)
    /* 0x24 */ u32 unk_24;
} UnkData_006A3A48;
extern UnkData_006A3A48 D_006A3A48;

// An entry of D_006890F4's table, 0x728 bytes. FUN_00177940 tests bit 2 of its first byte.
typedef struct UnkData_006890F4Entry {
    /* 0x000 */ u8 flags;
    /* 0x001 */ char unk_001[0x727];
} UnkData_006890F4Entry;

// An entry of D_006890F4's rooms (+0x4), 0xC bytes.
typedef struct UnkData_006890F4Room {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ s16 unk_4;
    /* 0x6 */ char unk_6[0x6];
} UnkData_006890F4Room;

// What D_006890F4 points to at +0: the table of entries.
// Bytes of bits FUN_004f6c30, FUN_00507a54 and others set from week event flags.
typedef struct UnkData_006890F4Flags {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ char unk_02[0x1];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ char unk_0A[0x8];
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ char unk_13[0x5];
    /* 0x18 */ u8 unk_18;
} UnkData_006890F4Flags;
typedef struct UnkData_006890F4Table {
    /* 0x0 */ UnkData_006890F4Entry* entries;
} UnkData_006890F4Table;

// A global object at 0x006890F4 whose type is not known yet. The fields are the ones matched code reads or writes:
// FUN_00177940 indexes the table with index (+0x54), and global_byte_loads.cpp and global_signed_byte_loads.cpp have a
// getter or setter for each byte after it. Its size is not known.
typedef struct UnkData_006890F4 {
    /* 0x00 */ UnkData_006890F4Table* table;
    /* 0x04 */ struct UnkData_006890F4Room* rooms; // FUN_004e47dc stores a room's unk_4
    /* 0x08 */ u32 unk_08;                         // FUN_00486e2c sets it with unk_0E
    /* 0x0C */ u16 roomCount;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ u32 unk_10; // FUN_00464950 sets bits in it and FUN_004a79cc clears them
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ struct UnkData_006890F4Flags* flags; // bytes of bits the week event flags set (FUN_004f6c30)
    /* 0x1C */ char unk_1C[0x28];
    /* 0x44 */ f32 unk_44; // FUN_001e4388 sets it with unk_48 when asked
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ s16 unk_4C; // FUN_004cde68 sets it with unk_4E
    /* 0x4E */ s16 unk_4E;
    /* 0x50 */ char unk_50[0x4];
    /* 0x54 */ s8 index;
    /* 0x55 */ char unk_55[0x1];
    /* 0x56 */ s8 unk_56;
    /* 0x57 */ u8 unk_57; // FUN_001b2a54 clears it
    /* 0x58 */ s8 unk_58;
    /* 0x59 */ u8 unk_59;
    /* 0x5A */ s8 unk_5A;
    /* 0x5B */ char unk_5B[0x2];
    /* 0x5D */ u8 unk_5D;
    /* 0x5E */ u8 unk_5E;
} UnkData_006890F4;
extern UnkData_006890F4 D_006890F4;

#ifdef __cplusplus
}
#endif

#endif
