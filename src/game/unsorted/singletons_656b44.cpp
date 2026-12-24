/* armcc 5.04 b82 matched TU. */
/* Six getters, each of one object built on first use. Their guards are the six words from 0x656B44, and the game
 * reaches all of them from the first one, so they are one file's statics. Written from the game's code: no zeldaret
 * counterpart. No assert string names the file. */
#include "global.h"
#include "grezzo/class_00639da0.h"
#include "grezzo/class_0063a44c.h"
#include "unk_singletons_656b44.h"

extern "C" {

void* FUN_00175a88(void) {
    static Unk63A44C sUnk63A44C;

    return &sUnk63A44C;
}

void* FUN_001eea40(void) {
    static Unk639DA0 sUnk639DA0;

    return &sUnk639DA0;
}

void* FUN_0018bd54(void) {
    static Unk63A390 sUnk63A390;

    return &sUnk63A390;
}

void* FUN_00110220(void) {
    static Unk72765C sUnk72765C;

    return &sUnk72765C;
}

void* FUN_0011ece0(void) {
    static Unk63A044 sUnk63A044;

    return &sUnk63A044;
}

void* FUN_001882f8(void) {
    static Unk727970 sUnk727970;

    return &sUnk727970;
}
}
