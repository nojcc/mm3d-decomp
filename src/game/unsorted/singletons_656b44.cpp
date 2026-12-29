/* armcc 5.04 b82 matched TU. */
/* Six getters, each of one object built on first use. Their guards are the six words from 0x656B44, and the game
 * reaches all of them from the first one, so they are one file's statics. Written from the game's code: no zeldaret
 * counterpart. No assert string names the file.
 * FUN_0010716c (0x10716C), which Game_Loop calls, steps the objects at 0x72768C and 0x727970 and frees the finished
 * files of the object at 0x72F7E0. */
#include "global.h"
#include "grezzo/class_00639da0.h"
#include "grezzo/class_0063a44c.h"
#include "grezzo/class_0063c104.h"
#include "unk_singletons_656b44.h"

extern "C" {

Unk63A44C* FUN_00175a88(void) {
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

Unk63A044* FUN_0011ece0(void) {
    static Unk63A044 sUnk63A044;

    return &sUnk63A044;
}

Unk727970* FUN_001882f8(void) {
    static Unk727970 sUnk727970;

    return &sUnk727970;
}

void FUN_0010716c(void) {
    FUN_001115f8(FUN_0011ece0());
    FUN_001114e0(FUN_001882f8());
    FUN_001162b4(&D_0072F7E0);
}
}
