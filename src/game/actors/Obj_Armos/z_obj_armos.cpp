/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Armos/z_obj_armos.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the mesh is
 * FUN_00334434(actor, play, 1) where mm's is object_am_Colheader_005CF8; a second model from gameplay_keep
 * (FUN_00203a30, model 106) is kept at 0x4A0; the skeleton comes from the object's archive
 * (Actor_GetObjectZARInfo, ZARInfo_GetCMBByIndex(zarInfo, 1, 1) and FUN_0046bf14) where mm calls SkelAnime_Init,
 * and the animation's last frame and Animation_Change are FUN_00240c08 and FUN_0046bf8c by index, after it (mm
 * reads the last frame first). func_809A54B4 and func_809A57D8 are static (MM3D inlines them); func_809A54B4 clears
 * unk_266 with one memset (armcc's __ARM_common_memclr4_8) where mm zeroes [1], [2], [3] and [0] in turn. FUN_002849cc
 * is as mm's func_809A57F4 (its candidate name).
 */
#include "game/actors/Obj_Armos/z_obj_armos.h"

extern "C" {

static void func_809A54B4(ObjArmos* self) {
    self->actionFunc = func_809A54E0;
    self->updBgCheckInfoFlags = UPDBGCHECKINFO_FLAG_4;
    memset(self->unk_266, 0, sizeof(self->unk_266));
}

static void func_809A57D8(ObjArmos* self) {
    self->actionFunc = FUN_002849cc;
    self->updBgCheckInfoFlags = UPDBGCHECKINFO_FLAG_4;
}

#ifdef NON_MATCHING
// 34 words off. It matches with thisx and self mixed, which is steering (CONTRIBUTING section 6).
void ObjArmos_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    ObjArmos* self = (ObjArmos*)thisx;
    s32 sp44 = OBJARMOS_GET_ROTZ_7(&self->dyna.actor);
    s32 sp40 = OBJARMOS_GET_ROTX_F(&self->dyna.actor);
    f32 endFrame;
    ZARInfo* zarInfo;

    Actor_ProcessInitChain(&self->dyna.actor, sObjArmosInitChain);

    self->dyna.actor.home.rot.y = self->dyna.actor.world.rot.x = self->dyna.actor.world.rot.y =
        self->dyna.actor.world.rot.z = self->dyna.actor.shape.rot.x = self->dyna.actor.shape.rot.z = 0;

    DynaPolyActor_Init(&self->dyna, 0);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 1));
    self->model = FUN_00203a30(&self->dyna.actor, play, GAMEPLAY_KEEP, 106, 1);

    zarInfo = Actor_GetObjectZARInfo(&self->dyna.actor, play);
    FUN_0046bf14(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 1, 1), self->dyna.actor.unk_17C,
                 OBJECT_AM_ANIM_PUSHED_BACK, self->jointTable, self->morphTable, OBJECT_AM_LIMB_MAX);
    endFrame = FUN_00240c08(&self->skelAnime, OBJECT_AM_ANIM_PUSHED_BACK);
    FUN_0046bf8c(&self->skelAnime, OBJECT_AM_ANIM_PUSHED_BACK, 0.0f, endFrame, endFrame, ANIMMODE_ONCE, 0.0f);

    if (sp40 == 0) {
        func_809A57D8(self);
    } else if (Flags_GetSwitch(play, OBJARMOS_GET_SWITCH_FLAG(&self->dyna.actor))) {
        if (sp44 == OBJARMOS_ROT_7_0) {
            self->dyna.actor.world.pos.x = self->dyna.actor.home.pos.x + (sp40 * 60);
            func_809A57D8(self);
        } else if (sp44 == OBJARMOS_ROT_7_1) {
            self->dyna.actor.world.pos.x = self->dyna.actor.home.pos.x - (sp40 * 60);
            func_809A57D8(self);
        } else if (sp44 == OBJARMOS_ROT_7_2) {
            self->dyna.actor.world.pos.z = self->dyna.actor.home.pos.z + (sp40 * 60);
            func_809A57D8(self);
        } else if (sp44 == OBJARMOS_ROT_7_3) {
            self->dyna.actor.world.pos.z = self->dyna.actor.home.pos.z - (sp40 * 60);
            func_809A57D8(self);
        } else {
            func_809A54B4(self);
        }
    } else {
        func_809A54B4(self);
    }
}
#endif

void FUN_002849cc(ObjArmos* self, PlayState* play) {
    if (fabsf(self->dyna.pushForce) > 0.1f) {
        GET_PLAYER(play)->stateFlags2 &= ~PLAYER_STATE2_10;
        self->dyna.pushForce = 0.0f;
    }
}
}
