/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Si/z_en_si.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the token turns by
 * 0x25F a frame (mm's 0x38E; 20 fps to 30 fps), and Audio_PlayFanfare takes MM3D's sequence ids and a second
 * argument: (0x1000022, 1) where mm plays NA_BGM_GET_ITEM | 0x900, (0x1000039, 1) for NA_BGM_GET_SMALL_ITEM.
 * Flags_SetTreasure is FUN_004c6ea0. EnSi_GiveToken is static: MM3D inlines it. EnSi_Init's damage table
 * is the bytes after sEnSiColChkInfoInit, and it stores FUN_00504ce8(actor.unk_17C, play, 0x56, 0) and the
 * same call with 1. */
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

void EnSi_Wait(EnSi* self, PlayState* play) {
    if (CHECK_FLAG_ALL(self->actor.flags, ACTOR_FLAG_HOOKSHOT_ATTACHED)) {
        self->actionFunc = EnSi_DraggedByHookshot;
    } else if (self->collider.base.ocFlags2 & OC2_HIT_PLAYER) {
        EnSi_GiveToken(self, play);
        Actor_Kill(&self->actor);
        return;
    }
    self->actor.shape.rot.y += 0x25F;
}

void EnSi_Init(Actor* thisx, PlayState* play) {
    EnSi* self = (EnSi*)thisx;

    Collider_InitSphere(play, &self->collider);
    Collider_SetSphere(play, &self->collider, &self->actor, &sEnSiSphereInit);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, (DamageTable*)(&sEnSiColChkInfoInit + 1), &sEnSiColChkInfoInit);
    Actor_SetScale(&self->actor, 0.25f);
    self->actionFunc = EnSi_Wait;
    self->unk_264 = FUN_00504ce8(self->actor.unk_17C, play, 0x56, 0);
    self->unk_268 = FUN_00504ce8(self->actor.unk_17C, play, 0x56, 1);
}
}
