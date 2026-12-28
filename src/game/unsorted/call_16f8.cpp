/* armcc 5.04 b82 matched TU. */
/* FUN_00474de0 (0x474DE0): mm's DemoKankyo_Update by the update slot of the actor's profile (0x668B7C): runs the
 * action at +0x16F8. From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit
 * c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Demo_Kankyo/z_demo_kankyo.c. */
#include "global.h"
#include "game/actors/Demo_Kankyo/z_demo_kankyo.h"

extern "C" {

void FUN_00474de0(DemoKankyo* self, PlayState* play) {
    self->actionFunc(self, play);
}
}
