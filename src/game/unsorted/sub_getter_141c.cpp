/* FUN_00182020 (0x182020): 1 for a NULL object, else the word at +0x18 of the member at +0x141C of the object at +4,
 * through the out pointer, and 0 (0x158D70 and 0x168BF0 call it). The game forms the member's address before the load.
 * No class here has a header. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk182020Sub {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ s32 unk_18;
};

typedef struct Unk182020Inner {
    /* 0x0000 */ char unk_0000[0x141C];
    /* 0x141C */ Unk182020Sub unk_141C;
} Unk182020Inner;

typedef struct Unk182020 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk182020Inner* unk_4;
} Unk182020;

#ifdef NON_MATCHING
// About 3 words off. It matches with the word read through a getter that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
extern "C" s32 FUN_00182020(Unk182020* self, s32* out) {
    if (self == NULL) {
        return 1;
    }
    *out = self->unk_4->unk_141C.unk_18;
    return 0;
}
#endif
