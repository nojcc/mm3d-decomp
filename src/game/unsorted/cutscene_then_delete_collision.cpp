/* armcc 5.04 b82 matched TU. */
/* FUN_003eb540 (0x3EB540): starts the third additional cutscene, removes its collision and starts FUN_00382138, or
 * queues it. Written from the game's code. */
#include "global.h"

typedef void (*Unk3EB540ActionFunc)(struct Unk3EB540* self, PlayState* play);

typedef struct Unk3EB540 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x984];
    /* 0xB90 */ Unk3EB540ActionFunc actionFunc;
    /* 0xB94 */ char unk_B94[0x267];
    /* 0xDFB */ u8 unk_DFB;
} Unk3EB540;

extern "C" {

void FUN_003eb540(Actor* thisx, PlayState* play2) {
    Unk3EB540* self = (Unk3EB540*)thisx;
    PlayState* play = play2;
    s16 csId = self->dyna.actor.csId;
    s16 additionalCsId =
        CutsceneManager_GetAdditionalCsId(CutsceneManager_GetAdditionalCsId(CutsceneManager_GetAdditionalCsId(csId)));

    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(138, 0x40))) {
        csId = additionalCsId;
        self->unk_DFB = 1;
    }
    if (CutsceneManager_IsNext(csId, 0)) {
        CutsceneManager_Start(csId, &self->dyna.actor);
        SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(53, 0x20));
        SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(138, 0x40));
        DynaPoly_DeleteBgActor(play2, &play->colCtx.dyna, self->dyna.bgId);
        self->actionFunc = FUN_00382138;
    } else {
        CutsceneManager_Queue(csId, 1);
    }
}
}
