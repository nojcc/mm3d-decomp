// Four of the classes whose one object src/game/unsorted/singletons_656b44.cpp builds on first use. No assert string
// names them: two have the address of their vtable, two of their object.
#ifndef MM3D_UNK_SINGLETONS_656B44_H
#define MM3D_UNK_SINGLETONS_656B44_H

#include "grezzo/class_00639d78.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "types.h"
#include "z3Dmath.h"
#include "unk_17f1f4.h"
#include "unk_79cec0.h"

// The object at 0x7275A8.
struct Unk63A390 {
    struct Entry {
        /* 0x0 */ u32 unk_0; // 0 at first
        /* 0x4 */ u8 unk_4;  // 3 at first
        /* 0x5 */ char unk_5[0x3];
    }; // size = 0x8

    Unk63A390();  // 0x120780
    ~Unk63A390(); // 0x1207C8

    /* 0x00 */ void* vtable; // 0x63A390
    /* 0x04 */ Entry unk_04[22];
}; // size = 0xB4

// The object at 0x72765C.
struct Unk72765C {
    Unk72765C(); // 0x124CD8

    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ char unk_10[0x20];
}; // size = 0x30

// The object at 0x72768C.
struct Unk63A044 {
    Unk63A044();  // 0x11F798
    ~Unk63A044(); // 0x11F7E4

    /* 0x000 */ void* vtable;      // 0x63A044
    /* 0x004 */ Unk63A094 request; // the sign's file
    /* 0x0A0 */ void* unk_A0;      // given back with FUN_001b6574
    /* 0x0A4 */ Unk1F202C unk_A4;
    /* 0x0D0 */ Unk79CEC0 list;
    /* 0x2D4 */ Unk63BADC* texture;
    /* 0x2D8 */ char unk_2D8[0x8];
    /* 0x2E0 */ u8 unk_2E0;
    /* 0x2E1 */ char unk_2E1[0x1];
    /* 0x2E2 */ u8 unk_2E2; // FUN_00126dbc tests it
    /* 0x2E3 */ char unk_2E3[0x1];
}; // size = 0x2E4

// The object at 0x727970.
struct Unk727970 {
    Unk727970();  // 0x161040
    ~Unk727970(); // 0x161094

    /* 0x000 */ Unk639D78* request; // the texture's file while it loads
    /* 0x004 */ Unk63BADC texture;
    /* 0x05C */ Unk1F202C unk_05C;
    /* 0x088 */ Unk1D7194 unk_088;
    /* 0x624 */ Unk79CEC0 list;
    /* 0x828 */ void* unk_828; // given back with FUN_001b6574
    /* 0x82C */ f32 unk_82C;   // moves a fifth of the way to unk_830 each step, within 0 and 1
    /* 0x830 */ f32 unk_830;
    /* 0x834 */ u8 unk_834; // counts to 60
    /* 0x835 */ u8 unk_835; // rises and falls with unk_834, 1 to 30
    /* 0x836 */ u8 unk_836;
    /* 0x837 */ u8 unk_837; // the constructor sets it to 1
}; // size = 0x838

extern "C" {
bool FUN_00107654(Unk63A044* self, Unk6F8180* queue, bool async); // 0x107654: loads the sign's file
bool HomeSign_MakeQuad(Unk63A044* self);                          // 0x11F4E4
void FUN_001114e0(Unk727970* self);                               // 0x1114E0
void FUN_001115f8(Unk63A044* self);                               // 0x1115F8
void FUN_0012b4f0(Unk727970* self, bool async);                   // 0x12B4F0
void FUN_0012b5e8(Unk727970* self);                               // 0x12B5E8
// 0x59D144: a tile of the icon texture at (x, y), with the colour r, g, b, a
void FUN_0059d144(Unk727970* self, s32 x, s32 y, s32 width, s32 height, s32 texX, s32 texY, u32 z, f32 r, f32 g, f32 b,
                  f32 a);

// 0x59C844
void FUN_0059c844(Unk727970* self, const Vec2f* pos);

void FUN_0059cc8c(Unk727970* self, const Vec2f* pos); // 0x59CC8C
void FUN_0059cd1c(Unk727970* self, const Vec2f* pos); // 0x59CD1C
void FUN_0059cdb0(Unk727970* self, const Vec2f* pos); // 0x59CDB0
}

#endif
