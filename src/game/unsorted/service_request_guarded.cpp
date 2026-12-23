/* armcc 5.04 b82 matched TU. */
/* FUN_0013ef4c (0x13EF4C): when FUN_00154010's flag is set, sends GSPGPU_SaveVramSysArea's service request (svc 0x32)
 * on the handle FUN_00154264 returns and returns its result; otherwise the result 0x202BF8 (callers 0x12F9A8, 0x12FC58,
 * 0x5D0698). The game has a byte-identical copy at 0x13F164. Written from the game's code: no zeldaret counterpart. No
 * assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

s32 FUN_00154010(void);                   // 0x154010
char* FUN_00154264(void);                 // 0x154264
s32 GSPGPU_SaveVramSysArea(void* handle); // 0x1541A4

s32 FUN_0013ef4c(void) {
    if (!FUN_00154010()) {
        return 0x202BF8;
    }
    return GSPGPU_SaveVramSysArea(FUN_00154264());
}
}
