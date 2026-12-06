/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Moon_Stone/z_obj_moon_stone.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Obj_Moon_Stone/z_obj_moon_stone.h"

extern "C" {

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
