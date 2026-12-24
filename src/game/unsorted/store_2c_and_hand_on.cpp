/* armcc 5.04 b82 matched TU. */
/* FUN_002234c0 (0x2234C0): keeps a skeleton's limb callback object and gives it to the model, when there is one.
 * 0x2166C0 calls it on the player's skelAnime. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_002234c0(SkelAnime* skelAnime, struct Unk63BDE4* callback) {
    skelAnime->limbCallback = callback;
    if (skelAnime->model != NULL) {
        FUN_0020af54(skelAnime->model, callback);
    }
}
}
