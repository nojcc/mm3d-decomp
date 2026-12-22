/* armcc 5.04 b82 matched TU. */
/* FUN_00589bfc (0x589BFC): changes Obj_Um's animation to OBJ_UM_ANIM_IDLE, then updates its skeleton. Written from
 * the game's code. */
#include "game/actors/Obj_Um/z_obj_um.h"

extern "C" {

s32 FUN_00589bfc(ObjUm* self, PlayState* play) {
    ObjUm_ChangeAnim(self, play, OBJ_UM_ANIM_IDLE);
    return SkelAnime_Update(&self->skelAnime);
}
}
