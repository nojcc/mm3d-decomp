/* RVCT 4.1 b1049 matched TU. */
/* The sound archive (Unk63B0D4 in include/sound/archive.h): its constructor (0x1551F4), and lookups that ask its reader
 * and then what is in front of it:
 *   0x180248   a sound: which file it is, and its settings
 *   0x1801F0   an item of kind 3: which file it is
 *   0x198B04   one of kind 5
 *   0x1802A0   where a file is
 *   0x60B6D8   an item of kind 6: which file it is
 *   0x60B730   the values of a sound's 3D part
 *   0x60B788   0x60CF58's
 *   0x60B7E0   the values of a sound that is a wave
 * 0x60CE48 and 0x60CF3C give the reader's counts of kinds 6 and 5. Its slot 0 is not defined here, so this file does
 * not emit the vtable. No assert string names the file. Written from the game's code. */
#include "sound/archive.h"

#ifdef NON_MATCHING
// 5 words off: the game clears +0x110 before it makes the -1, armcc after. 3 with the two pointers in their own struct
// that clears them.
Unk63B0D4::Unk63B0D4() {
    path[0] = '/';
    path[1] = '\0';
}
#endif

s32 Unk63B0D4::FUN_0060b6d8(u32 id, Unk60B6D8Out* out) {
    s32 found = FUN_0060ce64(unk_004.reader, id, out);

    if (unk_004.override != NULL) {
        found |= unk_004.override->Get28(id, out);
    }
    return found;
}

s32 Unk63B0D4::FUN_0060b730(u32 id, Unk60C6F0* out) {
    s32 found = FUN_0060cef0(unk_004.reader, id, out);

    if (unk_004.override != NULL) {
        found |= unk_004.override->Get38(id, out);
    }
    return found;
}

s32 Unk63B0D4::FUN_0060b788(u32 id, void* out) {
    s32 found = FUN_0060cf58(unk_004.reader, id, out);

    if (unk_004.override != NULL) {
        found |= unk_004.override->Get40(id, out);
    }
    return found;
}

s32 Unk63B0D4::FUN_0060b7e0(u32 id, Unk60D1E8Out* out) {
    s32 found = FUN_0060d1e8(unk_004.reader, id, out);

    if (unk_004.override != NULL) {
        found |= unk_004.override->Get44(id, out);
    }
    return found;
}

s32 Unk63B0D4::FUN_00180248(u32 id, Unk180248Out* out) {
    s32 found = FUN_0016aaf0(unk_004.reader, id, out);

    if (unk_004.override != NULL) {
        found |= unk_004.override->Get18(id, out);
    }
    return found;
}

s32 Unk63B0D4::FUN_001801f0(u32 id, Unk1801F0Out* out) {
    s32 found = FUN_00199244(unk_004.reader, id, &out->fileId);

    if (unk_004.override != NULL) {
        found |= unk_004.override->Get1C(id, out);
    }
    return found;
}

s32 Unk63B0D4::FUN_00198b04(u32 id, Unk198B04Out* out) {
    s32 found = FUN_00199314(unk_004.reader, id, out);

    if (unk_004.override != NULL) {
        found |= unk_004.override->Get2C(id, out);
    }
    return found;
}

bool Unk63B0D4::FUN_001802a0(u32 fileId, Unk1802A0Out* out) {
    bool found = FUN_001bd798(unk_004.reader, fileId, out, 0);

    if (found && unk_004.override != NULL) {
        unk_004.override->Get30(fileId, out);
        return true;
    }
    return found;
}

u32 Unk63B0D4::FUN_0060ce48() {
    return FUN_0060ce50(unk_004.reader);
}

u32 Unk63B0D4::FUN_0060cf3c() {
    return FUN_0060cf44(unk_004.reader);
}
