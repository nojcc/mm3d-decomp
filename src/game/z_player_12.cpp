/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * FUN_002268f0 is probably mm's Player_SetupTalk, with Player_SetAction_PreserveMoveFlags inlined (static here). `this`
 * is `self`. MM3D's: it doesn't call Message_StartTextbox (0x226938), and the action is FUN_0022a97c (0x22693C). */
#include "z3Dplayer.h"
#include "global.h"

extern "C" {
#ifdef NON_MATCHING
// 7 off, the same length: r6 and r7 are exchanged between the 0 and the saved flags. A u8 local, where mm has an s32,
// gives the game's registers and has no other reason. mm's Player_SetAction_PreserveMoveFlags.
static inline void Player_SetAction_PreserveMoveFlags(PlayState* play, Player* self, void* actionFunc, s32 arg3) {
    SkelAnimeUnk3C& anim = self->skelAnime.unk_3C;
    s32 savedMovementFlags = anim.unk_22;

    anim.unk_22 = 0;
    FUN_001d2ec8(play, self, actionFunc, arg3);
    anim.unk_22 = savedMovementFlags;
}

void FUN_002268f0(PlayState* play, Player* self) {
    Player_SetAction_PreserveMoveFlags(play, self, (void*)FUN_0022a97c, 0);
    self->exchangeItemAction = PLAYER_IA_NONE;
    self->stateFlags1 |= (PLAYER_STATE1_TALKING | PLAYER_STATE1_20000000);
    self->focusActor = self->talkActor;
}
#endif
}
