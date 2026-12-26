/* RVCT 4.1 b1049 matched TU. */
/* The class at vtable 0x63B0F4 (include/sound/unk_63b0f4.h): its constructor (0x5D15D0), slot 2 (0x5D156C), which asks
 * slot 4 for what the sound uses, slot 3 (0x5D1304), which asks it for the priority alone, and FUN_005d1ab4 (0x5D1AB4),
 * a value that grows with the distance from a listener. Slot 0 is not defined here, so this file does not emit the
 * vtable. No assert string names the file. Written from the game's code. */
#include "sound/unk_63b0f4.h"

#ifdef NON_MATCHING
// The code is the game's; armcc puts the vtable's address after the four numbers in the pool, the game before them.
Unk63B0F4::Unk63B0F4() : unk_04(0.7853982f), unk_08(0.5235988f), unk_0C(2.0943952f), unk_10(0.0f) {
}
#endif

void Unk63B0F4::vfunc_08(void* manager, const Unk5D156C* sound, void* arg3, Unk5D137COut* out) {
    u32 flags = 0;

    if (sound->unk_18 & 1) {
        flags |= 1;
    }
    if (sound->unk_18 & 2) {
        flags |= 2;
    }
    if (sound->unk_18 & 4) {
        flags |= 4;
    }
    if (sound->unk_18 & 8) {
        flags |= 8;
    }
    if (sound->unk_18 & 0x10) {
        flags |= 0x10;
    }
    if (sound->unk_29) {
        flags |= 0x20;
    }
    vfunc_10(manager, sound, arg3, flags, out);
}

s32 Unk63B0F4::vfunc_0C(void* manager, const Unk5D156C* sound, void* arg3) {
    u32 flags = 0x1000000;

    if (sound->unk_18 & 2) {
        flags |= 2;
    }

    Unk5D137COut out;

    vfunc_10(manager, sound, arg3, flags, &out);
    return out.unk_20;
}

extern "C" {

void FUN_005d1ab4(void* manager, const Unk5D1AB4* listener, const Unk5D156C* sound, f32* out, f32 distance) {
    f32 value = 0.0f;
    f32 min = listener->unk_4C;
    f32 max = listener->unk_5C;

    if (distance > min) {
        value = (distance - min) / listener->unk_50 * listener->unk_58;
        if (value > max) {
            value = max;
        }
    }
    *out = value;
}
}
