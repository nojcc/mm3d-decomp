/* armcc 5.04 b82. */
/* FUN_004a8598 (0x4A8598): changes the light on a floor of its own kind, runs its action and updates its collider.
 * Written from the game's code. */
#include "global.h"

struct Unk4A8598;
typedef void (*Unk4A8598ActionFunc)(struct Unk4A8598* self, PlayState* play);

typedef struct Unk4A8598 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4B0];
    /* 0x6A8 */ ColliderCylinder collider;
    /* 0x700 */ char unk_700[0x6];
    /* 0x706 */ u16 unk_706;
    /* 0x708 */ char unk_708[0x8];
    /* 0x710 */ Unk4A8598ActionFunc actionFunc;
} Unk4A8598;

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game saves play to r5 one instruction later, after loading floorBgId.
void FUN_004a8598(Actor* thisx, PlayState* play) {
    Unk4A8598* self = (Unk4A8598*)thisx;

    if (thisx->floorBgId == 50) {
        if (thisx->floorPoly != NULL) {
            if (self->unk_706 & 1) {
                Environment_ChangeLightSetting(play, FUN_00220b3c(&play->colCtx, thisx->floorPoly, thisx->floorBgId));
            }
        }
    }
    self->actionFunc(self, play);
    if (!(thisx->params & 0x8000)) {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}
#endif
}
