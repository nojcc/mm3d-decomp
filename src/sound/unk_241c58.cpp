/* RVCT 4.1 b1049 matched TU. */
/* Unk241C58's constructor (0x241C58; include/sound/unk_7b2e70.h) clears both words. FUN_005d8280 and the static
 * initialiser at 0x61B1C8 hand its address to __aeabi_vec_ctor_nocookie_nodtor. Written from the game's code. */
#include "sound/unk_7b2e70.h"

Unk241C58::Unk241C58() {
    *this = Unk241C58(NULL, NULL);
}
