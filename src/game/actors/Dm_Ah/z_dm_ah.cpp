/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Ah/z_dm_ah.c.
 * `this` is `self`. DmAh_ChangeAnim and DmAh_FindAnjuActor are static: MM3D inlines them. MM3D's DmAh_Init builds
 * the skeleton from the object's archive (Actor_GetObjectZARInfo, ZARInfo_GetCMBByIndex and FUN_004c3b88, with no
 * animation, -1) where mm calls SkelAnime_InitFlex, then sets up the face animations at 0x950. sAnimationInfo is not
 * from C yet (sDmAhAnimationInfo, an extern); mm's DoNothing and HandleCutscene are FUN_0051a454 and FUN_0051a588. */
#include "game/actors/Dm_Ah/z_dm_ah.h"

extern "C" {

typedef enum {
    /* -1 */ DMAH_ANIM_NONE = -1,
    /*  0 */ DMAH_ANIM_0,
    /*  1 */ DMAH_ANIM_1,
    /*  2 */ DMAH_ANIM_MAX
} DmAhAnimation;

static s32 DmAh_ChangeAnim(DmAh* self, s32 animIndex) {
    s32 didAnimChange = false;

    if (self->animIndex != animIndex) {
        self->animIndex = animIndex;
        didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sDmAhAnimationInfo, animIndex);
    }
    return didAnimChange;
}

static Actor* DmAh_FindAnjuActor(PlayState* play) {
    Actor* actorIter = NULL;

    while (true) {
        actorIter = SubS_FindActor(play, actorIter, ACTORCAT_NPC, ACTOR_DM_AN);

        if ((actorIter == NULL) || (actorIter->update != NULL)) {
            break;
        }

        if (actorIter->next == NULL) {
            actorIter = NULL;
            break;
        }

        actorIter = actorIter->next;
    }

    return actorIter;
}

#ifdef NON_MATCHING
// 4 words off: in the inlined Object_GetLoadedEntry the game builds the slot offset in r0 with 43 in r2 and loads the
// table literal first; armcc uses r1 for both and loads the literal after.
void DmAh_Init(Actor* thisx, PlayState* play) {
    DmAh* self = (DmAh*)thisx;
    ZARInfo* zarInfo;

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 20.0f);
    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)-1, self->jointTable, self->morphTable, OBJECT_AH_LIMB_MAX);
    SkelAnime_SetFaceAnimations(self->faceAnims, &self->skelAnime, 0, 1, -1);
    self->animIndex = DMAH_ANIM_NONE;
    DmAh_ChangeAnim(self, DMAH_ANIM_0);
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    Actor_SetScale(&self->actor, 0.01f);
    self->unk_92C |= 1;
    if ((play->sceneNum == SCENE_YADOYA) && (play->curSpawn == 4)) {
        self->unk_930 = DmAh_FindAnjuActor(play);
        DmAh_ChangeAnim(self, DMAH_ANIM_1);
        self->actionFunc = FUN_0051a454;
    } else {
        self->actionFunc = FUN_0051a588;
    }
}
#endif
}
