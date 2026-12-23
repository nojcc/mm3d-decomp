/* armcc 5.04 b82 matched TU. */
/* FUN_00412b74 (0x412B74): starts an entry's animation, to its last frame when the entry gives none. Written from the
 * game's code. */
#include "global.h"
#include "grezzo/class_0063a3b8.h"

struct Unk412B74 {
    /* 0x00 */ s32 animation;
    /* 0x04 */ f32 playSpeed;
    /* 0x08 */ f32 startFrame;
    /* 0x0C */ f32 endFrame;
    /* 0x10 */ u8 mode;
    /* 0x14 */ f32 morphFrames;
    /* 0x18 */ s16 objectId;
}; // size = 0x1C

static inline s32 GetFrameCount(ZARInfo* zarInfo, s32 index) {
    if (zarInfo != NULL) {
        CsabResource* csab = (CsabResource*)FUN_0022dd3c(zarInfo, index);

        if (csab != NULL) {
            return ((CsabAnim*)((char*)csab->file + csab->file->animOffset))->frameCount;
        }
    }
    return -1;
}

extern "C" {

void FUN_00412b74(PlayState* play, Unk63A3B8* skelAnime, Unk412B74* entries, s32 index) {
    Unk412B74* entry = &entries[index];
    f32 startFrame;
    f32 endFrame;
    ZARInfo* zarInfo = FUN_001e8010(entry->objectId, play);

    skelAnime->animZarInfo = zarInfo;
    endFrame = (entry->endFrame > 0.0f) ? entry->endFrame : GetFrameCount(zarInfo, entry->animation);
    startFrame = entry->startFrame;
    u8 mode = entry->mode;
    f32 playSpeed = entry->playSpeed;
    FUN_005a901c(skelAnime, entry->animation, startFrame, endFrame, startFrame, playSpeed, entry->morphFrames);
    skelAnime->mode = mode;
}
}
