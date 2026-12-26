/* RVCT 4.1 b1049 matched TU. */
/* Unk1B5E04's FUN_005d9e14 (0x5D9E14, include/sound/voice.h): calls the sequence's callback with the variables it can
 * use, and keeps the flag it leaves. Written from the game's code. */
#include "sound/voice.h"

void Unk1B5E04::FUN_005d9e14(u16 arg1, Unk63B520* track) {
    if (callback != NULL) {
        Unk63B520Reader* reader = &track->state.reader;
        Unk5D9E14Info info;

        info.voiceVariables = unk_D0;
        info.globalVariables = D_007C4B24;
        info.trackVariables = FUN_005d79f0(track, 0);
        info.flag = reader->flag;
        callback(arg1, &info, callbackArg);
        reader->flag = info.flag;
    }
}
