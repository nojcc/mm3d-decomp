/* armcc 5.04 b82 matched TU. */
/* FUN_0016aaf0 (0x16AAF0): reads the sound's information into this record. Written from the game's code. */
#include "global.h"

struct Unk16AAF0I {
    u32 a, b;
    u8 c;
};
struct Unk16AAF0O {
    u32 a, b, c, d, e;
    u8 f, g, h;
};
typedef struct Unk16AAF0 {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ void* unk_3C;
} Unk16AAF0;

extern "C" {

bool FUN_0016aaf0(Unk16AAF0* self, u32 id, Unk16AAF0O* out) {
    Unk16AAF0I* info = (Unk16AAF0I*)FUN_00198de0(self->unk_3C, id);

    if (info == NULL) {
        return false;
    }
    out->a = info->a;
    out->b = info->b;
    out->e = info->c;
    out->f = FUN_00180520((struct Unk16A3F8*)info);
    out->g = FUN_00180544((struct Unk180544*)info);
    out->d = FUN_001805c0((struct Unk16A3F8*)info);
    out->c = FUN_00180594((struct Unk180544*)info);
    out->h = FUN_00180570((struct Unk16A3F8*)info);
    return true;
}
}
