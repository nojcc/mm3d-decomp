/* armcc 5.04 b82 matched TU. */
/* Four getters of one load each: the game has no copies of them, as armlink's --inline put the loads at the calls and
 * --remove then dropped them (symbols/removed.csv). They are in a file of their own so that armcc calls them. No
 * assert string names the file, so the name is a placeholder. No zeldaret counterpart. */
#include "grezzo/class_0063a7fc.h"

extern "C" uint16_t TouchInput_GetHeld(const TouchInput* self) {
    return self->held;
}

extern "C" uint16_t TouchInput_GetPressed(const TouchInput* self) {
    return self->pressed;
}

extern "C" uint16_t TouchInput_GetReleased(const TouchInput* self) {
    return self->released;
}

s8 ItemScreen::GetUnk9D() const {
    return unk_9D;
}
