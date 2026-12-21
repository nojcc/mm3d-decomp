/* FUN_001c3d70 (0x1C3D70): pointer index of the 16 at +0x90 of an object whose class has no header, NULL past 15
 * (0x1B4F34 and 0x60D740 call it). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk1C3D70 {
    /* 0x00 */ char unk_00[0x90];
    /* 0x90 */ void* unk_90[16];
};

extern "C" void* FUN_001c3d70(Unk1C3D70* self, s32 index) {
    if (index > 15) {
        return NULL;
    }
    return self->unk_90[index];
}
