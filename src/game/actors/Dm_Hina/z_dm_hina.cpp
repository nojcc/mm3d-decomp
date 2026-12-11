/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Hina/z_dm_hina.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's bob: it reads the
 * actor's own frameCount where mm reads play->gameplayFrames, and steps 0x4B0 a frame where mm's steps 0x708 (20
 * to 30 frames a second). DmHina_Update (NON_MATCHING) counts frameCount first and inlines func_80A1F75C (static),
 * which in MM3D sets four light colours (the fog colour, light 1, unk_87C6 and ambient, in that store order) where mm
 * sets three, steps the sine 0x14D5 a frame (mm 0x1F40, x2/3), calls FUN_001f5998(&play->roomNum, 0) where mm clears
 * roomCtx.curRoom.segment, and in case 0 stores unk14C before unk17F (mm's order is the other way round). */
#include "game/actors/Dm_Hina/z_dm_hina.h"

extern "C" {

void func_80A1F470(DmHina* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    Math_SmoothStepToF(&self->unk148, 0.6f, 0.5f, 0.05f, 0.001f);
    self->unk154 = Math_SinS(self->frameCount * 0x4B0) * 8.0f;
    if ((player->stateFlags1 & PLAYER_STATE1_400) && (self->actor.xzDistToPlayer < 80.0f)) {
        self->isDrawn = false;
        self->unk154 = 0.0f;
        self->actor.world.pos.y += 40.0f;
        self->actionFunc = func_80A1F56C;
    }
}

#ifdef NON_MATCHING
// DmHina_Update: armcc increments frameCount through r0 and then copies self back into it for the action call, where
// the game keeps self in r0 and uses r2; the light loop's value is in r2 where the game's is in r1.
static void func_80A1F75C(DmHina* self, PlayState* play) {
    s32 i;

    switch (self->unk17E) {
        case 0:
            self->unk14C = 0.0f;
            self->unk17F = 0;
            break;

        case 1:
            Math_SmoothStepToF(&self->unk14C, 1.0f, 0.4f, 0.05f, 0.001f);
            self->unk17F = self->unk14C * 255.0f;
            self->unk150 = Math_SinS(play->frames * 0x14D5);
            for (i = 0; i < ARRAY_COUNT(play->adjLight1Color); i++) {
                play->adjAmbientColor[i] = play->unk_87C6[i] = play->adjLight1Color[i] = play->adjFogColor[i] =
                    -255.0f * self->unk14C;
            }

            play->adjFogNear = -500.0f * self->unk14C;
            if (play->adjFogNear < -300) {
                FUN_001f5998(&play->roomNum, 0);
            }
            break;

        default:
            break;
    }
}

void DmHina_Update(Actor* thisx, PlayState* play) {
    DmHina* self = (DmHina*)thisx;

    self->frameCount++;
    self->actionFunc(self, play);
    func_80A1F75C(self, play);
}
#endif
}
