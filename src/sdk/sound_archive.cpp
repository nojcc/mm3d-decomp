/* RVCT 4.1 b1049 matched TU. */
/* The sound archive's reader (include/sdk/sound_archive.h): each function finds an id's entry in the block of
 * information and copies what it leads to, for one of the kinds of entry; it returns whether there was one.
 *   0x19926C, 0x19944C, 0x60D1E8   entries FUN_00198de0 finds, of kind 3, 1 and 2
 *   0x1BD798                       entries FUN_001bd508 finds, of both kinds
 * No assert string names the file, so the name is a placeholder. Written from the game's code. */
#include "sdk/sound_archive.h"

struct Unk19926COut {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u8 unk_8;
    /* 0x9 */ bool unk_9;
};

struct Unk19944COut {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ s32 unk_04[4];
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ bool unk_19;
};

struct Unk1BD798Out {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ s32 offset;
    /* 0x8 */ void* unk_8;
};

struct Unk60C5E4 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
};

struct Unk60D1E8Out {
    /* 0x0 */ bool unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
};

extern "C" {

bool FUN_0019926c(Unk1BD798* self, u32 id, Unk19926COut* out) {
    Unk198DE0Ref ref = FUN_00198de0(self->info, id);

    if (ref.entry == NULL) {
        return false;
    }
    if (FUN_00199118(ref) != 3) {
        return false;
    }

    Unk1BD780* data = FUN_001bd780(ref);

    out->unk_0 = data->unk_0;
    out->unk_4 = data->unk_4;
    out->unk_8 = FUN_001bd5b8(data);
    out->unk_9 = FUN_001bd5e0(data);
    return true;
}

bool FUN_0019944c(Unk1BD798* self, u32 id, Unk19944COut* out) {
    Unk198DE0Ref ref = FUN_00198de0(self->info, id);

    if (ref.entry == NULL) {
        return false;
    }
    if (FUN_00199118(ref) != 1) {
        return false;
    }

    Unk1BD78C* data = FUN_001bd78c(ref);

    out->unk_00 = FUN_001bd68c(data);
    out->unk_14 = data->unk_8;
    out->unk_18 = FUN_001bd6ac(data);
    out->unk_19 = FUN_001bd6d4(data);
    FUN_001bd62c(data, out->unk_04);
    return true;
}

bool FUN_001bd798(Unk1BD798* self, u32 id, Unk1BD798Out* out) {
    Unk1BD508Ref ref = FUN_001bd508(self->info, id);

    if (ref.entry == NULL) {
        return false;
    }
    switch (FUN_001bd734(ref)) {
        case 0: {
            Unk1BD758* data = FUN_001bd758(ref);

            out->unk_0 = data->unk_8;
            out->offset = data->offset != -1 ? data->offset + 8 : data->offset;
            break;
        }
        case 1:
            out->unk_8 = FUN_001bd708(ref);
            break;
        case 2:
            return false;
    }
    return true;
}

bool FUN_0060d1e8(Unk1BD798* self, u32 id, Unk60D1E8Out* out) {
    Unk198DE0Ref ref = FUN_00198de0(self->info, id);

    if (ref.entry == NULL) {
        return false;
    }
    if (FUN_00199118(ref) != 2) {
        return false;
    }
    if (self->version >= 0x2030100) {
        Unk60C5E4* data = FUN_0060c5e4(FUN_0060c718(ref));

        if (data == NULL) {
            return false;
        }

        u32 value = data->unk_0;

        out->unk_0 = ((value >> 8) & 0xFF) == 1;
        out->unk_4 = data->unk_4;
        out->unk_8 = data->unk_8;
    } else {
        Unk60C724* data = FUN_0060c724(ref);

        out->unk_0 = FUN_0060c6bc(data);
        out->unk_4 = FUN_0060c658(data);
        out->unk_8 = FUN_0060c638(data);
    }
    return true;
}
}
