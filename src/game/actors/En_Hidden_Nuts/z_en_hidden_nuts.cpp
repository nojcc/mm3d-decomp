/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hidden_Nuts/z_en_hidden_nuts.c.
 * `this` is `self`. func_80BDB7E8: CutsceneManager_Queue and CutsceneManager_IsNext take MM3D's second argument (1
 * and 0), and EffectSsHahen_SpawnBurst's last one is -1 (0x336AF0). func_80BDB8F4: the frame test is FUN_0022dc60
 * (its third argument 2/3), and func_80BDB930, static because MM3D inlines it, stores unk_228 before unk_21A
 * (0x334D04, 0x334D08), mm the other way round.
 * FUN_0049db5c is mm's EnHiddenNuts_Destroy; MM3D also frees the skeleton (FUN_001fd148, 0x49DB7C). */
#include "game/actors/En_Hidden_Nuts/z_en_hidden_nuts.h"

extern "C" {
void func_80BDB7E8(EnHiddenNuts* self, PlayState* play) {
    Vec3f sp3C;

    if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(self->csId, 1);
        return;
    }

    if (!CutsceneManager_IsNext(self->csId, 0)) {
        CutsceneManager_Queue(self->csId, 1);
        return;
    }

    CutsceneManager_StartWithPlayerCs(self->csId, &self->actor);
    self->unk_228 = -1200.0f;

    Math_Vec3f_Copy(&sp3C, &self->actor.world.pos);
    sp3C.y = self->actor.floorHeight + 30.0f;

    EffectSsHahen_SpawnBurst(play, &sp3C, 4.0f, 0, 10, 3, 15, HAHEN_OBJECT_DEFAULT, 10, -1);

    Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_UP);
    FUN_002f71f4(self, ENHIDDENNUTS_ANIM_7);
    self->actionFunc = func_80BDB8F4;
}

static void func_80BDB930(EnHiddenNuts* self) {
    FUN_002f71f4(self, ENHIDDENNUTS_ANIM_3);
    self->unk_228 = 500.0f;
    self->unk_21A = 3;
    self->actionFunc = func_80BDB978;
}

void func_80BDB8F4(EnHiddenNuts* self, PlayState* play) {
    if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
        func_80BDB930(self);
    }
}

void FUN_0049db5c(Actor* thisx, PlayState* play) {
    EnHiddenNuts* self = (EnHiddenNuts*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
