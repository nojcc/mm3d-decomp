/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * FUN_001f0548 (0x1F0548) is mm's func_80848640, which makes the Elegy of Emptiness statue. `this` is `self`. MM3D's:
 * - each Actor_Spawn takes one more argument, 1 (0x1F05AC, 0x1F0624);
 * - the actors' ids are 0x1F and 0xFB, mm's 0x21 and 0x160 (0x1F05C0, 0x1F0628), and the sound's is 0x10000E5, mm's
 *   0x8E4 (0x1F0668);
 * - elegyShells is in PlayState at +0x2394 (0x1F0574, 0x1F05EC), where mm has it in the actor context.
 * mm passes the EffChange to Player_PlaySfx, and says it is a bug (z_player.c line 13758); the game does the same
 * (0x1F063C-0x1F0654). */
#include "game/actors/En_Torch2/z_en_torch2.h"
#include "global.h"

extern "C" {

void FUN_001f0548(PlayState* play, Player* self) {
    EnTorch2* torch2;
    Actor* effChange;

    torch2 = play->elegyShells[self->transformation];
    if (torch2 != NULL) {
        Math_Vec3f_Copy(&torch2->actor.home.pos, &self->actor.world.pos);
        torch2->actor.home.rot.y = self->actor.shape.rot.y;
        torch2->state = 0;
        torch2->framesUntilNextState = 20;
    } else {
        torch2 = (EnTorch2*)Actor_Spawn(&play->actorCtx, play, ACTOR_EN_TORCH2, self->actor.world.pos.x,
                                        self->actor.world.pos.y, self->actor.world.pos.z, 0, self->actor.shape.rot.y, 0,
                                        self->transformation, 1);
    }

    if (torch2 != NULL) {
        play->elegyShells[self->transformation] = torch2;
        Play_SetupRespawnPoint(play, self->transformation + 3, PLAYER_PARAMS(0xFF, PLAYER_START_MODE_B));
    }

    effChange = Actor_Spawn(&play->actorCtx, play, ACTOR_EFF_CHANGE, self->actor.world.pos.x, self->actor.world.pos.y,
                            self->actor.world.pos.z, 0, self->actor.shape.rot.y, 0,
                            (GET_PLAYER_FORM << 3) | self->transformation, 1);
    if (effChange != NULL) {
        Player_PlaySfx((Player*)effChange, NA_SE_PL_TRANSFORM);
    }
}
}
