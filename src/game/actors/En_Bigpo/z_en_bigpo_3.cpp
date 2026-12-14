/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bigpo/z_en_bigpo.c: EnBigpo_WellWaitForProximity, in its own unit.
 * Body as mm's but for `this`, which is `self`. MM3D inlines EnBigpo_SetupSpawnCutscene: CutsceneManager_Queue
 * takes the extra argument 1, and Audio_PlaySfx_AtPos plays EN_BIGPO_SFX_WELL_APPEAR where mm plays nothing.
 */
#include "game/actors/En_Bigpo/z_en_bigpo.h"

extern "C" {

void EnBigpo_WellWaitForProximity(EnBigpo* self, PlayState* play) {
    if (self->actor.xzDistToPlayer < 200.0f) {
        CutsceneManager_Queue(self->actor.csId, 1);
        self->actionFunc = EnBigpo_WaitCutsceneQueue;
        Audio_PlaySfx_AtPos(&self->actor.world.pos, EN_BIGPO_SFX_WELL_APPEAR);
    }
}
}
