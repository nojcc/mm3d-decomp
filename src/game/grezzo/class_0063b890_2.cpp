/* armcc 5.04 b82 NON_MATCHING. */
/* Unk63B890's constructor (0x5DE96C): reads its settings from the blocks of its data. Written from the game's code. */
#include "grezzo/class_0063b964.h"

#ifdef NON_MATCHING
// About 22 words off: the game keeps the last argument in r0 (0x5DE978).
Unk63B890::Unk63B890(void* arg1, s32 arg2, s32 arg3, void* arg4, s32 arg5) : target(NULL), started(false) {
    const Unk63B890Data* data = (const Unk63B890Data*)arg1;

    const Unk63B890ByteBlock* modeBlock = (const Unk63B890ByteBlock*)((const u8*)data + data->modeOffset);

    mode = modeBlock->value;

    const Unk63B890TimesBlock* times = (const Unk63B890TimesBlock*)((const u8*)data + data->timesOffset);

    next = times->next * 0.01f;
    last = times->last * 0.01f;
    interval = times->interval * 0.01f;
    const Unk63B890IndexBlock* targetBlock = (const Unk63B890IndexBlock*)((const u8*)data + data->targetOffset);

    target = FUN_005dfc54((void*)arg5, targetBlock->value);

    const Unk63B890CountBlock* countBlock = (const Unk63B890CountBlock*)((const u8*)data + data->countOffset);

    count = countBlock->value;

    const Unk63B890ByteBlock* flagBlock = (const Unk63B890ByteBlock*)((const u8*)data + data->unk_18);

    unk_05 = flagBlock->value;
}
#endif
