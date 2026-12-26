/* RVCT 4.1 b1049 matched TU. */
/* The sound players' base class (include/sound/player.h): its constructor and its methods. No assert string names it,
 * so the names are placeholders. Written from the game's code. */
#include "sound/player.h"

extern "C" {
void FUN_00193dec(LinkList* list, Unk193F34* player); // 0x193DEC: takes the player out of the list
}

Unk193F34::Unk193F34()
    : unk_44(0.0f), unk_48(0.0f), unk_4C(0), unk_50(0), unk_54(0), unk_58(1.0f), unk_5C(1.0f), unk_60(0.0f), unk_9B(0),
      unk_E8(NULL), unk_EC(0), unk_F0(NULL) {
    link.next = NULL;
    link.prev = NULL;
    unk_FC.next = NULL;
    unk_FC.prev = NULL;
    unk_104.next = NULL;
    unk_104.prev = NULL;
    unk_10C.next = NULL;
    unk_10C.prev = NULL;
}

void Unk193F34::vfunc_0C() {
    unk_B0 = D_006A4084++;
    unk_04 = 0;
    unk_08.handle = NULL;
    unk_0C.handle = NULL;
    unk_10 = NULL;
    unk_14 = 0;
    unk_18 = NULL;
    unk_AC = -1;
    unk_1C = 0;
    unk_20 = 0;
    pool = NULL;
    unk_28 = NULL;
    unk_2C = 0;
    unk_9C = 0;
    unk_9D = 0;
    unk_9E = 0;
    unk_9F = 0;
    unk_94 = 0;
    unk_95 = 0;
    unk_96 = 0;
    unk_97 = 0;
    unk_98 = 0;
    unk_A0 = 0;
    unk_A4 = 0;
    unk_A8 = 0;
    unk_64.Reset(1.0f);
    unk_74.Reset(1.0f);
    unk_84.Reset(1.0f);
    unk_C4 = 1.0f;
    unk_CC = 1.0f;
    unk_C8 = 0.0f;
    unk_B4.Reset(1.0f);
    unk_D0 = 0.0f;
    unk_9A = -1;
    unk_D4 = 0.0f;
    unk_E4 = 0.0f;
    unk_D8 = 0.0f;
    unk_DC = 0.0f;
    unk_E0 = 0.0f;
    unk_30.a = 1.0f;
    unk_30.b = 1.0f;
    unk_30.c = 0.0f;
    unk_30.d = 0.0f;
    unk_30.e = 0.0f;
    unk_44 = 0.0f;
    unk_48 = 0.0f;
    unk_50 = 0;
    unk_4C = -1;
    unk_54 = 0;
    unk_5C = 1.0f;
    unk_58 = 1.0f;
    unk_60 = 0.0f;
    if (unk_EC != 0) {
        memset(unk_E8, 0, unk_EC);
    }
    Unk1B5D68* target = vfunc_20();
    SoundCommandList* list = FUN_001665a8();
    SoundCommand3* command = NewSoundCommand<SoundCommand3>(list);

    command->id = 3;
    command->target = target;
    command->status = &unk_98;
    FUN_0017d1bc(list, command);
    FUN_0016209c(&target->event);
    unk_9B = 1;
}

void Unk193F34::vfunc_10() {
    if (unk_9B == 0 || unk_9B >= 2) {
        return;
    }
    unk_AC = -1;
    unk_08.Release();
    unk_0C.Release();
    if (vfunc_18()) {
        vfunc_1C();
    }
    if (unk_10 != NULL) {
        unk_10->FUN_005d4138(this);
    }
    if (unk_18 != NULL) {
        FUN_00193dec(unk_18, this);
    }
    if (pool != NULL) {
        pool->vfunc_0C(unk_28, this);
        unk_28 = NULL;
    }
    if (unk_95) {
        SoundCommandList* list = FUN_001665a8();
        SoundCommand6* command = NewSoundCommand<SoundCommand6>(list);

        command->id = 6;
        command->target = vfunc_20();
        command->unk_14 = unk_97;
        FUN_0017d1bc(list, command);
        unk_95 = 0;
    }
    unk_98 = 0;
    unk_9C = 2;

    SoundCommandList* list = FUN_001665a8();
    SoundCommand4* command = NewSoundCommand<SoundCommand4>(list);

    command->id = 4;
    command->target = vfunc_20();
    FUN_0017d1bc(list, command);
    if (unk_F0 != NULL) {
        unk_F0();
        unk_F0 = NULL;
    }
    unk_97 = 0;
    unk_9B = 2;
}

void Unk193F34::vfunc_28() {
    unk_64.Step();
    unk_84.Step();
    unk_B4.Step();
}

#ifdef NON_MATCHING
// About 44 words off: the order the values are read in, and the registers they are kept in. More with one expression
// for each value, or with every value read before the first sum.
void Unk193F34::vfunc_30() {
    vfunc_2C();

    f32 volume = 1.0f;

    if (unk_9E == 2) {
        volume = 0.0f;
    } else {
        volume *= unk_C4;
        volume *= unk_10->volume;
        volume *= unk_B4.FUN_00137e3c();
        volume *= unk_64.FUN_00137e3c();
        volume *= unk_74.FUN_00137e3c();
        volume *= unk_84.FUN_00137e3c();
        volume *= unk_30.a;
        volume *= unk_58;
    }

    f32 pitch = 1.0f;

    pitch *= unk_CC;
    pitch *= unk_30.b;
    pitch *= unk_5C;

    f32 value1C = 0.0f;

    value1C += unk_C8;
    value1C += unk_30.c;
    value1C += unk_60;

    f32 value24 = 0.0f;

    value24 += unk_D0;
    value24 += unk_44;
    value24 += unk_10->unk_40;

    f32 value20 = 0.0f;

    value20 += unk_E4;
    value20 += unk_30.d;

    s32 value28 = unk_9A;
    f32 value2C = unk_D4;

    if (value28 == -1) {
        value28 = unk_10->unk_44;
        value2C = unk_10->unk_48;
        if (value28 == -1) {
            value28 = unk_4C;
            value2C = unk_48;
        }
    }

    f32 value30 = 0.0f;

    value30 += unk_D8;
    value30 += unk_10->unk_4C;

    f32 value34 = 0.0f;

    value34 += unk_DC;
    value34 += unk_10->unk_50;
    value34 += unk_30.e;

    f32 value38 = 0.0f;

    value38 += unk_E0;
    value38 += unk_10->unk_54;

    SoundCommandList* list = FUN_001665a8();
    SoundCommand8* command = NewSoundCommand<SoundCommand8>(list);

    command->id = 8;
    command->target = vfunc_20();
    command->volume = volume;
    command->pitch = pitch;
    command->unk_1C = value1C;
    command->unk_20 = value20;
    command->unk_24 = value24;
    command->unk_28 = value28;
    command->unk_2C = value2C;
    command->unk_30 = value30;
    command->unk_34 = value34;
    command->unk_38 = value38;
    FUN_0017d1bc(list, command);
}
#endif

void Unk193F34::FUN_005d3dc0(bool arg1) {
    SoundCommandList* list = FUN_001665a8();
    SoundCommandFlag* command = NewSoundCommand<SoundCommandFlag>(list);

    command->id = 9;
    command->target = vfunc_20();
    command->unk_14 = arg1;
    FUN_0017d1bc(list, command);
}

void Unk193F34::FUN_005d3e1c(bool arg1) {
    SoundCommandList* list = FUN_001665a8();
    SoundCommandFlag* command = NewSoundCommand<SoundCommandFlag>(list);

    command->id = 10;
    command->target = vfunc_20();
    command->unk_15 = arg1;
    FUN_0017d1bc(list, command);
}

void Unk193F34::FUN_005d3e78(u8 arg1, s32 arg2) {
    unk_50 = arg2;
    unk_99 = arg1;
}

void Unk193F34::FUN_005d4080(bool arg1) {
    SoundCommandList* list = FUN_001665a8();
    SoundCommandFlag* command = NewSoundCommand<SoundCommandFlag>(list);

    command->id = 11;
    command->target = vfunc_20();
    command->unk_14 = arg1;
    FUN_0017d1bc(list, command);
}
