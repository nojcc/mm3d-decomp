/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zot/z_en_zot.c.
 * func_80B985EC, in its own unit so the one-caller statics in the other units stay inlined.
 * MM3D's: the item action is FUN_0046870c(play, 2), with no Message_GetState test. A picture that
 * has Lulu's head but not both arms queues notebook events 0xD2 and 0xD3 before the pictograph
 * is taken. QUEST_PICTOGRAPH is bit 25. The pictograph box item action is 0x13. */
#include "game/actors/En_Zot/z_en_zot.h"
#include "z3Dsnap.h"

#define QUEST_PICTOGRAPH 25
#define PLAYER_IA_PICTOGRAPH_BOX 0x13

extern "C" {

#ifdef NON_MATCHING
// 14 off, same length. The player is held in r5 where the game uses r4, and the cancel test compares
// against -1 again where the game reuses the flags from the subs.
void func_80B985EC(EnZot* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 itemAction;

    func_80B98348(self, play);
    itemAction = FUN_0046870c(play, 2);

    if (itemAction > PLAYER_IA_NONE) {
        Message_CloseTextbox(play);
        if ((itemAction == PLAYER_IA_PICTOGRAPH_BOX) && CHECK_QUEST_ITEM(QUEST_PICTOGRAPH) &&
            Snap_CheckFlag(PICTO_VALID_LULU_HEAD)) {
            if (Snap_CheckFlag(PICTO_VALID_LULU_RIGHT_ARM) && Snap_CheckFlag(PICTO_VALID_LULU_LEFT_ARM)) {
                player->actor.textId = 0x12AE;
            } else {
                player->actor.textId = 0x12AC;
                Message_BombersNotebookQueueEvent(play, 0xD2, -1);
                Message_BombersNotebookQueueEvent(play, 0xD3, player->actor.textId);
            }
            gCommonData.save.questItems &= ~gBitFlags[QUEST_PICTOGRAPH];
        } else {
            player->actor.textId = 0x12AB;
        }
        self->actionFunc = func_80B98728;
    } else if (itemAction <= PLAYER_IA_MINUS1) {
        Message_ContinueTextbox(play, 0x12AB);
        self->actionFunc = func_80B98728;
    }
}
#endif
}
