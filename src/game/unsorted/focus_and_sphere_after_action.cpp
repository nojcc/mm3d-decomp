/* armcc 5.04 b82 matched TU. */
/* FUN_00367c24 (0x367C24): runs its action, places its collider at the actor and sets it. Written from the game's code.
 */
#include "global.h"

struct Unk367C24;
typedef void (*Unk367C24ActionFunc)(struct Unk367C24* self, PlayState* play);

typedef struct Unk367C24 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk367C24ActionFunc actionFunc;
    /* 0x1FC */ char* unk_1FC;
    /* 0x200 */ char unk_200[0x48];
    /* 0x248 */ f32 unk_248;
    /* 0x24C */ Vec3f unk_24C;
    /* 0x258 */ f32 unk_258;
    /* 0x25C */ f32 unk_25C;
} Unk367C24;

extern "C" {

void FUN_00367c24(Actor* thisx, PlayState* play) {
    Unk367C24* self = (Unk367C24*)thisx;

    self->actionFunc(self, play);
    CopyF32(&self->unk_24C.x, &thisx->world.pos.x);
    CopyF32(&self->unk_24C.y, &thisx->world.pos.y);
    CopyF32(&self->unk_24C.z, &thisx->world.pos.z);
    self->unk_258 = self->unk_248 * self->unk_25C;
    if (thisx->colChkInfo.health != 0) {
        CollisionCheck_SetAC(play, &play->colChkCtx, (Collider*)&self->unk_1FC);
    }
    FUN_002130a4(play, &play->colChkCtx, (Collider*)&self->unk_1FC);
    Actor_SetFocus(thisx, 0.0f);
}
}
