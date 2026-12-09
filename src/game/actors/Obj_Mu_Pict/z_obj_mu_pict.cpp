/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Mu_Pict/z_obj_mu_pict.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. func_80C06D90 is static
 * because MM3D inlines it; MM3D inlines func_80C06B5C into ObjMuPict_Init and keeps it out of line for
 * func_80C06CD8, which is in z_obj_mu_pict_2.cpp with func_80C06B70 and func_80C06C68.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/Obj_Mu_Pict/z_obj_mu_pict.h"

extern "C" {

static void func_80C06D90(ObjMuPict* self, PlayState* play);

void func_80C06B5C(ObjMuPict* self) {
    self->actionFunc = func_80C06B70;
}

#ifdef NON_MATCHING
// 9 words off: the game loads func_80C06B70's address into r0 before the focus copy and keeps self + 0x100 in r1 and
// the zero for unk148 in r2; armcc uses r0 for self + 0x100 and loads the address last.
void ObjMuPict_Init(Actor* thisx, PlayState* play) {
    ObjMuPict* self = (ObjMuPict*)thisx;

    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_75_20) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_STONE_TOWER_TEMPLE)) {
        Actor_Kill(&self->actor);
    }

    func_80C06D90(self, play);
    self->unk14A = OBJMUPICT_GET_F000(&self->actor);
    self->actor.attentionRangeType = ATTENTION_RANGE_6;
    CopyF32(&self->actor.focus.pos.x, &self->actor.world.pos.x);
    CopyF32(&self->actor.focus.pos.y, &self->actor.world.pos.y);
    CopyF32(&self->actor.focus.pos.z, &self->actor.world.pos.z);
    self->actor.focus.pos.y += 30.0f;
    self->unk148 = 0;
    func_80C06B5C(self);
}
#endif

static void func_80C06D90(ObjMuPict* self, PlayState* play) {
    Actor* actorPtr = play->actorCtx.actorLists[ACTORCAT_NPC].head;

    while (actorPtr != NULL) {
        if (actorPtr->id == ACTOR_EN_HGO) {
            self->actor.parent = actorPtr;
            return;
        }
        actorPtr = actorPtr->next;
    }
}
}
