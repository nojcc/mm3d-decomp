/* RVCT 4.1 b1049 matched TU. */
/* Unk5D6350::FUN_005d6350 (0x5D6350; include/sound/loader.h): reads the header of a stream file of kind 0, tells the
 * player about it, gives the command each channel's decoding values, and works out which blocks the stream loops from
 * and ends with. No assert string names it. Written from the game's code. */
#include "sound/loader.h"

bool Unk5D6350::FUN_005d6350(SoundCommand41* command) {
    if (!FUN_005d5c24(&reader, D_007C4D60, 0x4000)) {
        return false;
    }
    command->unk_10 = unk_10;
    command->unk_38 = unk_38;

    Unk1CDC1C* r = &reader.reader;
    Unk1D1DE4Data data;

    if (!FUN_0060cc2c(&reader, &data)) {
        return false;
    }

    u32 channelCount = FUN_0060cc50(&reader);

    info->channelCount = channelCount;
    info->encoding = FUN_001cbff8(data.encoding);
    info->rate = data.unk_04[0];
    info->loops = data.unk_01[0];
    info->loopStart = data.unk_04[1];
    info->loopEnd = data.unk_04[2];
    info->blockFrames = data.unk_04[5];
    info->blockSize = data.unk_04[4];
    info->unk_24 = data.unk_04[8];
    info->unk_28 = data.unk_04[7];

    if (FUN_0060cd9c(r)) {
        u32 count = FUN_0060c27c(r->unk_4)->count;

        if (count > 4) {
            count = 4;
        }
        for (u32 i = 0; i < count; i++) {
            Unk60CCF8Out track;

            if (!FUN_0060ccf8(r, &track, i)) {
                return false;
            }
            info->tracks[i].unk_0 = track.unk_0;
            info->tracks[i].unk_1 = track.unk_1;
            info->tracks[i].unk_2 = track.unk_2;
            info->tracks[i].unk_3 = track.unk_3;
            info->tracks[i].count = track.count;
            for (s32 k = 0; k < track.count; k++) {
                info->tracks[i].channels[k] = track.channels[k];
            }
            info->tracks[i].unk_4 = 127;
            for (s32 k = 0; k < 2; k++) {
                info->tracks[i].unk_5[k] = 0;
            }
            info->tracks[i].unk_7 = 64;
            info->tracks[i].unk_8 = 0;
            info->tracks[i].unk_9 = 0;
        }
    }

    u8 encoding = info->encoding;

    this->encoding = encoding;
    if (encoding == 3) {
        for (u32 i = 0; i < channelCount; i++) {
            Unk1CDC1CInfo channel;
            Unk1CDC1CLoop loop;

            if (!FUN_0060cc74(&reader, &channel, &loop, i)) {
                return false;
            }

            Unk5D6350Coef& coef = coefs[i];

            memcpy(coef.unk_00, channel.unk_00, 0x20);
            coef.unk_20 = channel.unk_20;
            coef.unk_22 = channel.unk_22;
            coef.unk_24 = channel.unk_24;
            coef.loop.unk_0 = loop.unk_0;
            coef.loop.unk_2 = loop.unk_2;
            coef.loop.unk_4 = loop.unk_4;
            command->unk_18[i] = &coef;
        }
    } else {
        for (u32 i = 0; i < channelCount; i++) {
            command->unk_18[i] = NULL;
        }
    }

    u32 start = reader.GetDataOffset() + 8 + data.unk_04[12];
    u32 last = (data.unk_04[2] - 1) / data.unk_04[5];
    u32 first = data.unk_04[1] / data.unk_04[5];
    u32 loop = start + data.unk_04[4] * (channelCount * first);

    file->vfunc_40(start, 0);
    lastBlock = last;
    loopBlock = first;
    dataOffset = start;
    loopOffset = loop;
    unk_50 = 0;

    bool (*callback)(u32*, void*) = this->callback;

    if (callback != NULL) {
        u32 value = 0;

        if (!callback(&value, callbackArg)) {
            return false;
        }
        unk_58 = value;

        u32 end = info->loopEnd;

        rangeStart = 0;
        rangeEnd = end;
    } else {
        rangeStart = 0;
        rangeEnd = data.unk_04[2];
    }
    unk_5C = 0;
    FUN_005d5e6c(&reader);
    return true;
}
