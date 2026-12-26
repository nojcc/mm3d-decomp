/* RVCT 4.1 b1049 matched TU. */
/* The constructors of the loading thread's tasks (include/sound/loader.h): Unk63B4E4 (0x1B5740), whose vtable address
 * point is 0x63B4E4, and Unk63B4F8 (0x1B5C88), which derives from it. No assert string names the classes. Written from
 * the game's code. */
#include "sound/loader.h"

Unk63B4E4::Unk63B4E4() : unk_04(0), unk_08(0), event(true), unk_14(0), unk_18(0) {
    FUN_0017a900(&event);
}
