/* armcc 5.04 b82 matched TU. */
/* FUN_0016a300 (0x16A300): the value of an id from its archive in use, or from its file when the archive has none.
 * Written from the game's code. */
#include "global.h"

class Unk16A300Archive {
  public:
    virtual void v00() = 0;
    virtual void v04() = 0;
    virtual void v08() = 0;
    virtual void v0C() = 0;
    virtual s32 v10(void* arg) = 0; // +0x10

    /* 0x4 */ u8 active;

    s32 Get(void* arg) {
        return active ? v10(arg) : -1;
    }
};

typedef struct Unk16A300 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ struct Unk1807B8* unk_4;
    /* 0x8 */ Unk16A300Archive* archive;
} Unk16A300;

extern "C" {

s32 FUN_0016a300(Unk16A300* self, void* arg) {
    if (self->archive != NULL) {
        s32 value = self->archive->Get(arg);

        if (value != -1) {
            return value;
        }
    }
    return FUN_001807b8(self->unk_4, arg);
}
}
