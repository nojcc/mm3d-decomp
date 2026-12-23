/* armcc 5.04 b82 matched TU. */
/* FUN_00380424 (0x380424): turns to the player, following them with its head, and then lets the player go. Written from
 * the game's code. */
#include "global.h"

struct Unk380424;
typedef void (*Unk380424ActionFunc)(struct Unk380424* self, PlayState* play);

typedef struct Unk380424 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk380424ActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x9C6];
    /* 0xBC2 */ s16 torsoZRotStep;
    /* 0xBC4 */ s16 torsoXRotStep;
    /* 0xBC6 */ s16 headZRotStep;
    /* 0xBC8 */ s16 headXRotStep;
    /* 0xBCA */ char unk_BCA[0x6];
    /* 0xBD0 */ Actor* unk_BD0;
} Unk380424;

extern "C" {

void FUN_00380424(Unk380424* self, PlayState* play) {
    Player* player;
    Vec3f target;

    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x444);
    player = GET_PLAYER(play);
    Math_Vec3f_Copy(&target, &player->actor.world.pos);
    target.y = FUN_0022323c(player, 7)->y + 15.0f;
    SubS_TrackPointStep(&self->actor.world.pos, &self->actor.focus.pos, self->actor.shape.rot.y,
                        &player->actor.world.pos, &target, &self->headZRotStep, &self->headXRotStep,
                        &self->torsoZRotStep, &self->torsoXRotStep, 0x1554, 0x1FFE, 0xE38, 0x1C70);
    if (self->actor.shape.rot.y == self->actor.yawTowardsPlayer) {
        Actor_ChangeFocus(self->unk_BD0, play, &self->actor);
        self->actionFunc = (Unk380424ActionFunc)FUN_004d28f0;
    }
}
}
