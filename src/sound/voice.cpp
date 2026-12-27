/* RVCT 4.1 b1049 matched TU. */
/* The sound library's three kinds of voice (include/sound/voice.h). Their slots 0 are not defined here, so this file
 * does not emit the vtables. No assert string names the file. Written from the game's code. */
#include "sound/voice.h"

#include "sound/loader.h"
#include "sound/unk_63b344.h"

template <class T> static inline T Min(T a, T b) {
    if (a > b) {
        return b;
    }
    return a;
}

#ifdef NON_MATCHING
// 9 words off: the game keeps 127 in r0 and the address of unk_68 in r1, armcc in r1 and r2. 4 with unk_88 set in its
// own inline method.
void Unk1B5CD8::vfunc_08() {
    Unk1B5D68::vfunc_08();
    unk_5D = 0;
    unk_60 = 1.0f;
    unk_5E = 64;
    unk_64 = NULL;
    unk_68 = NULL;
    unk_6C.index = -1;
    unk_88.unk_00 = 1.0f;
    unk_88.unk_09 = 64;
    unk_88.unk_0A = 0;
    unk_88.unk_0C = 0;
    unk_88.unk_0D = 0;
    unk_88.unk_0B = 127;
    FUN_001c2074(&unk_78);
    unk_5C = 0;
    channel = NULL;
    unk_5F = -1;
    state = 0;
    unk_A2 = 0;
    unk_A1 = 1;
}
#endif

void Unk1B5CD8::vfunc_0C() {
    unk_0F = 1;
    if (unk_A2) {
        FUN_001d0f1c(FUN_001b5c30(), this);
        unk_A2 = 0;
    }
    if (unk_0D) {
        unk_0D = 0;
    }
    if (unk_0C) {
        FUN_001b4dd4(FUN_001ccd24(), this);
        if (channel != NULL) {
            if (channel->unk_135) {
                FUN_005d86cc();
                channel->FUN_001d6f38();
            }
            if (channel != NULL) {
                FUN_001d6f20(channel);
                channel = NULL;
            }
        }
        unk_0C = 0;
    }
    if (unk_A1) {
        FUN_001cc85c(this);
        unk_A1 = 0;
    }
    if (task != NULL) {
        pool->Free(task);
        task = NULL;
    }
}

inline Unk1B5CD8Loaded Unk1B5CD8::GetLoaded() const {
    Unk1B5CD8Loaded loaded;

    loaded.unk_0 = task->unk_34;
    loaded.unk_4 = task->unk_38;
    return loaded;
}

void Unk1B5CD8::Entry_vfunc_08() {
    switch (state) {
        case 1: {
            if (pool == NULL) {
                return;
            }

            Unk63B548* item = pool->Alloc();

            if (item == NULL) {
                return;
            }
            task = item;
            state = 2;
            item->Start(files);
        }
        // fallthrough
        case 2: {
            Unk63B548* item = task;

            if (item->entry == NULL) {
                Unk5D1114Entry* entry = FUN_005d1148(item->files.owner);

                item->entry = entry;
                if (entry == NULL) {
                    return;
                }
                FUN_005d4540(entry);
            }
            switch (item->unk_14) {
                case 0:
                    FUN_001d0a6c(Unk19405C::FUN_0019405c(), item, 1);
                    return;
                case 3:
                case 4:
                    break;
                default:
                    return;
            }
            if (!task->ok) {
                Finish();
                return;
            }
            SetFiles(GetLoaded());
        }
        default:
            break;
    }
    if (!unk_0C) {
        return;
    }
    if (!unk_0D) {
        return;
    }
    if (!unk_0E) {
        if (unk_5C) {
            if (channel == NULL) {
                Finish();
                return;
            }
        } else if (!FUN_005d8570()) {
            Finish();
            return;
        }
    }
    FUN_005d86cc();
}

bool Unk1B5CD8::FUN_005d8570() {
    s32 priority = unk_5E + 64;
    Unk5D60F8Info info;

    {
        Unk5D5440 wave(unk_68, unk_5F);

        if (!FUN_0060bfe4(&wave, &info, 0)) {
            return false;
        }
    }

    // The sample it starts from.
    u32 start = 0;

    switch (unk_6C.unit) {
        case 0:
            start = unk_6C.start;
            break;
        case 1:
            start = (s64)unk_6C.start * info.rate / 1000;
            break;
    }

    if (start > info.frameCount) {
        return false;
    }

    Unk63B520Node* node = FUN_005da620(Min(info.channelCount, 2), priority, FUN_005d88f4, this);

    if (node == NULL) {
        return false;
    }

    {
        Unk17CF94 reader(unk_64);

        if (!FUN_0060cb10(&reader, &unk_88, unk_6C.index)) {
            return false;
        }
    }
    FUN_005d44e0(&node->unk_094, unk_88.envelope.unk_0);
    FUN_005d4448(&node->unk_094, unk_88.envelope.unk_3);
    FUN_005d4468(&node->unk_094, unk_88.envelope.unk_1);
    node->unk_094.SetUnk18(unk_88.envelope.unk_2);
    FUN_005d43b4(&node->unk_094, unk_88.envelope.unk_4);
    node->unk_138 = unk_5D;
    FUN_001cc504(node->unk_1A8, unk_14.unk_1A);
    node->FUN_005da98c(&info, -1, start);
    channel = node;
    unk_5C = true;
    return true;
}

void Unk1B5CD8::vfunc_10() {
    unk_0D = 1;
}

void Unk1B5CD8::vfunc_14() {
    Finish();
}

void Unk1B5CD8::vfunc_18(bool flag) {
    unk_0E = flag;
    Unk63B520Node* node = channel;

    if (node != NULL && node->unk_135 && node->IsPaused() != flag) {
        node->unk_134 = flag;
        FUN_005d62c4(node->unk_1A8, flag);
    }
}

void Unk1B5CD8::Range_vfunc_08(u32 lo, u32 hi) {
    if (!unk_0C) {
        return;
    }
    if (lo <= (u32)unk_64 && (u32)unk_64 <= hi) {
        Finish();
    }
}

void Unk63B5F4::vfunc_08() {
    Unk1B5D68::vfunc_08();
    unk_50 = 0;
    unk_51 = 0;
    unk_54 = 0;
    unk_55 = 0;
    unk_56 = 0;
    unk_52 = 0;
    unk_53 = 0;
    unk_58 = 0;
    unk_20C = 0;
    unk_F4 = 1.0f;
    unk_F8 = 127;
    unk_F9 = 0;
    unk_FA = 0;
    for (u32 i = 0; i < 4; ++i) {
        Unk5D912C& track = tracks[i];

        track.Reset();
    }
    for (u32 i = 0; i < 8; ++i) {
        channels[i].Clear();
    }
}

void Unk63B5F4::vfunc_0C() {
    if (unk_50) {
        unk_52 = 1;
        FreeBlocks();
        FreeOutputs();
        unk_64 = NULL;
        unk_0C = 0;
        unk_50 = 0;
        FUN_001cc85c(this);
    }
}

void Unk63B5F4::vfunc_10() {
    if (unk_0D) {
        return;
    }
    for (u32 i = 0; i < trackCount; i++) {
        Unk5D912C& track = tracks[i];

        if (!track.unk_00) {
            continue;
        }

        Unk5D60F8Info info;

        info.unk_00 = unk_80;
        info.channelCount = track.count;
        info.rate = unk_84;
        for (s32 j = 0; j < track.count; j++) {
            Unk1B5CB4* channel = track.channels[j];

            if (channel == NULL) {
                continue;
            }

            Unk5D60F8* output = channel->output;

            if (output == NULL) {
                continue;
            }
            FUN_005d60f8(output, &info, 0);
            FUN_005d62e4(output);
        }
    }
    UpdatePaused();
    FUN_001b4e08(FUN_001b5c30(), static_cast<Unk1D0F1C*>(this));
    unk_0D = 1;
}

void Unk63B5F4::vfunc_18(bool flag) {
    unk_0E = flag;
    if (flag) {
        unk_55 = 1;
    }
    UpdatePaused();
}

#ifdef NON_MATCHING
// About 2 words off. It matches with the call in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void Unk63B5F4::vfunc_14() {
    Unk19405C::FUN_0019405c()->FUN_005d4a44(unk_60);
    for (u32 i = 0; i < channelCount; i++) {
        if (channels[i].output != NULL) {
            FUN_001d0d28(channels[i].output);
        }
    }
    if (unk_0D) {
        FUN_001d0f1c(FUN_001b5c30(), this);
        unk_0D = 0;
    }
}
#endif

void Unk1B5E04::vfunc_0C() {
    unk_0F = 1;
    FUN_001ccca8();
    if (unk_0C) {
        FUN_001b4dd4(FUN_001ccd24(), this);
        unk_0C = 0;
    }
    for (u32 i = 0; i < 4; i++) {
        FUN_005d5420(&unk_134[i]);
        FUN_005d5e84(&unk_F4[i]);
    }
    if (unk_165) {
        FUN_001cc85c(this);
        unk_165 = 0;
    }
    if (task != NULL) {
        pool->Free(task);
        task = NULL;
    }
}

void Unk1B5E04::vfunc_10() {
    unk_0D = 1;
}

void Unk1B5E04::vfunc_18(bool flag) {
    unk_0E = flag;
    for (s32 i = 0; i < 16; i++) {
        Unk63B520* track = GetTrack(i);

        if (track != NULL) {
            FUN_005d7a0c(track, flag);
        }
    }
}

void Unk1B5E04::vfunc_20(Unk63B520Node* node) {
}

void Unk1B5E04::Range_vfunc_08(u32 lo, u32 hi) {
    s32 i;

    if (unk_0C) {
        for (i = 0; i < 16; i++) {
            Unk63B520* track = GetTrack(i);

            if (track != NULL) {
                u32 data = (u32)track->state.reader.data;

                if (lo <= data && data <= hi) {
                    vfunc_0C();
                    break;
                }
            }
        }
        for (u32 i = 0; i < 4; i++) {
            u32 data = (u32)unk_134[i].unk_0;

            if (lo <= data && data <= hi) {
                FUN_005d5420(&unk_134[i]);
            }
        }
    }
}
