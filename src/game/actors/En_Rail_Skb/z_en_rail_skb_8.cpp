/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rail_Skb/z_en_rail_skb.c.
 * FUN_00481db4 (0x481DB4), mm's func_80B718C4, with func_80B70D24, func_80B70B04, func_80B70AB4 and func_80B71910
 * inlined. `this` is `self`. MM3D's: func_80B70AB4 tests the difference of the two products against 0
 * (0x481E64 to 0x481E6C) where mm compares them. */
#include "game/actors/En_Rail_Skb/z_en_rail_skb.h"
#include "game/actors/Obj_Hakaisi/z_obj_hakaisi.h"

extern "C" {

#ifdef NON_MATCHING
// About 51 words off.
static s32 func_80B70AB4(Vec2f arg0, Vec2f arg1) {
    s32 phi_v1;

    if ((arg0.x * arg1.z - arg1.x * arg0.z) > 0.0f) {
        phi_v1 = 1;
    } else {
        phi_v1 = -1;
    }
    return phi_v1;
}

static s32 func_80B70B04(EnRailSkb* self, Vec3f pos) {
    s32 temp_s3;
    Vec2f sp60;
    Vec2f sp58;
    s32 ret = true;
    s32 i = 0;
    s32 j;

    sp60.x = self->pathPoints[0].z - pos.z;
    sp60.z = self->pathPoints[0].x - pos.x;
    sp58.x = self->pathPoints[1].z - pos.z;
    sp58.z = self->pathPoints[1].x - pos.x;
    j = 1;
    temp_s3 = func_80B70AB4(sp60, sp58);

    while (j != 0) {
        i++;

        if (j < (self->unk_2E8 - 1)) {
            j++;
        } else {
            j = 0;
        }

        sp60.x = self->pathPoints[i].z - pos.z;
        sp60.z = self->pathPoints[i].x - pos.x;
        sp58.x = self->pathPoints[j].z - pos.z;
        sp58.z = self->pathPoints[j].x - pos.x;

        if (func_80B70AB4(sp60, sp58) != temp_s3) {
            ret = false;
            break;
        }
    }

    return ret;
}

static void func_80B70D24(EnRailSkb* self, PlayState* play) {
    Actor* actor = play->actorCtx.actorLists[ACTORCAT_PROP].head;

    while (actor != NULL) {
        if ((actor->id == ACTOR_OBJ_HAKAISI) && func_80B70B04(self, actor->world.pos)) {
            if (Flags_GetSwitch(play, (actor->params & 0xFF00) >> 8)) {
                Actor_Kill(&self->actor);
                return;
            }
            self->unk_22C = (DynaPolyActor*)actor;
            return;
        }
        actor = actor->next;
    }
    Actor_Kill(&self->actor);
}

static void func_80B71910(EnRailSkb* self) {
    Actor_ChangeAnimationByInfo(&self->skelAnime, &sEnRailSkbAnimationInfo, ENRAILSKB_ANIM_0);
    self->actionFunc = func_80B71954;
}

void FUN_00481db4(EnRailSkb* self, PlayState* play) {
    func_80B70D24(self, play);
    if (self->actor.parent == NULL) {
        if (self->unk_22C != NULL) {
            ObjHakaisi* hakasi = (ObjHakaisi*)self->unk_22C;

            hakasi->unk_248 = 1;
        }
    }
    func_80B71910(self);
}
#endif
}
