/* armcc 5.04 b82 matched TU. */
/* FUN_001ae1c8: returns by value the 0x14-byte record at +0x24 of its argument (four floats, then two s16); called
 * from Camera_Update, 0x199F68, 0x3DE880 and 0x3E04D8, which all copy the record field by field as well. The game
 * copies it one field at a time through core registers, as a class with its own copy constructor is copied, so the
 * record is declared with one; that needs C++ linkage. Written from the game's code; no assert string names the file.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"

struct Unk1AE1C8Value {
    Unk1AE1C8Value(const Unk1AE1C8Value& other) {
        CopyF32(&unk_00, &other.unk_00);
        CopyF32(&unk_04, &other.unk_04);
        CopyF32(&unk_08, &other.unk_08);
        CopyF32(&unk_0C, &other.unk_0C);
        unk_10 = other.unk_10;
        unk_12 = other.unk_12;
    }

    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
};

struct Unk1AE1C8 {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ Unk1AE1C8Value value;
};

Unk1AE1C8Value FUN_001ae1c8(Unk1AE1C8* self) {
    return self->value;
}
