/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bombers/z_en_bombers.c.
 * EnBombers_SetupSitting. Its own file, so the sitting function stays as it is.
 * MM3D's: the sit animation is EnBombers_ChangeAnim of index 6 at 1. The X target is cleared and
 * the mass is MASS_IMMOVABLE. */
#include "game/actors/En_Bombers/z_en_bombers.h"

extern "C" {

void EnBombers_SetupSitting(EnBombers* self) {
    if (self->animIndex != ENBOMBERS_ANIM_SIT) {
        EnBombers_ChangeAnim(self, ENBOMBERS_ANIM_SIT, 1.0f);
    }
    self->actor.textId = 0x72D;
    self->headRotTargetZ = 0x1F40;
    self->headRotTargetX = 0;
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->action = 2;
    self->actionFunc = EnBombers_Sitting;
}
}
