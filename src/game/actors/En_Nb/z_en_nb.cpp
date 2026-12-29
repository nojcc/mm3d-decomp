/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Nb/z_en_nb.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_80BC0800
 * restarts its timer at 30 (mm 20) and clears EN_NB_FLAG_400 with EN_NB_FLAG_100; when the timer runs out it zeroes the
 * head's rotation (mm: on EN_NB_FLAG_100) as it sets EN_NB_FLAG_400, and otherwise clears EN_NB_FLAG_400.
 * func_80BC06C4 is static: MM3D inlines it. func_80BC0EAC sets its timer to 30 (mm's 20) and stores the
 * action before clearing the script position; its flags are the halfword at 0x650 (bits 0x20 and 0x400), not
 * stateFlags at 0xBC0. func_80BC0978 uses those same flags, and its end-frame test is FUN_0022dc60.
 * EnNb_Destroy: MM3D frees a skeleton, a layout and two layout archives (0x2E52E8, 0x2E5330 to 0x2E5358) where mm sets
 * storyState. */
#include "game/actors/En_Nb/z_en_nb.h"
#include "z3Dlayout.h"

extern "C" {

#ifdef NON_MATCHING
// func_80BC0800, with func_80BC06C4 inlined: 13 words off, a one-word shift. Before the yaw subtraction the game moves
// Math_Vec3f_Yaw's result to r1 and loads shape.rot.y into r0 (armcc loads it into r1; casts and BINANG_SUB tried).
// The timer is set between the two flag clears because the game stores it before the flags.
static void func_80BC06C4(EnNb* self) {
    s32 pad;
    Vec3f sp40;
    Vec3f sp34;
    Player* player;

    Math_Vec3f_Copy(&sp40, &self->unk_1E8->world.pos);
    Math_Vec3f_Copy(&sp34, &self->actor.world.pos);
    Math_ApproachS(&self->headRotY, Math_Vec3f_Yaw(&sp34, &sp40) - self->actor.shape.rot.y, 4, 0x2AA8);

    self->headRotY = CLAMP(self->headRotY, -0x1FFE, 0x1FFE);

    Math_Vec3f_Copy(&sp34, &self->actor.focus.pos);

    if (self->unk_1E8->id == ACTOR_PLAYER) {
        player = (Player*)self->unk_1E8;

        sp40.y = FUN_0022323c(player, PLAYER_BODYPART_HEAD)->y + 3.0f;
    } else {
        Math_Vec3f_Copy(&sp40, &self->unk_1E8->focus.pos);
    }

    Math_ApproachS(&self->headRotZ, Math_Vec3f_Pitch(&sp34, &sp40), 4, 0x2AA8);

    self->headRotZ = CLAMP(self->headRotZ, -0x1554, 0x1554);
}

void func_80BC0800(EnNb* self) {
    if (self->stateFlags & EN_NB_FLAG_20) {
        if ((self->unk_1E8 != NULL) && (self->unk_1E8->update != NULL)) {
            if (DECR(self->unk_282) == 0) {
                func_80BC06C4(self);
                self->stateFlags &= ~EN_NB_FLAG_400;
                self->stateFlags |= EN_NB_FLAG_100;
                return;
            }
        }
    }

    if (self->stateFlags & EN_NB_FLAG_100) {
        self->stateFlags &= ~EN_NB_FLAG_100;
        self->unk_282 = 30;
        self->stateFlags &= ~EN_NB_FLAG_400;
    } else if (DECR(self->unk_282) == 0) {
        self->headRotZ = 0;
        self->headRotY = 0;
        self->stateFlags |= EN_NB_FLAG_400;
    } else {
        self->stateFlags &= ~EN_NB_FLAG_400;
    }
}
#endif

#ifdef NON_MATCHING
// 5 words off: the eventInf base stays in r0, where the game keeps it in r1 and the byte in r0. The two clears fold
// into one and of 0xF3, and the timer is 30 (mm's 20).
#define EVENTINF_42 0x42
#define EVENTINF_43 0x43
#define CHECK_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] & (1 << ((flag) & 0xF)))
#define CLEAR_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] &= (u8) ~(1 << ((flag) & 0xF)))

void func_80BC0EAC(EnNb* self, PlayState* play) {
    if (MsgEvent_RunScript(&self->actor, play, self->msgScript, self->msgScriptCallback, &self->msgScriptPos)) {
        if (CHECK_EVENTINF(EVENTINF_43)) {
            CLEAR_EVENTINF(EVENTINF_42);
            CLEAR_EVENTINF(EVENTINF_43);
        }

        SubS_SetOfferMode(&self->talkFlags, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
        if (self->scheduleResult != 2) {
            self->talkFlags &= ~EN_NB_FLAG_20;
        }

        self->talkFlags |= 0x400;
        self->actor.child = NULL;
        self->talkTimer = 30;
        self->actionFunc = EnNb_FollowSchedule;
        self->msgScriptPos = 0;
    }
}
#endif

void func_80BC0978(EnNb* self, PlayState* play) {
    if (self->unk_284 == 0) {
        EnNb_ChangeAnim(self, EN_NB_ANIM_RELIEVED);
        self->talkFlags &= ~EN_NB_FLAG_20;
        self->talkFlags |= 0x400;
        self->unk_284++;
    } else if ((self->unk_284 == 1) && FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        EnNb_ChangeAnim(self, EN_NB_ANIM_TALK_LOOP);
        self->talkFlags &= ~0x400;
        self->unk_284++;
    }
}

void func_80BC08E0(EnNb* self, PlayState* play) {
    if (self->unk_284 == 0) {
        EnNb_ChangeAnim(self, EN_NB_ANIM_TALK_ONCE);
        self->talkFlags |= 0x400;
        self->unk_284++;
    } else if ((self->unk_284 == 1) && FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        EnNb_ChangeAnim(self, EN_NB_ANIM_1);
        self->talkFlags &= ~0x400;
        self->unk_284++;
    }
}

void EnNb_Destroy(Actor* thisx, PlayState* play) {
    EnNb* self = (EnNb*)thisx;
    u32 i;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);

    LayoutManager& layoutMgr = LayoutManager::Get();

    if (self->unk_68C != NULL) {
        layoutMgr.Destroy(self->unk_68C);
    }
    for (i = 0; i < ARRAY_COUNT(self->unk_684); i++) {
        layoutMgr.Free(self->unk_684[i]);
    }
}
}
