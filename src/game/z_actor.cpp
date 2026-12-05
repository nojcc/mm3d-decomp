/* armcc 5.04 b82 matched TU. */
/* From zeldaret/oot3d (https://github.com/zeldaret/oot3d, CC0-1.0),
 * commit 3a4fc4f9f99711d7935be6e21956f01e4fb8566b, src/game/z_actor.cpp.
 * Function bodies unchanged: ActorShape_Init, ActorShadow_DrawWhiteCircle, ActorShadow_DrawHorse, Actor_ProcessInitChain. */
#include "global.h"

extern "C" {

void ActorShape_Init(ActorShape* shape, f32 yOffset, ActorShadowFunc shadowDraw, f32 shadowScale) {
    shape->yOffset = yOffset;
    shape->shadowDraw = shadowDraw;
    shape->shadowScale = shadowScale;
    shape->shadowAlpha = 255;
}

void ActorShadow_DrawWhiteCircle(Actor* actor, Lights* lights, PlayState* play) {
    ActorShadow_Draw(actor, lights, play, 0, &gWhiteColor);
}

void ActorShadow_DrawHorse(Actor* actor, Lights* lights, PlayState* play) {
    ActorShadow_Draw(actor, lights, play, 1, NULL);
}

void Actor_ProcessInitChain(Actor* actor, InitChainEntry* chain) {
    do {
        sIChainHandlers[chain->type](actor, chain);
    } while ((chain++->cont) != 0);
}

}
