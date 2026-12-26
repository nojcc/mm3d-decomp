/* RVCT 4.1 b1049 matched TU. */
/* Functions that queue one command for the sound thread (include/sound/command.h) and belong to no player. The names
 * are placeholders. Written from the game's code. */
#include "sound/command.h"
#include "sound/player.h"

struct Unk115678 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk19A150 volume; // counted in the sound thread's steps of 5 ms
};

extern "C" {

void FUN_00115678(Unk115678* self, u32 ms, f32 volume) {
    if (volume < 0.0f) {
        volume = 0.0f;
    }
    self->volume.FUN_001c6acc(volume, (ms + 4) / 5);
    if (ms == 0) {
        SoundCommandList* list = FUN_001665a8();
        SoundCommand56* command = NewSoundCommand<SoundCommand56>(list);

        command->id = 56;
        command->flags = 0x40;
        FUN_0017d1bc(list, command);
    }
}

bool FUN_00193b54(u8 arg0, void* arg1) {
    SoundCommandList* list = FUN_001665a8();
    SoundCommand51* command = NewSoundCommand<SoundCommand51>(list);

    command->id = 51;
    command->unk_10 = arg0;
    command->unk_14 = arg1;
    FUN_0017d1bc(list, command);
    return true;
}

void FUN_001666bc(u8 arg0, void* arg1) {
    SoundCommandList* list = FUN_001665a8();
    SoundCommand55* command = NewSoundCommand<SoundCommand55>(list);

    command->id = 55;
    command->unk_10 = arg0;
    command->unk_18 = arg1;
    FUN_0017d1bc(list, command);
    FUN_00166718(list, FUN_00166600(list, 1));
}

void FUN_005db13c(u32 arg0, u32 arg1) {
    SoundCommandList* list = FUN_001665a8();
    SoundCommand47* command = NewSoundCommand<SoundCommand47>(list);

    command->id = 47;
    command->unk_10 = arg0;
    command->unk_14 = arg1;
    FUN_0017d1bc(list, command);
}
}
