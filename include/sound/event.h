// The light event that the sound library's objects hold (OsLightEvent in include/z3Dgfx.h), set up when it is made.
#ifndef MM3D_SOUND_EVENT_H
#define MM3D_SOUND_EVENT_H

#include "global.h"

struct SoundEvent : OsLightEvent {
    SoundEvent(bool isManual) {
        state = 0;
        lock = 0;
        FUN_0017a7f8(this, isManual);
    }
};

#endif
