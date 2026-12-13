/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Moon_Stone/z_obj_moon_stone.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * func_80C06768 spawns actor 1 with MM3D's extra argument 1, offers item 0x96, and on pickup queues
 * notebook events 0x58 and 0x59 instead of calling func_80C0685C. */
#include "game/actors/Obj_Moon_Stone/z_obj_moon_stone.h"

extern "C" {

#ifdef NON_MATCHING
// 8 off. The parent, draw and action stores are scheduled around the notebook call's argument setup;
// the game finishes the three stores first.
void func_80C06768(ObjMoonStone* self, PlayState* play) {
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_74_80)) {
        if (self->actor.draw == NULL) {
            self->actor.draw = ObjMoonStone_Draw;
            Actor_Spawn(&play->actorCtx, play, 1, self->actor.world.pos.x, self->actor.world.pos.y,
                        self->actor.world.pos.z, 0, 0, 0, -1, 1);
        }
    }
    if (self->actor.draw != NULL) {
        if (Actor_HasParent(&self->actor, play)) {
            self->actor.parent = NULL;
            self->actor.draw = NULL;
            self->actionFunc = func_80C06870;
            Message_BombersNotebookQueueEvent(play, 0x58, -1);
            Message_BombersNotebookQueueEvent(play, 0x59, 0x96);
        } else if (self->actor.xzDistToPlayer < 25.0f) {
            Actor_OfferGetItem(&self->actor, play, 0x96, 100.0f, 30.0f);
        }
    }
}
#endif

void func_80C0670C(ObjMoonStone* self, PlayState* play) {
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        self->actor.colChkInfo.health = 0;
        func_80C0662C(self);
    }
}

void ObjMoonStone_Update(Actor* thisx, PlayState* play) {
    ObjMoonStone* self = (ObjMoonStone*)thisx;
    Player* player = GET_PLAYER(play);

    if (!(player->stateFlags1 & (PLAYER_STATE1_2 | PLAYER_STATE1_DEAD | PLAYER_STATE1_200 | PLAYER_STATE1_10000000))) {
        self->actionFunc(self, play);
    }
}
}
