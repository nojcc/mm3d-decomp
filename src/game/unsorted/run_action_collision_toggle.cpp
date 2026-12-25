/* armcc 5.04 b82. */
/* FUN_004a6c20 (0x4A6C20): runs its action, then turns its collision off while the play state's unk_10FF4 is set,
 * and on otherwise. Written from the game's code. */
#include "global.h"

struct Unk4A6C20;

typedef void (*Unk4A6C20ActionFunc)(struct Unk4A6C20* self, PlayState* play);

typedef struct Unk4A6C20 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ Unk4A6C20ActionFunc actionFunc;
} Unk4A6C20;

extern "C" {

#ifdef NON_MATCHING
// 6 words off: self and play are in each other's registers (r4 and r5).
void FUN_004a6c20(Actor* thisx, PlayState* play) {
    Unk4A6C20* self = (Unk4A6C20*)thisx;

    self->actionFunc(self, play);
    if (play->unk_10FF4 != 0) {
        FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
    } else {
        FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
    }
}
#endif
}
