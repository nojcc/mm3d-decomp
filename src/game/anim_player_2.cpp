/* armcc 5.04 b82 matched TU. */
/* AnimPlayer's getters, in their own unit so they do not reschedule the methods already matched in
 * anim_player.cpp. No assert string names the file these come from, so the name is a placeholder.
 * Each is an 8-byte load of the field the vtable slot returns (docs/grezzo_classes.md). The names are
 * FUN_ because an 8-byte getter's shape is shared. */
#include "global.h"

uint8_t AnimPlayer::FUN_00610a44() {
    return group;
}

float AnimPlayer::FUN_00610a4c() {
    return frame;
}

char AnimPlayer::FUN_006109c4() {
    return done;
}

CmabResource* AnimPlayer::FUN_006109bc() {
    return anim;
}
