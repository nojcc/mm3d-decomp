/* armcc 5.04 b82 matched TU. */
/* FUN_0023efd8 (0x23EFD8): adds a record with the actor's two sizes to the play state's list. Written from the
 * game's code. */
#include "global.h"

struct Unk23EFD8V {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual s32 v9();
    virtual void v10();
    virtual s32 v11();
};
typedef struct Unk23EFD8 {
    /* 0x00 */ Unk23EFD8V vt;
    /* 0x04 */ char unk_04[0x78];
    /* 0x7C */ u8 unk_7C;
} Unk23EFD8;

typedef struct Unk23EFD8P {
    /* 0x0000 */ char unk_0000[0x8D28];
    /* 0x8D28 */ char unk_8D28[4];
} Unk23EFD8P;

extern "C" {

#ifdef NON_MATCHING
// The code is the game's, but config/us/functions.csv keeps FUN_00232144, which it calls, inside another function's
// row.
void FUN_0023efd8(Unk23EFD8* self, Unk23EFD8P* play) {
    void* record = FUN_00232168(play->unk_8D28, self);
    s32 a = ((Unk23EFD8V*)self)->v9();
    s32 b = ((Unk23EFD8V*)self)->v11();

    FUN_00232144(record, self->unk_7C, b, a);
}
#endif
}
