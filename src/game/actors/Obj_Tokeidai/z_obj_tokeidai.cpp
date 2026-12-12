/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Tokeidai/z_obj_tokeidai.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits:
 * - ObjTokeidai_RotateOnHourChange's sun and moon panel speeds up by 0x16C a frame (mm's 0x222) and turns by
 *   two thirds of its speed, rounded (mm's whole speed), for 30 frames a second;
 * - ObjTokeidai_TowerOpening_FinishRaise's settle amount falls by 3 a frame (mm's 4) and is set to 0 once it is
 *   not above 0 (mm leaves it), and it tests the type with a switch, where mm compares a copy with two ifs. */
#include "game/actors/Obj_Tokeidai/z_obj_tokeidai.h"

#define GET_CURRENT_CLOCK_HOUR(this) ((s32)TIME_TO_HOURS_F((this)->clockTime))
#define GET_CURRENT_CLOCK_MINUTE(this) ((s32)((this)->clockTime * (360 * 2.0f / 0x10000)) % 30)
#define GET_CLOCK_FACE_ROTATION(currentClockHour) (TRUNCF_BINANG(currentClockHour * (0x10000 / 24.0f)))
#define GET_MINUTE_RING_OR_EXTERIOR_GEAR_ROTATION(currentClockMinute) \
    (TRUNCF_BINANG(currentClockMinute * (0x10000 * 12.0f / 360)))

extern "C" {

/**
 * Returns the angle necessary to show the correct side of
 * the sun and moon panel based on the time of day. The actual
 * angle can differ from the target angle if the panel is in
 * the middle of rotating.
 */
static s32 ObjTokeidai_GetTargetSunMoonPanelRotation(void) {
    if (gCommonData.save.isNight) {
        return 0x8000;
    }
    return 0;
}

void ObjTokeidai_RotateOnMinuteChange(ObjTokeidai* self, s32 playSfx) {
    s32 currentClockMinute = GET_CURRENT_CLOCK_MINUTE(self);

    if (currentClockMinute != self->clockMinute) {
        if ((self->minuteRingOrExteriorGearRotationTimer == 8) && playSfx) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_CLOCK_TOWER_SECOND_HAND);
        }

        if (self->minuteRingOrExteriorGearRotationTimer > 8) {
            // This actually performs the rotation to the next minute
            // for the minute ring or exterior gear.
            self->minuteRingOrExteriorGearAngularVelocity += 0x3C;
            self->minuteRingOrExteriorGearRotation += self->minuteRingOrExteriorGearAngularVelocity;
        } else {
            // This makes the minute ring or exterior gear wiggle in place for a bit
            // before rotating to the next position.
            if ((self->minuteRingOrExteriorGearRotationTimer & 3) == 0) {
                self->minuteRingOrExteriorGearRotation += 0x5A;
            }
            if ((self->minuteRingOrExteriorGearRotationTimer & 3) == 1) {
                self->minuteRingOrExteriorGearRotation -= 0x5A;
            }
        }

        self->minuteRingOrExteriorGearRotationTimer++;

        if (((currentClockMinute == 15) && (self->minuteRingOrExteriorGearRotation < 0)) ||
            ((currentClockMinute != 15) &&
             self->minuteRingOrExteriorGearRotation > GET_MINUTE_RING_OR_EXTERIOR_GEAR_ROTATION(currentClockMinute))) {
            self->minuteRingOrExteriorGearRotation = GET_MINUTE_RING_OR_EXTERIOR_GEAR_ROTATION(currentClockMinute);
            self->clockMinute = currentClockMinute;
            self->minuteRingOrExteriorGearAngularVelocity = 0x5A;
            self->minuteRingOrExteriorGearRotationTimer = 0;
        }
    }
}

void ObjTokeidai_TowerOpening_FinishRaise(ObjTokeidai* self, PlayState* play) {
    if (self->settleTimer > 0) {
        // Jiggle the parts of the tower up and down to give it the appearance
        // of "settling" into place.
        if (self->settleTimer & 1) {
            self->yTranslation = self->settleAmount + 3400;
        } else {
            self->yTranslation = 3400 - self->settleAmount;
            if (self->settleAmount > 0) {
                self->settleAmount -= 3;
            } else {
                self->settleAmount = 0;
            }
        }
        self->settleTimer--;
    } else {
        switch (OBJ_TOKEIDAI_TYPE(&self->actor)) {
            case OBJ_TOKEIDAI_TYPE_TOWER_CLOCK_CLOCK_TOWN:
            case OBJ_TOKEIDAI_TYPE_TOWER_CLOCK_TERMINA_FIELD:
                Actor_PlaySfx(&self->actor, NA_SE_EV_CLOCK_TOWER_FALL);
                break;
        }
        self->yTranslation = 3400;
        self->actionFunc = ObjTokeidai_TowerOpening_DropCounterweight;
        self->counterweightAngularVelocity = 0;
        self->counterweightRotationalAcceleration = 0xA;
        self->boundCount = 0;
    }
}

void ObjTokeidai_RotateOnHourChange(ObjTokeidai* self, PlayState* play) {
    s32 currentClockHour = GET_CURRENT_CLOCK_HOUR(self);

    if (currentClockHour != self->clockHour) {
        if (self->clockFaceRotationTimer > 12) {
            // This actually performs the rotation to the next hour
            // for the clock face.
            self->clockFaceAngularVelocity += 0xA;
            self->clockFaceRotation += self->clockFaceAngularVelocity;
        } else {
            // This makes the clock face wiggle in place for a bit
            // before rotating to the next position.
            if ((self->clockFaceRotationTimer & 3) == 0) {
                self->clockFaceRotation += 0x3C;
            }
            if ((self->clockFaceRotationTimer & 3) == 1) {
                self->clockFaceRotation -= 0x3C;
            }
        }

        self->clockFaceRotationTimer++;

        if (((currentClockHour == 12) && (self->clockFaceRotation < 0)) ||
            ((currentClockHour != 12) && (self->clockFaceRotation > GET_CLOCK_FACE_ROTATION(currentClockHour)))) {
            self->clockFaceRotation = GET_CLOCK_FACE_ROTATION(currentClockHour);
            self->clockHour = currentClockHour;
            self->clockFaceAngularVelocity = 0;
            self->clockFaceRotationTimer = 0;
        }
    }

    // If the sun and moon panel doesn't have the target rotation (e.g., the time of day
    // just changed), rotate it until it matches the target.
    if (self->sunMoonPanelRotation != ObjTokeidai_GetTargetSunMoonPanelRotation()) {
        if (self->clockHour == 6) {
            self->sunMoonPanelAngularVelocity += 0x16C;
            self->sunMoonPanelRotation += (self->sunMoonPanelAngularVelocity > 0)
                                              ? (s32)(self->sunMoonPanelAngularVelocity * 2.0f / 3.0f + 0.5f)
                                              : (s32)(self->sunMoonPanelAngularVelocity * 2.0f / 3.0f - 0.5f);
            if (self->sunMoonPanelRotation > 0x10000) {
                self->sunMoonPanelRotation = ObjTokeidai_GetTargetSunMoonPanelRotation();
                self->sunMoonPanelAngularVelocity = 0;
            }
        }
        if (self->clockHour == 18) {
            self->sunMoonPanelAngularVelocity += 0x16C;
            self->sunMoonPanelRotation += (self->sunMoonPanelAngularVelocity > 0)
                                              ? (s32)(self->sunMoonPanelAngularVelocity * 2.0f / 3.0f + 0.5f)
                                              : (s32)(self->sunMoonPanelAngularVelocity * 2.0f / 3.0f - 0.5f);
            if (self->sunMoonPanelRotation > 0x8000) {
                self->sunMoonPanelRotation = ObjTokeidai_GetTargetSunMoonPanelRotation();
                self->sunMoonPanelAngularVelocity = 0;
            }
        }
    }
}

void ObjTokeidai_TowerClock_OpenedIdle(ObjTokeidai* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_132) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_132)]->id == 1)) {
        self->actionFunc = ObjTokeidai_TowerClock_SlideOff;
        self->slidingClockFaceAngle = 0;
        self->aerialClockFaceSpeed = -0xD;
    }
}
}
