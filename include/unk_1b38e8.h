// A link to the sound of a sequence player's handle, for as long as it is in scope (FUN_001b4e50 ends it).
#ifndef MM3D_UNK_1B38E8_H
#define MM3D_UNK_1B38E8_H

#include "sound/player.h"
#include "unk_146004.h"

struct Unk1B38E8Link {
    Unk1B38E8Link(u32* handle); // 0x1B4E8C
    ~Unk1B38E8Link() {
        FUN_001b4e50(this);
    }
    bool GetInfo(Unk1CDC6C* info) {
        return object != NULL ? FUN_001c677c(object, info) != 0 : false;
    }
    struct Unk180404* object;
};

extern "C" s32 FUN_00180404(struct Unk180404* self);

#endif
