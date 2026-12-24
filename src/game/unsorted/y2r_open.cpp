/* armcc 5.04 b82 matched TU. */
/* FUN_001512fc (0x1512FC): opens the color conversion service, turns its end interrupt on and clears the event it
 * signals. No assert string names the file, so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/error.h"

__svc(0x19) s32 UnkY2rOpen_ClearEvent(u32 handle);

extern "C" {
extern char D_006A4080;         // the service's session
extern const char D_0061FC8C[]; // "y2r:u"
extern u32 D_00656760;          // the event of a transfer's end

void y2rInit(u32* handle, const char* name);
void FUN_001637f4(bool enable);
void Y2RU_GetTransferEndEvent_ToEvent(u32* handle);

void FUN_001512fc(void) {
    y2rInit((u32*)&D_006A4080, D_0061FC8C);
    FUN_001637f4(true);
    Y2RU_GetTransferEndEvent_ToEvent(&D_00656760);
    Sdk_FatalIfFailed(UnkY2rOpen_ClearEvent(D_00656760));
}
}
