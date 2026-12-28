/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Jg_Gakki/z_obj_jg_gakki.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the skeleton comes
 * from the object's archive (FUN_0046bf14), and the last frame is read from it after (FUN_00240c08).
 * FUN_004663f8 is mm's ObjJgGakki_Destroy by the destroy slot of the actor's profile (0x68B16C); MM3D's also frees
 * the skeleton. */
#include "game/actors/Obj_Jg_Gakki/z_obj_jg_gakki.h"

extern "C" {

#ifdef NON_MATCHING
// 14 words off: the game holds play in r4 and the actor in r5; here they are the other way round.
void ObjJgGakki_Init(Actor* thisx, PlayState* play) {
    ObjJgGakki* self = (ObjJgGakki*)thisx;
    ZARInfo* zarInfo;
    f32 endFrame;

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 24.0f);
    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_0046bf14(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 1, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)-1, NULL, NULL, 0);
    endFrame = FUN_00240c08(&self->skelAnime, OBJ_JG_GAKKI_ANIM_TAKE_OUT);

    if (((play->sceneNum == SCENE_SPOT00) && (gCommonData.sceneLayer == 7)) && (play->csCtx.scriptIndex == 0)) {
        FUN_0046bf8c(&self->skelAnime, OBJ_JG_GAKKI_ANIM_TAKE_OUT, 1.0f, endFrame, endFrame, ANIMMODE_ONCE, 0.0f);
    } else if ((play->sceneNum == SCENE_17SETUGEN) || (play->sceneNum == SCENE_10YUKIYAMANOMURA)) {
        FUN_0046bf8c(&self->skelAnime, OBJ_JG_GAKKI_ANIM_TAKE_OUT, 1.0f, 0.0f, endFrame, ANIMMODE_ONCE, 0.0f);
    } else {
        Actor_Kill(&self->actor);
    }
    Actor_SetScale(&self->actor, 0.01f);
}
#endif

// 0x4A9428, mm's ObjJgGakki_Update by the update slot of the actor's profile (0x68B16C); the body is mm's.
void FUN_004a9428(Actor* thisx, PlayState* play) {
    ObjJgGakki* self = (ObjJgGakki*)thisx;

    SkelAnime_Update(&self->skelAnime);
}

void FUN_004663f8(Actor* thisx, PlayState* play) {
    ObjJgGakki* self = (ObjJgGakki*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
