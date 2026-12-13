/* armcc 5.04 b82. NON_MATCHING: see EnToto_SetupTalk_InitSoundCheck. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Toto/z_en_toto.c.
 * EnToto_SetupTalk_InitSoundCheck, in its own unit so the one-caller statics in the other units stay inlined.
 * `this` is `self`.
 * MM3D's: the message timer is the speak-data argument stored in place, the spotlight is actor 0x12F
 * (mm's ACTOR_DM_CHAR07) with the extra spawn argument 1, and the path has three points. */
#include "game/actors/En_Toto/z_en_toto.h"

extern "C" {

#ifdef NON_MATCHING
// 18 off, one short. GET_PLAYER is the add form; the game loads the player through the pool literal 0x20DC.
// The path pointer is base + (count - numPoints): &list[count] - numPoints dropped the count.
s32 EnToto_SetupTalk_InitSoundCheck(EnToto* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    u32 numPoints = 0;

    self->timer = self->speakData->arg;
    Player_SetCsActionWithHaltedActors(play, NULL, PLAYER_CSACTION_END);
    if (player->actor.world.pos.z > -310.0f) {
        if ((player->actor.world.pos.x > -150.0f) || (player->actor.world.pos.z > -172.0f)) {
            numPoints = ARRAY_COUNT(sPlayerOverrideInputPosList);
        } else if (player->actor.world.pos.z > -232.0f) {
            numPoints = ARRAY_COUNT(sPlayerOverrideInputPosList) - 1;
        } else {
            numPoints = ARRAY_COUNT(sPlayerOverrideInputPosList) - 2;
        }
    }
    Player_InitOverrideInput(play, &self->overrideInputEntry, numPoints,
                             sPlayerOverrideInputPosList + (ARRAY_COUNT(sPlayerOverrideInputPosList) - numPoints));
    self->spotlights = Actor_Spawn(&play->actorCtx, play, 0x12F, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0xF02, 1);
    return false;
}
#endif
}
