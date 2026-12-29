// A link to the sound of a sequence player's handle, for as long as it is in scope (FUN_001b4e50 ends it).
#ifndef MM3D_UNK_1B38E8_H
#define MM3D_UNK_1B38E8_H

#include "sound/player.h"
#include "z3Daudio.h"
#include "unk_146004.h"

extern "C" void FUN_001d09bc(struct Unk17C7AC* sound, u32 mask, s32 frames,
                             f32 volume); // 0x1D09BC: fades the channels in mask

struct Unk1B38E8Link {
    Unk1B38E8Link(SeqPlayerHandle* handle); // 0x1B4E8C
    ~Unk1B38E8Link() {
        FUN_001b4e50(this);
    }
    bool GetInfo(Unk1CDC6C* info) {
        return object != NULL ? FUN_001c677c(object, info) != 0 : false;
    }
    // The functions they call, while it is linked.
    void Fade(f32 volume, s32 frames) {
        if (object != NULL) {
            FUN_00193ee8(object, volume, frames);
        }
    }
    void FUN_001d09bc(u32 mask, f32 volume, s32 frames) {
        if (object != NULL) {
            ::FUN_001d09bc(object, mask, frames, volume);
        }
    }
    struct Unk17C7AC* object;
};

extern "C" s32 FUN_00180404(struct Unk17C7AC* self);

#endif
