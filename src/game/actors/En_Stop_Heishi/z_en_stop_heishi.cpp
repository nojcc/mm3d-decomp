/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Stop_heishi/z_en_stop_heishi.c.
 * EnStopheishi_UpdateHeadNormal. Deku and human are forms 3 and 4. `this` is `self`.
 * FUN_004a5320 is mm's EnStopheishi_Destroy; MM3D also frees the skeleton (FUN_001fd148, 0x4A5340). */
#include "game/actors/En_Stop_Heishi/z_en_stop_heishi.h"

extern "C" {

#ifdef NON_MATCHING
// 47 off, two short. The angle difference is loaded signed and the absolute value is a predicated subtract.
// The game loads the halfwords unsigned, sign-extends, then negates if negative. The plain subtract, without
// BINANG_SUB, is 36 off for the same reason.
void EnStopheishi_UpdateHeadNormal(EnStopheishi* self, PlayState* play) {
    s16 yawDiff;
    Player* player;
    Vec3f playerPos;

    yawDiff = ABS_ALT(BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.world.rot.y));

    self->headRotXTarget = 0;

    if (self->actor.xzDistToPlayer < 200.0f) {
        player = GET_PLAYER(play);
        if (yawDiff < 0x4E20) {
            self->headRotXTarget = BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.world.rot.y);
            if (self->headRotXTarget > 0x2710) {
                self->headRotXTarget = 0x2710;
            } else if (self->headRotXTarget < -0x2710) {
                self->headRotXTarget = -0x2710;
            }
        }

        Math_Vec3f_Copy(&playerPos, &player->actor.world.pos);

        if ((player->transformation == PLAYER_FORM_DEKU) || (player->transformation == PLAYER_FORM_HUMAN)) {
            playerPos.y += 57.0f + BREG(34);
        } else {
            playerPos.y += 70.0f + BREG(35);
        }
        self->pitchToPlayer = Math_Vec3f_Pitch(&self->actor.focus.pos, &playerPos);
    }
}
#endif

void FUN_004a5320(Actor* thisx, PlayState* play) {
    EnStopheishi* self = (EnStopheishi*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
