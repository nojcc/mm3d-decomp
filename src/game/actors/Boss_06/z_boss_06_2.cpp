/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_06/z_boss_06.c.
 * Boss06_Init. `this` is `self`. MM3D's: a second position for each curtain (0x660064); the curtain is a model, where
 * mm copies its texture, with material animations 1, 0 and 2; a limb callback on the second model
 * (z_boss_06.cpp(432)); and sixteen more models. */
#include <new>
#include "game/actors/Boss_06/z_boss_06.h"
#include "grezzo/class_0063a554.h"
#include "source_locations.h"
#include "z3Dregs.h"
#include "z3Dsave.h"

#define EVENTINF_57 0x57 // mm's EVENTINF_INTRO_CS_WATCHED_IGOS_DU_IKANA

extern "C" {

#ifdef NON_MATCHING
// About 66 words off.
void Boss06_Init(Actor* thisx, PlayState* play) {
    Boss06* self = (Boss06*)thisx;
    ZARInfo* zarInfo;
    s32 i;

    self->actor.colChkInfo.damageTable = &D_0065FFF4;

    if ((KREG(64) != 0) || CHECK_EVENTINF(EVENTINF_57)) {
        self->actionFunc = FUN_0037b01c;
    } else {
        self->actionFunc = FUN_0030499c;
    }

    Actor_SetScale(&self->actor, 0.1f);
    self->actor.world.pos = D_0066004C[ENBOSS06_GET_PARAMS(&self->actor)];
    self->unk_308 = D_00660064[ENBOSS06_GET_PARAMS(&self->actor)];
    self->actor.shape.rot.y = -0x8000;
    Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &D_00660014);

    zarInfo = FUN_001f4fec(&self->actor, play, &self->unk_2F8, 5, NULL);
    FUN_001f4fec(&self->actor, play, &self->unk_2FC, 3, NULL);
    FUN_001f4fec(&self->actor, play, &self->unk_300, 4, NULL);

    self->unk_2F4 = FUN_0020b054(FUN_001f1398(), play, 4, 5, self->actor.id, 1);
    self->unk_2F8->materialAnim->SetAnim(FUN_001f269c(zarInfo, 1));
    self->unk_2F8->materialAnim->SetLoop(0);
    self->unk_2F8->materialAnim->SetSpeed(0.0f);

    self->limbCallback = new (FUN_001df978(D_0072F7F0, sizeof(Unk63A554), LOC_z_boss_06_cpp_432)) Unk63A554();
    self->limbCallback->actor = &self->actor;
    FUN_0020af54(self->unk_2FC, self->limbCallback);
    self->unk_2FC->materialAnim->SetAnim(FUN_001f269c(zarInfo, 0));
    self->unk_2FC->materialAnim->SetLoop(1);

    FUN_0050d254(&self->actor, play, ARRAY_COUNT(self->models), (void**)self->models, 6, 1);
    CmabResource* anim = FUN_001f269c(zarInfo, 2);

    for (i = 0; i < ARRAY_COUNT(self->models); i++) {
        self->models[i]->materialAnim->SetAnim(anim);
        self->models[i]->materialAnim->SetLoop(1);
        self->models[i]->materialAnim->SetSpeed(1.0f);
    }

    D_006886B8 = 0.0f;
    D_006886BC = 0.0f;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
}
#endif
}
