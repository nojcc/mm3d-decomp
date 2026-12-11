/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Si/z_en_si.c: EnSi_DraggedByHookshot.
 * A unit of its own so EnSi_GiveToken stays inlined here and in z_en_si.cpp. The token, the fanfares and
 * Flags_SetTreasure are as in that file. */
#include "game/actors/En_Si/z_en_si.h"

extern "C" {

static void EnSi_GiveToken(EnSi* self, PlayState* play) {
    s32 chestFlag = ENSI_GET_CHEST_FLAG(&self->actor);

    if ((chestFlag < 0x20) && (chestFlag >= 0)) {
        FUN_004c6ea0(play, chestFlag);
    }
    Item_Give(play, ITEM_SKULL_TOKEN);
    if (Inventory_GetSkullTokenCount(play->sceneNum) >= SPIDER_HOUSE_TOKENS_REQUIRED) {
        Message_StartTextbox(play, 0xFC, NULL);
        Audio_PlayFanfare(0x1000022, 1);
    } else {
        Message_StartTextbox(play, 0x52, NULL);
        Audio_PlayFanfare(0x1000039, 1);
    }
}

void EnSi_DraggedByHookshot(EnSi* self, PlayState* play) {
    if (!CHECK_FLAG_ALL(self->actor.flags, ACTOR_FLAG_HOOKSHOT_ATTACHED)) {
        EnSi_GiveToken(self, play);
        Actor_Kill(&self->actor);
    }
}
}
