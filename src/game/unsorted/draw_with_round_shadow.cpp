/* armcc 5.04 b82 matched TU. */
/* FUN_004e1528 (0x4E1528): draws with its draw function and gives it a round shadow, except outside a cutscene state
 * while its flag is clear, when it has no shadow and is not drawn. Written from the game's code. */
#include "game/actors/Boss_02/z_boss_02.h"

struct Unk4E1528;

typedef struct Unk4E1528 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ void (*drawFunc)(struct Unk4E1528* self, PlayState* play);
    /* 0x258 */ char unk_258[0x4];
    /* 0x25C */ u8 unk_25C;
} Unk4E1528;

extern "C" {

void FUN_004e1528(Actor* thisx, PlayState* play) {
    Unk4E1528* self = (Unk4E1528*)thisx;

    if (play->sTwinmoldBattleHandler->giantsMaskCsState != 0 || (FUN_0023d63c(play) != 0 && FUN_0023d63c(play) != 3)) {
        if (!self->unk_25C) {
            thisx->shape.shadowDraw = NULL;
            return;
        }
    }
    thisx->shape.shadowDraw = ActorShadow_DrawCircle;
    self->drawFunc(self, play);
}
}
