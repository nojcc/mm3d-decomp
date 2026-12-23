/* armcc 5.04 b82 matched TU. */
/* FUN_0018ba88 (0x18BA88): adds two point lights beside the player. Written from the game's code. */
#include "global.h"

// sKankyoData with the two light nodes that follow the fields KankyoStaticData declares.
typedef struct KankyoStaticDataLights {
    /* 0x00 */ KankyoStaticData data;
    /* 0x13 */ char unk_13[0x29];
    /* 0x3C */ struct LightNode* lightNodes[2];
} KankyoStaticDataLights;

extern "C" {

static inline void SetEnvByte18(EnvironmentContext* envCtx) {
    envCtx->unk_19 = envCtx->unk_18;
    envCtx->unk_18 = 1;
}

void FUN_0018ba88(PlayState* play) {
    Player* player = GET_PLAYER(play);
    KankyoStaticDataLights* lights = (KankyoStaticDataLights*)&sKankyoData;

    lights->data.unk_0E = 0;
    Lights_PointNoGlowSetInfo(&D_0079C698, player->actor.world.pos.x - 10.0f, player->actor.world.pos.y + 10.0f,
                              player->actor.world.pos.z - 10.0f, 0, 0, 0, 255, 8);
    lights->lightNodes[0] = FUN_001e77c4(play, &play->lightCtx, &D_0079C698);
    Lights_PointNoGlowSetInfo(&D_0079C6B0, player->actor.world.pos.x + 10.0f, player->actor.world.pos.y + 10.0f,
                              player->actor.world.pos.z + 10.0f, 0, 0, 0, 255, 8);
    lights->lightNodes[1] = FUN_001e77c4(play, &play->lightCtx, &D_0079C6B0);
    SetEnvByte18((EnvironmentContext*)((char*)play + 0x86B0)); // mm's play->envCtx;
}
}
