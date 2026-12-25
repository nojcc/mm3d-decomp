/* RVCT 4.1 b1049 matched TU. */
/* The sound driver's setters on its records (include/unk_voices.h), each of which marks what it changed:
 *   0x17AEE0, 0x17AF24, 0x17B150   a halfword of the main record; the second is at most 0x8000, the third 0 or 1
 *   0x1B4840                       the fields its flags name, in one of the main record's two parts
 *   0x1DE1BC                       only the mark 0x10 of a voice's data
 * They do nothing when FUN_001c12b0 returns 0. FUN_001d615c (0x1D615C) and FUN_001d6308 (0x1D6308) update every
 * voice. Written from the game's code. */
#include "global.h"
#include "unk_voices.h"

extern "C" {

void FUN_0017aee0(UnkVoices* self, s32 value) {
    if (!FUN_001c12b0()) {
        return;
    }
    UnkVoiceMain* record = self->main[self->mainIndex];
    record->data.unk_B8 = value;
    record->data.unk_BC |= 0x10000;
}

bool FUN_0017af24(UnkVoices* self, u32 value) {
    if (!FUN_001c12b0()) {
        return false;
    }
    if (value > 0x8000) {
        value = 0x8000;
    }
    UnkVoiceMain* record = self->main[self->mainIndex];
    record->data.unk_1E = value;
    record->flags |= 0x80000000;
    return true;
}

bool FUN_0017b150(UnkVoices* self, u32 value) {
    if (!FUN_001c12b0()) {
        return false;
    }
    if (value != 0 && value != 1) {
        return false;
    }
    UnkVoiceMain* record = self->main[self->mainIndex];
    record->data.unk_1A = value;
    record->flags |= 0x40000000;
    return true;
}

bool FUN_001b4840(UnkVoices* self, s32 index, UnkVoiceMainPart* part) {
    if (!FUN_001c12b0()) {
        return false;
    }
    UnkVoiceMain* record = self->main[self->mainIndex];
    UnkVoiceMainData* data = &record->data;

    if (part->flags & 1) {
        data->parts[index].unk_02 = part->unk_02;
    }
    if (part->flags & 4) {
        data->parts[index].unk_06 = part->unk_06;
        data->parts[index].unk_0C = part->unk_0C;
        data->parts[index].unk_0E = part->unk_0E;
        data->parts[index].unk_10 = part->unk_10;
        data->parts[index].unk_12 = part->unk_12;
    }
    if (part->flags & 2) {
        data->parts[index].unk_08 = part->unk_08;
    }
    data->parts[index].flags |= part->flags;
    if (index == 0) {
        record->flags |= 0x400;
    } else if (index == 1) {
        record->flags |= 0x800;
    }
    return true;
}

void FUN_001d615c(UnkVoices* self) {
    for (s32 i = 0; i < 24; i++) {
        FUN_001cbb40(self->unk_15DC[i]->voice);
    }
}

void FUN_001d6308(UnkVoices* self) {
    for (s32 i = 0; i < 24; i++) {
        FUN_001da138(self->unk_15DC[i]->voice);
    }
}

bool FUN_001de1bc(UnkVoices* self, s32 voice) {
    if (!FUN_001c12b0()) {
        return false;
    }
    UnkVoiceData* data = self->data[self->dataIndex & 1][voice];
    data->flags |= 0x10;
    return true;
}
}
