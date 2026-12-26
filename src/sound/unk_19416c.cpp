/* RVCT 4.1 b1049 matched TU. */
/* The sound players at vtables 0x63B36C and 0x63B700 (include/sound/player.h): their methods. No assert string names
 * them, so the names are placeholders. Written from the game's code. */
#include "sound/player.h"

Unk19416C::Unk19416C(Unk193F34Owner* arg) : owner(arg), unk_11C(false), unk_11D(false) {
}

Unk194B14::Unk194B14(Unk193F34Owner* arg) : owner(arg), unk_11C(false), unk_11D(false) {
}

void Unk19416C::vfunc_0C() {
    Unk193F34::vfunc_0C();
    unk_114 = NULL;
    unk_11C = true;
    unk_11D = false;
}

void Unk19416C::vfunc_10() {
    if (unk_11C) {
        unk_11C = false;
        unk_11D = false;
        Unk193F34::vfunc_10();
        owner->Free(this);
    }
}

#ifdef NON_MATCHING
// About 27 words off: the game limits the player's own priority with a usat, though the ones in the loop with compares,
// and keeps the player in r0 through the loop. CLAMP gives the usat, but then the walk is not inlined.
void Unk19416C::vfunc_24() {
    owner->Sort(this, GetPriority());
}
#endif

bool Unk19416C::vfunc_14() {
    return unk_11D || (unk_98 && unk_124.state >= 3);
}

void Unk19416C::FUN_0017d170(u32 arg1, u32 arg2) {
    SoundCommandList* list = FUN_001665a8();
    SoundCommand19* command = NewSoundCommand<SoundCommand19>(list);

    command->id = 19;
    command->target = &unk_124;
    command->unk_18 = arg1;
    command->unk_1C = arg2;
    FUN_0017d1bc(list, command);
}

#ifdef NON_MATCHING
// 17 words off: the game copies the pair out of s16 and s17 with a vstmia, RVCT with two stores, and in other
// registers.
void Unk19416C::FUN_005d5214(u32 arg1, u32 arg2, u32 arg3, u8 arg4, s8 arg5, SoundCommand13::Pair arg6) {
    SoundCommandList* list = FUN_001665a8();
    SoundCommand13* command = NewSoundCommand<SoundCommand13>(list);

    command->id = 13;
    command->target = &unk_124;
    command->unk_14 = arg1;
    command->unk_18 = arg2;
    command->unk_1C = arg3;
    command->unk_20 = arg4;
    command->unk_21 = arg5;
    command->unk_24 = arg6;
    FUN_0017d1bc(list, command);
}
#endif

void Unk19416C::FUN_005d50c8(const Unk5D50C8Args* arg1, const Unk5DB074* arg2) {
    SoundCommandList* list = FUN_001665a8();
    SoundCommand14* command = NewSoundCommand<SoundCommand14>(list);

    command->id = 14;
    command->target = &unk_124;
    command->unk_14 = *arg2;
    command->unk_20 = arg1->unk_00;
    command->unk_24 = arg1->unk_04;
    command->unk_28 = arg1->unk_1C;
    command->unk_2C[0] = *arg1->unk_08[0];
    command->unk_2C[1] = *arg1->unk_08[1];
    command->unk_2C[2] = *arg1->unk_08[2];
    command->unk_2C[3] = *arg1->unk_08[3];
    command->unk_2C[4] = *arg1->unk_08[4];
    FUN_0017d1bc(list, command);
}

void Unk194B14::FUN_005daefc(const Unk5DAEFCArgs* arg1, const Unk5DB074* arg2) {
    SoundCommandList* list = FUN_001665a8();
    SoundCommand35* command = NewSoundCommand<SoundCommand35>(list);

    command->id = 35;
    command->target = &unk_120;
    command->unk_14 = *arg2;
    command->unk_24 = arg1->unk_4;
    command->unk_20 = arg1->unk_0;
    command->unk_28 = arg1->unk_C;
    command->unk_2C = *arg1->unk_8;
    command->unk_34 = arg2->unk_0;
    FUN_0017d1bc(list, command);
}

void Unk194B14::vfunc_0C() {
    Unk193F34::vfunc_0C();
    unk_114 = NULL;
    unk_11C = true;
    unk_11D = false;
}

void Unk194B14::vfunc_10() {
    if (unk_11C) {
        unk_11C = false;
        unk_11D = false;
        Unk193F34::vfunc_10();
        owner->Free(this);
    }
}

#ifdef NON_MATCHING
// About 27 words off: the game limits the player's own priority with a usat, though the ones in the loop with compares,
// and keeps the player in r0 through the loop. CLAMP gives the usat, but then the walk is not inlined.
void Unk194B14::vfunc_24() {
    owner->Sort(this, GetPriority());
}
#endif

bool Unk194B14::vfunc_14() {
    return unk_11D || (unk_98 && unk_120.state >= 3);
}

#ifdef NON_MATCHING
// 8 words off: the player, the flag and the command are in other registers. More with the flags stored first, or with
// u8 arguments.
void Unk194B14::FUN_005daf7c(bool arg1, bool arg2) {
    SoundCommandList* list = FUN_001665a8();
    SoundCommandFlag* command = NewSoundCommand<SoundCommandFlag>(list);

    command->id = 37;
    command->target = &unk_120;
    command->unk_14 = arg1;
    command->unk_15 = arg2;
    FUN_0017d1bc(list, command);
}
#endif

void Unk194B14::FUN_005db074(u32 arg1, u32 arg2, const Unk5DB074* arg3, u8 arg4) {
    SoundCommandList* list = FUN_001665a8();
    SoundCommand34* command = NewSoundCommand<SoundCommand34>(list);

    command->id = 34;
    command->target = &unk_120;
    command->unk_14 = *arg3;
    command->unk_20 = arg1;
    command->unk_24 = arg2;
    command->unk_28 = arg4;
    FUN_0017d1bc(list, command);
    unk_11D = 1;
}
