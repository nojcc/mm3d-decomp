/* armcc 5.04 b82 matched TU. */
/* FUN_00602e94 (0x602E94): stores its second argument at +4 and, when the object at +8 exists, at +0x200 of it
 * (FileSelectScreen_Update calls it). Written from the game's code. */
#include "global.h"

typedef struct Unk602E94Sub {
    /* 0x0 */ char unk_0[0x200];
    /* 0x200 */ u32 unk_200;
} Unk602E94Sub;

typedef struct Unk602E94 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ Unk602E94Sub* unk_8;
} Unk602E94;

extern "C" {

void FUN_00602e94(Unk602E94* self, u32 value) {
    self->unk_4 = value;
    if (self->unk_8 != NULL) {
        self->unk_8->unk_200 = value;
    }
}
}
