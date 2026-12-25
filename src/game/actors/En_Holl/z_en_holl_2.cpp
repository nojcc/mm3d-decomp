/* armcc 5.04 b82 matched TU. */
/* FUN_0035d06c (0x35D06C): EnHoll_Init: picks its action by its type, makes its model and finds the side the player is
 * on. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Holl/z_en_holl.h"

extern "C" {

#define EN_HOLL_GET_TYPE(thisx) (((thisx)->params >> 7) & 7)

static inline void EnHoll_SetPlayerSide(PlayState* play, EnHoll* self, Vec3f* rel) {
    Player* player = GET_PLAYER(play);

    Actor_WorldToActorCoords(&self->actor, rel, &player->actor.world.pos);
    self->playerSide = (rel->z < 0.0f) ? 0 : 1;
}

#ifdef NON_MATCHING
// 8 words off: play and the zero are in each other's registers (r5 and r6).
void FUN_0035d06c(Actor* thisx, PlayState* play) {
    EnHoll* self = (EnHoll*)thisx;
    Vec3f rel;

    Actor_ProcessInitChain(thisx, D_00679008);
    self->model = NULL;
    self->type = EN_HOLL_GET_TYPE(thisx);
    self->actionFunc = sEnHollActionFuncs[self->type];
    if (self->type != 0 && self->type != 4) {
        thisx->draw = NULL;
    } else {
        self->alpha = 255;
        if (thisx->draw != NULL) {
            s32 index = (thisx->params & 0x8000) ? 44 : 45;

            FUN_001f4fec(thisx, play, &self->model, index, 0);
        }
    }
    self->bgCoverAlphaActive = 0;
    self->alpha = 255;
    EnHoll_SetPlayerSide(play, self, &rel);
}
#endif
}
