/* RVCT 4.1 b1049 matched TU. */
/* The sound library's tracks (include/sound/track.h): their settings, the steps that read their commands, and letting
 * go of their voices. Written from the game's code; no assert string names the file. */
#include "global.h"
#include "sound/voice.h"

void Unk63B520::FUN_005d77e0(bool arg1, s32 ms) {
    state.unk_5F = arg1;
    for (Unk63B520Node* node = nodes; node != NULL; node = node->next) {
        node->unk_17C.Start(arg1 ? 0 : 255, (u32)(ms + 4) / 5);
    }
}

s32 Unk63B520::FUN_005d788c(s32 arg) {
    if (!unk_005) {
        return 0;
    }
    state.unk_70.Step();
    state.unk_76.Step();
    state.unk_7C.Step();
    state.unk_82.Step();
    state.unk_88.Step();
    if (state.unk_64) {
        if (nodes != NULL) {
            return 1;
        }
        state.unk_64 = 0;
    }
    if (state.wait > 0) {
        if (--state.wait > 0) {
            return 1;
        }
    }
    if (state.reader.position != NULL) {
        s32 i = 0;

        while (state.wait == 0 && !state.unk_64) {
            if (++i > 10000) {
                break;
            }
            if (vfunc_08(arg) == 1) {
                return -1;
            }
        }
    }
    return 1;
}

void Unk63B520::FUN_005d79bc() {
    FreeNodes();
}

void Unk63B520::FUN_005d7a60(u8 arg1, f32 arg2) {
    state.unk_EC = arg2;
    state.unk_E2 = arg1;
}

extern "C" {

// Takes the voice out of the track's list, after letting go of it for two of the reasons.
void FUN_005d7ac8(Unk63B520Node* node, u32 reason, Unk63B520* track) {
    if (reason == 0 || reason == 2) {
        FUN_001d6f20(node);
    }
    if (track->voice != NULL) {
        track->voice->vfunc_20(node);
    }
    if (track->nodes == node) {
        track->nodes = node->next;
        return;
    }
    for (Unk63B520Node* it = track->nodes; it->next != NULL; it = it->next) {
        if (it->next == node) {
            it->next = node->next;
            return;
        }
    }
}
}

void Unk63B520::FUN_005d7ed0(s32 arg) {
    if (arg == 0) {
        state.unk_5E = 0;
    } else if (arg == 1) {
        state.unk_5E = 1;
    } else if (arg == 2) {
        StopNodes();
    } else if (arg == 3) {
        DropNodes();
    }
}
