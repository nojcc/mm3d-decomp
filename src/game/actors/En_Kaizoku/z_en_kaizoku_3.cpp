/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.c.
 * EnKaizoku_DodgeRanged in its own unit: the matched callers in z_en_kaizoku.cpp call it out of line. */
#include "game/actors/En_Kaizoku/z_en_kaizoku.h"

extern "C" {

#ifdef NON_MATCHING
// Same size, 6 off. The actor id stays in r3 and the player base in r2; the game keeps the id in r2.
s32 EnKaizoku_DodgeRanged(EnKaizoku* self, PlayState* play) {
    Actor* itemAction;
    Player* player = GET_PLAYER(play);
    s16 prevAction = self->action;

    for (itemAction = play->actorCtx.actorLists[ACTORCAT_ITEMACTION].head; itemAction != NULL;
         itemAction = itemAction->next) {
        if (((itemAction->id != ACTOR_ARMS_HOOK) && (itemAction->id != ACTOR_EN_ARROW)) || (player->unk_D57 == 0)) {
            continue;
        }
        if (((itemAction->id != ACTOR_ARMS_HOOK) || (self->action != KAIZOKU_ACTION_STUNNED)) &&
            (self->action != KAIZOKU_ACTION_JUMP)) {
            EnKaizoku_SetupJump(self);
        }
        break;
    }
    if (prevAction != self->action) {
        return true;
    } else {
        return false;
    }
}
#endif
}
