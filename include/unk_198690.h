// The object FUN_00160afc (0x160AFC) sets up and FUN_00183490 updates from two numbers and a weight, as far as the C
// reads it. The numbers count in 24s: their quarter within 24 goes to the halfwords at the start.
#ifndef MM3D_UNK_198690_H
#define MM3D_UNK_198690_H

#include "types.h"
#include "z3Dmath.h"
#include "unk_17f1f4.h"
#include "unk_5a1cf0.h"
#include "zar_info.h"

class Unk79CEC0;
struct Unk1F202C;
struct Unk63C030;

// What Unk169AEC's groups are made of: models, draw lists (Unk79CEC0), their texture samplers (Unk1F202C) and drawers
// (Unk63C030). FUN_0015a3f0 (Luminary.cpp) makes the glows and FUN_0017f85c frees everything.
struct Unk169AECGlow {
    /* 0x00 */ Unk79CEC0* lists[2];
    /* 0x08 */ Unk1F202C* samplers[2];
    /* 0x10 */ Unk63C030* unk_10; // FUN_001fd604's, of the first list
    /* 0x14 */ Unk63C030* unk_14; // FUN_00167120's, of the second
}; // size = 0x18

struct Unk169AECPart {
    /* 0x00 */ struct Unk1D7194* unk_00; // FUN_001d7400 is its destructor
    /* 0x04 */ void* cmb;
    /* 0x08 */ void* model; // FUN_001ee4b4 deletes it
    /* 0x0C */ Unk79CEC0* lists[3];
    /* 0x18 */ Unk63C030* unk_18[3]; // given back with FUN_001b6574
    /* 0x24 */ Unk1F202C* samplers[3];
}; // size = 0x30

struct Unk169AECGroup {
    /* 0x00 */ Unk169AECPart parts[3];
    /* 0x90 */ Unk169AECGlow glows[4];
}; // size = 0xF0

// The part its constructor (0x169AEC) clears.
struct Unk169AEC {
    Unk169AEC(); // 0x169AEC

    /* 0x000 */ s16 unk_000;
    /* 0x002 */ s16 unk_002;
    /* 0x004 */ f32 unk_004;
    /* 0x008 */ Unk169AECGroup groups[2];
    /* 0x1E8 */ f32 unk_1E8;
    /* 0x1EC */ s16 unk_1EC;
    /* 0x1EE */ u8 unk_1EE; // set once the glows are made; FUN_001b2cf8 tests it
}; // size = 0x1F0

// FUN_001971d8's part. It remembers its last weight at +0x4170 and its last two numbers at +0x4174 and +0x4176.
struct Unk1971D8 {
    Unk1971D8();  // 0x1698A0
    ~Unk1971D8(); // 0x16999C

    void FUN_0016979c(); // 0x16979C: frees its models and buffers

    /* 0x0000 */ Unk17F1F4 unk_0000[2];
    /* 0x4168 */ f32 unk_4168;
    /* 0x416C */ f32 unk_416C;
    /* 0x4170 */ f32 unk_4170;
    /* 0x4174 */ u16 unk_4174;
    /* 0x4176 */ u16 unk_4176;
    /* 0x4178 */ u8 unk_4178;
    /* 0x4179 */ u8 unk_4179; // FUN_0017ef04 stores the result of a comparison (0x17F1D8)
}; // size = 0x417C (at least)

typedef struct Unk198690 {
    /* 0x0000 */ Unk169AEC unk_0000;
    /* 0x01F0 */ void* unk_01F0;  // the sky's file, as FUN_00160afc is given it
    /* 0x01F4 */ ZARInfo zarInfo; // the archive in that file
    /* 0x0290 */ Unk1971D8 unk_0290;
    /* 0x440C */ u16 unk_440C;
    /* 0x440E */ bool unk_440E; // set once FUN_00160afc is done
    /* 0x440F */ s8 unk_440F;   // FUN_0014de64 stores whether the scene is upside down
} Unk198690;

#ifdef __cplusplus
extern "C" {
#endif

void FUN_001971d8(Unk1971D8* self, u32 arg1, u32 a, u32 b, f32 weight);                     // 0x1971D8
void FUN_00183490(Unk198690* self, u32 arg1, u32 a, u32 b, f32 weight);                     // 0x183490
void FUN_00198690(Unk198690* self, u16 a, u16 b, f32 value);                                // 0x198690
void FUN_001bb014(Unk198690* self, s32 arg1, Vec3f* arg2, Vec3f* arg3, f32 arg4, f32 arg5); // 0x1BB014
void FUN_001c5bc4(Unk198690* self, s32 arg1, Vec3f* arg2, Vec3f* arg3, f32 arg4, f32 arg5, s32 arg6,
                  s32 arg7);                                                                       // 0x1C5BC4
void FUN_001b2cf8(Unk198690* self, s32 arg1, Vec3f* arg2, s32 arg3, f32 arg4, f32 arg5, s32 arg6); // 0x1B2CF8
void FUN_001c5ba0(Unk198690* self, s32 arg1, Vec3f* arg2, s32 arg3, f32 arg4, f32 arg5);           // 0x1C5BA0
void FUN_001c5ae8(Unk198690* self, s32 arg1, Vec3f* arg2, s32 arg3, f32 arg4, f32 arg5);           // 0x1C5AE8
void FUN_001cd704(Unk198690* self, s32 arg1, Vec3f* arg2, s32 arg3, f32 arg4, f32 arg5, s32 arg6,
                  s32 arg7); // 0x1CD704: arg7 is compared with 12
void FUN_001cd3d4(Unk198690* self, s32 arg1, Vec3f* arg2, s32 arg3, f32 arg4, f32 arg5, s32 arg6,
                  s32 arg7);                                                       // 0x1CD3D4: arg7 is compared with 12
void FUN_00160afc(void* data, u32 size, void* arg);                                // 0x160AFC
void FUN_001d4614(ZARInfo* zarInfo, s32 objectId, void* data, u32 size, s32 arg4); // 0x1D4614
void FUN_00196c6c(Unk1971D8* self, s32 arg1, s32 upsideDown, f32 x, f32 y, f32 z); // 0x196C6C: draws it
void FUN_0017ef04(Unk1971D8* self, ZARInfo* zarInfo);                              // 0x17EF04
void FUN_001d7400(void* self);                        // 0x1D7400: the destructor of the class FUN_001d7194 constructs
void FUN_0017f804(Unk198690* self, ZARInfo* zarInfo); // 0x17F804

#ifdef __cplusplus
}
#endif

#endif
