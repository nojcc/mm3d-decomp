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

typedef void (*IChainHandler)(Actor* actor, InitChainEntry* chain);

extern IChainHandler sIChainHandlers[];

void Actor_ProcessInitChain(Actor* actor, InitChainEntry* chain) {
    do {
        sIChainHandlers[chain->type](actor, chain);
    } while ((chain++->cont) != 0);
}

}
