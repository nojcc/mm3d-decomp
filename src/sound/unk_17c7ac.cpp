/* RVCT 4.1 b1049 matched TU. */
/* The sound player at vtable 0x63B2A0 (include/sound/player.h): its constructor and its methods. No assert string names
 * it, so the names are placeholders. Written from the game's code. */
#include "sound/player.h"

Unk17C7AC::Unk17C7AC(Unk193F34Owner* arg) : owner(arg), unk_2D42(0), unk_2D44(0), unk_2D48(0) {
}

void Unk17C7AC::vfunc_0C() {
    Unk1B5D68* target = vfunc_20();
    SoundCommandList* list = FUN_001665a8();
    s32 i;

    if (FUN_001517c0(&target->event) == 0) {
        FUN_00166600(list, 1);
        FUN_0017a82c(&target->event);
    }
    Unk193F34::vfunc_0C();
    FUN_005d630c(&unk_1EC0);
    linkHolder.link = NULL;
    for (i = 0; i < 4; i++) {
        fades[i].Reset(0.0f);
        fades[i].Start(1.0f, 1);
    }
    unk_2D42 = true;
}

bool Unk17C7AC::vfunc_14() {
    if (!unk_98) {
        return false;
    }
    return unk_0114.unk_051;
}

void Unk17C7AC::vfunc_1C() {
    FUN_001b4e50(linkHolder.Get());
}

bool Unk17C7AC::vfunc_18() {
    return linkHolder.Get() != NULL;
}

#ifdef NON_MATCHING
// 5 words off: the game works out the address of unk_2D42 again to clear it; RVCT keeps the one it read it from. The
// same with an early return, and with the flag as a class of its own.
void Unk17C7AC::vfunc_10() {
    if (unk_2D42) {
        unk_2D42 = false;
        FUN_005d6be0(&unk_1EC0);
        Unk193F34::vfunc_10();
        owner->Free(this);
    }
}
#endif

#ifdef NON_MATCHING
// 13 words off: registers, and the game takes the player's link before the list for the Insert, RVCT after. The same
// with the priority worked out in the helper. Going through a local pointer to the list for the Insert alone is 7 off.
void Unk17C7AC::vfunc_24() {
    owner->Sort(this, GetPriority());
}
#endif

void Unk17C7AC::vfunc_28() {
    u32 mask;
    s32 i;

    Unk193F34::vfunc_28();
    mask = fadeMask;
    for (i = 0; i < 4; i++) {
        if (mask & 1) {
            fades[i].Step();
        }
        mask >>= 1;
    }
}

#ifdef NON_MATCHING
// 10 words off: registers. The same with the mask shifted in the loop's step; more with the mask read before the list
// is taken, or with the volume worked out first.
void Unk17C7AC::vfunc_30() {
    Unk193F34::vfunc_30();

    SoundCommandList* list = FUN_001665a8();
    u32 mask = fadeMask;
    u32 i;

    for (i = 0; i < 4; i++) {
        if (mask & 1) {
            SoundCommand43* command = NewSoundCommand<SoundCommand43>(list);

            command->id = 43;
            command->target = &unk_0114;
            command->trackMask = 1 << i;
            command->volume = fades[i].Get();
            FUN_0017d1bc(list, command);
        }
        mask >>= 1;
    }
}
#endif

void Unk17C7AC::FUN_005d46d4(u32 arg1, u32 arg2, u32 arg3) {
    SoundCommandList* list = FUN_001665a8();
    SoundCommand40* command = NewSoundCommand<SoundCommand40>(list);

    command->id = 40;
    command->target = &unk_0114;
    command->unk_14 = arg1;
    command->unk_18 = arg2;
    command->unk_1C = arg3;
    FUN_0017d1bc(list, command);
}

void Unk17C7AC::FUN_005d4970(u32 arg1, u32 arg2, u32 arg3) {
    unk_1EC0.unk_014 = arg3;

    SoundCommandList* list = FUN_001665a8();
    SoundCommand39* command = NewSoundCommand<SoundCommand39>(list);

    command->id = 39;
    command->target = &unk_0114;
    command->loader = &unk_1EC0;
    command->unk_18 = arg1;
    command->unk_1C = arg2;
    FUN_0017d1bc(list, command);
}
