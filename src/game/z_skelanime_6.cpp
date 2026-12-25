/* armcc 5.04 b82 matched TU. */
/* SkelAnime's one-instruction accessors, which the linker puts in place of every call (symbols/removed.csv). The names
 * are ours. */
#include "global.h"

extern "C" {

f32 SkelAnime_GetPlaySpeed(SkelAnime* skelAnime) {
    return skelAnime->playSpeed;
}

void SkelAnime_SetCurFrame(SkelAnime* skelAnime, f32 curFrame) {
    skelAnime->curFrame = curFrame;
}

f32 SkelAnime_GetStartFrame(SkelAnime* skelAnime) {
    return skelAnime->startFrame;
}

f32 SkelAnime_GetEndFrame(SkelAnime* skelAnime) {
    return skelAnime->endFrame;
}
}
