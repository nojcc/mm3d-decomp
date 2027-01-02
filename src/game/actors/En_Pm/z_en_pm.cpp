/* armcc 5.04 b82. NON_MATCHING: see func_80AF8ED4. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Pm/z_en_pm.c.
 * func_80AF8ED4: its caller at 0x315E58 passes mm's EnPm ids in mm's order. MM3D compares the found actor with self
 * (0x260560), where mm compares self with it; EnPm_FindActor is inlined.
 * func_80AF95E8, with func_80AF7DC4 static and inlined: it too compares the found actor with self (0x2607D0). MM3D's
 * animations are 3, 11 and 16; for result 18 only 0x9000 is set (0x260978); a missing mail box returns false outright,
 * mm's `ret` (0x2607F8); for result 29 the yaw turns by 0x5555, mm's half turn (0x2609D0). */
#include "game/actors/En_Pm/z_en_pm.h"

extern "C" {

static Actor* func_80AF7DC4(EnPm* self, PlayState* play, s32 arg2) {
    Actor* actorIter = NULL;

    while (true) {
        actorIter = SubS_FindActor(play, actorIter, ACTORCAT_PROP, ACTOR_EN_PST);

        if (actorIter == NULL) {
            break;
        }

        if ((actorIter != &self->actor) && (actorIter->update != NULL) && (actorIter->params == (s16)arg2)) {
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

s32 func_80AF95E8(EnPm* self, PlayState* play, ScheduleOutput* scheduleOutput) {
    u8 pathIndex = ENPM_GET_PATH_INDEX(&self->actor);
    Vec3f sp40;
    Vec3f sp34;
    Vec3s* sp30;
    s32 ret = false;
    s32 phi_a3 = -1;

    switch (scheduleOutput->result) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            phi_a3 = scheduleOutput->result - 3;
            break;

        case 19:
            phi_a3 = 4;
            break;
    }

    if ((phi_a3 >= 0) && !func_80AF7DC4(self, play, phi_a3)) {
        return false;
    }

    self->timePath = NULL;
    phi_a3 = D_00680AA8[scheduleOutput->result];
    if (phi_a3 >= 0) {
        self->timePath = SubS_GetAdditionalPath(play, pathIndex, phi_a3);
    }

    if ((self->timePath != NULL) && (self->timePath->count >= 2)) {
        sp30 = (Vec3s*)Lib_SegmentedToVirtual(self->timePath->points);
        Math_Vec3s_ToVec3f(&sp40, &sp30[self->timePath->count - 1]);
        Math_Vec3s_ToVec3f(&sp34, &sp30[self->timePath->count - 2]);
        self->actor.world.rot.y = Math_Vec3f_Yaw(&sp34, &sp40);
        Math_Vec3s_Copy(&self->actor.shape.rot, &self->actor.world.rot);
        Math_Vec3f_Copy(&self->actor.world.pos, &sp40);
        Math_Vec3f_Copy(&self->actor.prevPos, &sp40);

        switch (scheduleOutput->result) {
            case 27:
                Actor_PlaySfx(&self->actor, NA_SE_EV_ROOM_CARTAIN);
                Flags_SetSwitch(play, 0);
                self->unk_36C = 20;
                SubS_SetOfferMode(&self->unk_356, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
                FUN_0029a940(self, ENPM_ANIM_3);
                break;

            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 19:
                self->unk_356 |= 0x9000;
                FUN_0029a940(self, ENPM_ANIM_11);
                break;

            case 18:
                self->unk_356 |= 0x9000;
                FUN_0029a940(self, ENPM_ANIM_16);
                break;

            case 23:
                if (CHECK_WEEKEVENTREG(WEEKEVENTREG_POSTMAN_RECEIVED_LETTER_TO_KAFEI)) {
                    self->unk_356 |= 0x800;
                }
                SET_WEEKEVENTREG(WEEKEVENTREG_60_04);
                // fallthrough
            default:
                if (scheduleOutput->result == 29) {
                    self->actor.world.rot.y += 0x5555;
                }
                SubS_SetOfferMode(&self->unk_356, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
                self->unk_356 |= 0x9000;
                FUN_0029a940(self, ENPM_ANIM_3);
                break;
        }
        ret = true;
    }
    return ret;
}

#ifdef NON_MATCHING
static Actor* EnPm_FindActor(EnPm* self, PlayState* play, u8 actorCategory, s16 actorId) {
    Actor* actorIter = NULL;

    while (true) {
        actorIter = SubS_FindActor(play, actorIter, actorCategory, actorId);

        if (actorIter == NULL) {
            break;
        }

        if ((actorIter != &self->actor) && (actorIter->update != NULL)) {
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

// 21 words off, same size. The game's takes the category as a constant (it is only called with ACTORCAT_NPC), as armcc
// does for a static function with its callers in the same file; that form is 4 words off.
s32 func_80AF8ED4(EnPm* self, PlayState* play, ScheduleOutput* scheduleOutput, u8 actorCategory, s16 actorId) {
    u8 pathIndex = self->actor.params & 0xFF;
    Vec3s* sp48;
    Vec3f sp3C;
    Vec3f sp30;
    Actor* actor;
    s32 ret = false;

    self->timePath = NULL;
    actor = EnPm_FindActor(self, play, actorCategory, actorId);

    if (D_00680AA8[scheduleOutput->result] >= 0) {
        self->timePath = SubS_GetAdditionalPath(play, pathIndex, D_00680AA8[scheduleOutput->result]);
    }

    if ((actor != NULL) && (actor->update != NULL)) {
        if (self->timePath != NULL) {
            sp48 = (Vec3s*)Lib_SegmentedToVirtual(self->timePath->points);
            Math_Vec3s_ToVec3f(&sp3C, &sp48[self->timePath->count - 2]);
            Math_Vec3s_ToVec3f(&sp30, &sp48[self->timePath->count - 1]);
            self->actor.shape.shadowDraw = NULL;
            self->actor.world.rot.y = Math_Vec3f_Yaw(&sp3C, &sp30);
            Math_Vec3f_Copy(&self->actor.world.pos, &sp30);
            ret = true;
        }
    }
    return ret;
}
#endif
}
