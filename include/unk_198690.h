// The object FUN_00160afc (0x160AFC) sets up and FUN_00183490 updates from two numbers and a weight, as far as the C
// reads it. The numbers count in 24s: their quarter within 24 goes to the halfwords at the start.
#ifndef MM3D_UNK_198690_H
#define MM3D_UNK_198690_H

#include "types.h"
#include "z3Dmath.h"
#include "zar_info.h"

// FUN_001971d8's part. It remembers its last weight at +0x4170 and its last two numbers at +0x4174 and +0x4176.
typedef struct Unk1971D8 {
    /* 0x0000 */ char unk_0000[0x4170];
    /* 0x4170 */ f32 unk_4170;
    /* 0x4174 */ u16 unk_4174;
    /* 0x4176 */ u16 unk_4176;
} Unk1971D8; // size = 0x4178 (at least)

typedef struct Unk198690 {
    /* 0x0000 */ s16 unk_0000;
    /* 0x0002 */ s16 unk_0002;
    /* 0x0004 */ f32 unk_0004;
    /* 0x0008 */ char unk_0008[0x1E6];
    /* 0x01EE */ u8 unk_01EE; // FUN_001b2cf8 tests it
    /* 0x01EF */ char unk_01EF[0x1];
    /* 0x01F0 */ void* unk_01F0;  // the sky's file, as FUN_00160afc is given it
    /* 0x01F4 */ ZARInfo zarInfo; // the archive in that file
    /* 0x0290 */ Unk1971D8 unk_0290;
    /* 0x4408 */ char unk_4408[0x4];
    /* 0x440C */ u16 unk_440C;
    /* 0x440E */ bool unk_440E; // set once FUN_00160afc is done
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
void FUN_00160afc(void* data, u32 size, Unk198690* self);                          // 0x160AFC
void FUN_001d4614(ZARInfo* zarInfo, s32 objectId, void* data, u32 size, s32 arg4); // 0x1D4614
void FUN_0017ef04(Unk1971D8* self, ZARInfo* zarInfo);                              // 0x17EF04
void FUN_0017f804(Unk198690* self, ZARInfo* zarInfo);                              // 0x17F804

#ifdef __cplusplus
}
#endif

#endif
