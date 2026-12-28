/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bombers/z_en_bombers.c.
 * FUN_0030bdb8 (0x30BDB8) is mm's EnBombers_SetupNpcBehavior. A unit of its own, because FUN_004eebf4 calls it out of
 * line. MM3D's: the cylinder's size is in floats, and it also sets npcState to 4. */
#include "game/actors/En_Bombers/z_en_bombers.h"

extern "C" {

void FUN_0030bdb8(EnBombers* self) {
    self->collider.dim.radius = 10.0f;
    self->collider.dim.height = 30.0f;
    self->npcState = 4;
    self->action = 0;
    self->actionFunc = FUN_0056de74;
}
}
