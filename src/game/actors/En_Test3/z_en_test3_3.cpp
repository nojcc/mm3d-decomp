/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Test3/z_en_test3.c. FUN_00472580 is mm's EnTest3_HandleTalk_Closing.
 * The same bytes are FUN_004aba60 (mm's EnToto_HandleTalk_Closing). `this` is unused. */
#include "global.h"

extern "C" {

s32 FUN_00472580(void* self, PlayState* play) {
    if (Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING) {
        return 1;
    }
    return 0;
}
}
