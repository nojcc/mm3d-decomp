/* armcc 5.04 b82 matched TU. */
/* FUN_001c29b4 (0x1C29B4): keeps the two blocks, and passes the part at +0x50 to the object FUN_001b5c30 returns.
 * Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063b564.h"

typedef struct Unk1C29B4Info {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x08 */ u32 unk_08;
} Unk1C29B4Info;

struct Unk1C29B4Range {
    void Set(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1) {
        a.x = x0;
        a.y = y0;
        a.z = z0;
        b.x = x1;
        b.y = y1;
        b.z = z1;
    }
    Vec3f a;
    Vec3f b;
};
typedef struct Unk1C29B4 {
    /* 0x00 */ char unk_00[0x50];
    /* 0x50 */ char unk_50[4];
    /* 0x54 */ char unk_54[0x18];
    /* 0x6C */ Unk1C29B4Info info;
    /* 0x78 */ char unk_78[0x28];
    /* 0xA0 */ u8 unk_A0;
    /* 0xA1 */ char unk_A1[0x1];
    /* 0xA2 */ u8 unk_A2;
    /* 0xA3 */ char unk_A3[0x9];
    /* 0xAC */ Unk1C29B4Range range;
} Unk1C29B4;

extern "C" {

void FUN_001c29b4(Unk1C29B4* self, const Unk1C29B4Info* info, const Unk1C29B4Range* range) {
    self->info.unk_00 = info->unk_00;
    self->info.unk_04 = info->unk_04;
    self->info.unk_08 = info->unk_08;
    self->range.Set(range->a.x, range->a.y, range->a.z, range->b.x, range->b.y, range->b.z);
    self->unk_A0 = 1;
    FUN_001b4e08(FUN_001b5c30(), self->unk_50);
    self->unk_A2 = 1;
}
}
