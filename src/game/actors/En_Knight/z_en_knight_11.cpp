/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Knight/z_en_knight.c.
 * FUN_002517ac (0x2517AC): mm's EnKnight_GetBackUp. MM3D scales the count the timer must pass by 3/2 (0x251810 to
 * 0x251840), gives sThinKnightInstance the params 199 (0x251870), so the params are chosen before the call where mm
 * has a ?: among the arguments, and, in place of mm's loop over the limbs, copies the whole of jointTable and of
 * morphTable (0x2518C0 to 0x2518EC). */
#include "game/actors/En_Knight/z_en_knight.h"
#include "z3Dregs.h"

extern "C" {

void FUN_002517ac(EnKnight* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    self->neckYawTarget = 0;
    Math_ApproachF(&self->shadowAlphaFactor, 180.0f, 1.0f, 10.0f);

    if (self->timers[0] == 0) {
        EnKnight_SetupWait(self, play);
    }

    if ((self->timers[0] > (s16)((BREG(74) + 10) * 3.0f * 0.5f + 0.5f)) && !(self->randTimer & (BREG(76) + 3))) {
        EnKnight* afterImage;
        s32 params;

        if (self == play->sIgosInstance) {
            params = EN_KNIGHT_PARAM_IGOS_BODY_AFTERIMAGE;
        } else if (self == play->sThinKnightInstance) {
            params = 199;
        } else {
            params = EN_KNIGHT_PARAM_KNIGHT_BODY_AFTERIMAGE;
        }
        afterImage = (EnKnight*)Actor_SpawnAsChild(
            &play->actorCtx, &self->actor, play, ACTOR_EN_KNIGHT, self->actor.world.pos.x, self->actor.world.pos.y,
            self->actor.world.pos.z, self->actor.world.rot.x, self->actor.world.rot.y, self->actor.world.rot.z, params);

        if (afterImage != NULL) {
            memcpy(afterImage->jointTable, self->jointTable, sizeof(self->jointTable));
            memcpy(afterImage->morphTable, self->morphTable, sizeof(self->morphTable));
        }
    }
}
}
