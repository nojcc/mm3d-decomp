/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ossan/z_en_ossan.c.
 * EnOssan_InitShop, with EnOssan_GetCutscenes and EnOssan_SpawnShopItems inlined. `this` is `self`. MM3D's:
 *   - the prompts' colours and places on the screen are its own (0x246820 to 0x2468DC), and the cursor's depth is 0.1
 *     (0x246814);
 *   - the cursor's place is stored after cursorIndex (0x246810 to 0x246824), and the two tweens before the two states
 *     (0x2468CC to 0x2468E8), where mm has them the other way around;
 *   - it ends with a call to FUN_004de8b4 (0x2469F8). cursorPos has a z, and
 * its three parts are set in order (0x246818 to 0x246824). */
#include "game/actors/En_Ossan/z_en_ossan.h"

extern "C" {

#ifdef NON_MATCHING
// About 7 words off.
static void EnOssan_SetupAction(EnOssan* self, EnOssanActionFunc action) {
    self->actionFunc = action;
}

static void EnOssan_GetCutscenes(EnOssan* self, PlayState* play) {
    self->lookToShopkeeperCsId = self->actor.csId;
    self->lookToLeftShelfCsId = CutsceneManager_GetAdditionalCsId(self->lookToShopkeeperCsId);
    self->lookToRightShelfCsId = CutsceneManager_GetAdditionalCsId(self->lookToLeftShelfCsId);
    self->lookToShopKeeperFromShelfCsId = CutsceneManager_GetAdditionalCsId(self->lookToRightShelfCsId);
}

static void EnOssan_SpawnShopItems(EnOssan* self, PlayState* play, EnOssanShopItem* shop) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(self->items); i++, shop++) {
        if (shop->shopItemId < 0) {
            self->items[i] = NULL;
        } else {
            self->items[i] = (EnGirlA*)Actor_Spawn(&play->actorCtx, play, ACTOR_EN_GIRLA, shop->spawnPos.x,
                                                   shop->spawnPos.y, shop->spawnPos.z, 0, 0, 0, shop->shopItemId, 1);
        }
    }
}

void EnOssan_InitShop(EnOssan* self, PlayState* play) {
    EnOssanShopItem* shopItems;

    if (Object_IsLoaded(&play->objectCtx, self->objectSlot)) {
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        self->actor.objectSlot = self->objectSlot;
        Actor_SetObjectDependency(play, &self->actor);
        shopItems = D_0067F868[self->actor.params];
        ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 20.0f);
        D_0067F860[self->actor.params](self, play);
        self->textId = D_00624DF6[self->actor.params];
        EnOssan_GetCutscenes(self, play);

        self->cutsceneState = ENOSSAN_CUTSCENESTATE_STOPPED;
        self->csId = self->lookToShopkeeperCsId;
        self->actor.colChkInfo.mass = MASS_IMMOVABLE;
        self->actor.colChkInfo.cylRadius = 50;
        self->stickAccumX = self->stickAccumY = 0;

        self->cursorIndex = 0;
        self->cursorPos.x = 100.0f;
        self->cursorPos.y = 100.0f;
        self->cursorPos.z = 0.1f;
        self->cursorColor.r = 0;
        self->cursorColor.g = 80;
        self->cursorColor.b = 255;
        self->cursorColor.a = 255;
        self->cursorAnimTween = 0.0f;
        self->cursorAnimState = 0;
        self->drawCursor = 0;

        self->stickLeftPrompt.stickColor.r = 255;
        self->stickLeftPrompt.stickColor.g = 255;
        self->stickLeftPrompt.stickColor.b = 255;
        self->stickLeftPrompt.stickColor.a = 180;
        self->stickLeftPrompt.stickTexX = 32.0f;
        self->stickLeftPrompt.stickTexY = 96.0f;
        self->stickLeftPrompt.arrowColor.r = 255;
        self->stickLeftPrompt.arrowColor.g = 0;
        self->stickLeftPrompt.arrowColor.b = 0;
        self->stickLeftPrompt.arrowColor.a = 180;
        self->stickLeftPrompt.arrowTexX = 12.0f;
        self->stickLeftPrompt.arrowTexY = 96.0f;
        self->stickLeftPrompt.texZ = 1.0f;
        self->stickLeftPrompt.isEnabled = false;

        self->stickRightPrompt.stickColor.r = 255;
        self->stickRightPrompt.stickColor.g = 255;
        self->stickRightPrompt.stickColor.b = 255;
        self->stickRightPrompt.stickColor.a = 180;
        self->stickRightPrompt.stickTexX = 368.0f;
        self->stickRightPrompt.stickTexY = 96.0f;
        self->stickRightPrompt.arrowColor.r = 255;
        self->stickRightPrompt.arrowColor.g = 0;
        self->stickRightPrompt.arrowColor.b = 0;
        self->stickRightPrompt.arrowColor.a = 180;
        self->stickRightPrompt.arrowTexX = 388.0f;
        self->stickRightPrompt.arrowTexY = 96.0f;
        self->stickRightPrompt.texZ = 1.0f;
        self->stickRightPrompt.isEnabled = false;

        self->arrowAnimTween = 0.0f;
        self->stickAnimTween = 0.0f;
        self->arrowAnimState = 0;
        self->stickAnimState = 0;
        self->shopItemSelectedTween = 0.0f;

        Actor_SetScale(&self->actor, D_0067F858[self->actor.params]);
        self->animIndex = 1;
        SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnOssanAnimationInfoList[self->actor.params], 1);
        EnOssan_SpawnShopItems(self, play, shopItems);
        self->blinkTimer = 20;
        self->eyeTexIndex = 0;
        self->blinkFunc = EnOssan_WaitForBlink;
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        EnOssan_SetupAction(self, EnOssan_Idle);
        FUN_004de8b4(&self->actor, play, self->unk_D04, self->unk_D14, self->unk_D18);
    }
}
#endif
}
