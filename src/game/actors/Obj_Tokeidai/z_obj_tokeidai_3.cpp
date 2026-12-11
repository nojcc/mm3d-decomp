/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Tokeidai/z_obj_tokeidai.c.
 * ObjTokeidai_TowerOpening_RaiseTower in its own unit so it does not reschedule the matched functions in
 * z_obj_tokeidai.cpp. The tower rises by 17 a frame (mm's 25, two thirds, rounded, for 30 frames a second). */
#include "game/actors/Obj_Tokeidai/z_obj_tokeidai.h"

extern "C" {

#ifdef NON_MATCHING
// 15 off, same size. The type stays in r1 and yTranslation in r0; the game keeps the type in r0 and
// yTranslation in r1.
void ObjTokeidai_TowerOpening_RaiseTower(ObjTokeidai* self, PlayState* play) {
    s32 type;

    if (self->yTranslation < 3400) {
        type = OBJ_TOKEIDAI_TYPE(&self->actor);
        self->yTranslation += 17;
        if ((type == OBJ_TOKEIDAI_TYPE_TOWER_CLOCK_CLOCK_TOWN) ||
            (type == OBJ_TOKEIDAI_TYPE_TOWER_CLOCK_TERMINA_FIELD)) {
            Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_CLOCK_TOWER_UP);
        }
    } else {
        type = OBJ_TOKEIDAI_TYPE(&self->actor);
        if ((type == OBJ_TOKEIDAI_TYPE_TOWER_CLOCK_CLOCK_TOWN) ||
            (type == OBJ_TOKEIDAI_TYPE_TOWER_CLOCK_TERMINA_FIELD)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_CLOCK_TOWER_STOP);
        }
        self->yTranslation = 3400;
        self->actionFunc = ObjTokeidai_TowerOpening_FinishRaise;
        self->settleTimer = 10;
        self->settleAmount = 20;
    }
}
#endif
}
