/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Giant/z_en_giant.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnGiant_UpdateAlpha
 * fades by 8 and 5 a frame (mm's 12 and 8, for 30 frames a second), and GIANT_TYPE_IS_TERMINA_FIELD tests
 * type < GIANT_TYPE_MOUNTAIN_CLOCK_TOWER_SUCCESS where mm's tests type <= GIANT_TYPE_OCEAN_TERMINA_FIELD.
 * EnGiant_Update's Rand_S16Offset is MM3D's frame-scaled FUN_001f7488. EnGiant_IsImprisoned and EnGiant_UpdateAlpha
 * are static because MM3D inlines them.
 */
#include "game/actors/En_Giant/z_en_giant.h"

#define GIANT_TYPE_IS_TERMINA_FIELD(type) (type < GIANT_TYPE_MOUNTAIN_CLOCK_TOWER_SUCCESS)

extern "C" {

#ifdef NON_MATCHING
// EnGiant_PerformCutsceneActions, with EnGiant_IsImprisoned and EnGiant_UpdateAlpha inlined: 2 words off. For
// curFrame >= 90.0f the game loads the 90.0f before curFrame, armcc after (reversed compare and helper order tried).
static s32 EnGiant_IsImprisoned(EnGiant* self) {
    switch (GIANT_TYPE(&self->actor)) {
        case GIANT_TYPE_SWAMP_TERMINA_FIELD:
        case GIANT_TYPE_SWAMP_CLOCK_TOWER_SUCCESS:
        case GIANT_TYPE_SWAMP_GIANTS_CHAMBER_AND_ENDING:
        case GIANT_TYPE_SWAMP_CLOCK_TOWER_FAILURE:
            if (!CHECK_QUEST_ITEM(QUEST_REMAINS_ODOLWA)) {
                return true;
            }
            break;

        case GIANT_TYPE_MOUNTAIN_TERMINA_FIELD:
        case GIANT_TYPE_MOUNTAIN_CLOCK_TOWER_SUCCESS:
        case GIANT_TYPE_MOUNTAIN_GIANTS_CHAMBER_AND_ENDING:
        case GIANT_TYPE_MOUNTAIN_CLOCK_TOWER_FAILURE:
            if (!CHECK_QUEST_ITEM(QUEST_REMAINS_GOHT)) {
                return true;
            }
            break;

        case GIANT_TYPE_OCEAN_TERMINA_FIELD:
        case GIANT_TYPE_OCEAN_CLOCK_TOWER_SUCCESS:
        case GIANT_TYPE_OCEAN_GIANTS_CHAMBER_AND_ENDING:
        case GIANT_TYPE_OCEAN_CLOCK_TOWER_FAILURE:
            if (!CHECK_QUEST_ITEM(QUEST_REMAINS_GYORG)) {
                return true;
            }
            break;

        case GIANT_TYPE_CANYON_TERMINA_FIELD:
        case GIANT_TYPE_CANYON_CLOCK_TOWER_SUCCESS:
        case GIANT_TYPE_CANYON_GIANTS_CHAMBER_AND_ENDING:
        case GIANT_TYPE_CANYON_CLOCK_TOWER_FAILURE:
            if (!CHECK_QUEST_ITEM(QUEST_REMAINS_TWINMOLD)) {
                return true;
            }
            break;

        default:
            break;
    }

    return false;
}

static void EnGiant_UpdateAlpha(EnGiant* self) {
    switch (self->cueId) {
        case GIANT_CUEID_FALLING_OVER:
            if ((self->skelAnime.unk_3C.curFrame >= 90.0f) && (self->alpha > 0)) {
                self->alpha -= 8;
            }
            break;

        case GIANT_CUEID_UNKNOWN_14:
            self->alpha -= 8;
            break;

        default:
            if (self->alpha < 255) {
                self->alpha += 5;
            }
            break;
    }
}

void EnGiant_PerformCutsceneActions(EnGiant* self, PlayState* play) {
    self->actor.draw = EnGiant_Draw;

    if (Cutscene_IsCueInChannel(play, self->cueType)) {
        Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, self->cueType));
        if (self->cueId != play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id) {
            self->cueId = play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id;
            EnGiant_ChangeAnimBasedOnCueId(self);
        }
        EnGiant_UpdateAlpha(self);
    }

    if (GIANT_TYPE_IS_TERMINA_FIELD(GIANT_TYPE(&self->actor)) && EnGiant_IsImprisoned(self)) {
        self->actor.draw = NULL;
    }

    EnGiant_PlaySound(self);
    EnGiant_PlayAndUpdateAnimation(self);
}
#endif

#ifdef NON_MATCHING
// 4 words off: the prologue copies self to r4 before loading actionFunc, armcc after.
void EnGiant_Update(Actor* thisx, PlayState* play) {
    EnGiant* self = (EnGiant*)thisx;
    s32 blinkTimerTemp;

    self->actionFunc(self, play);
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);

    if (self->blinkTimer == 0) {
        blinkTimerTemp = 0;
    } else {
        self->blinkTimer--;
        blinkTimerTemp = self->blinkTimer;
    }

    if (!blinkTimerTemp) {
        self->blinkTimer = FUN_001f7488(60, 60);
    }
    self->faceIndex = self->blinkTimer;
    if (self->faceIndex >= 3) {
        self->faceIndex = 0;
    }
}
#endif

// 0x39A7A0, mm's EnGiant_Destroy by the destroy slot of the actor's profile (0x676D90); mm's is empty, MM3D's frees the
// skeleton.
void FUN_0039a7a0(Actor* thisx, PlayState* play) {
    EnGiant* self = (EnGiant*)thisx;

    FUN_001fd148(&self->skelAnime);
}
}
