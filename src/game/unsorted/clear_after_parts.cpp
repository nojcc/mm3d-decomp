/* armcc 5.04 b82 matched TU. */
/* FUN_001454b8 (0x1454B8): destroys its parts and clears itself. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063d460.h"

class Unk1454B8Part {
  public:
    virtual void Destroy();
};

struct Unk1454B8 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ Unk63D460 unk_08;
    /* 0x1C */ void* buf;
    /* 0x20 */ u32 size;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ Unk1454B8Part** parts;
    /* 0x2C */ s32 count;
    /* 0x30 */ char unk_30[0x4];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ char unk_40[0x4];
    /* 0x44 */ u8 unk_44;
    /* 0x45 */ u8 unk_45;
};

extern "C" {

void FUN_001454b8(Unk1454B8* self) {
    if (self->buf != NULL) {
        s32 i;

        for (i = 0; i < self->count; i++) {
            self->parts[i]->Destroy();
        }
        memset(self->buf, 0, self->size);
        self->unk_24 = 0;
        self->count = 0;
    }
    FUN_0014554c(&self->unk_08);
    self->buf = NULL;
    self->size = 0;
    self->unk_24 = 0;
    self->parts = NULL;
    self->count = 0;
    self->unk_34 = 0;
    self->unk_38 = -1;
    self->unk_3C = -1;
    self->unk_45 = 0;
    self->unk_44 = 0;
}
}
