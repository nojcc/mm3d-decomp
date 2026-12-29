/* armcc 5.04 b82 NON_MATCHING. */
/* SfxStopMgr::StopByPosAndId (0x5B4D10): what mm calls AudioSfx_StopByPosAndId. ForEachSound is
 * inlined: the game calls the function it is given through a register (0x5B4DAC), as FUN_0015cd7c's walk of the players
 * does with its own (0x15CDE8). Written from the game's
 * code. */
#include "global.h"
#include "sound/iterator.h"
#include "sound/player.h"
#include "z3Daudio.h"

#ifdef NON_MATCHING
// Calls f with a handle to each player in the list.
template <class F> static inline F ForEachSound(Unk1C0280Sounds& sounds, F f) {
    typedef SoundList<Unk193F34, 0x10C>::Iterator Iterator;

    for (Iterator it(sounds.list.head.next); it != Iterator(&sounds.list.head);) {
        Unk193F34* player = (it++).Get();
        OcarinaMgrUnk00 sound;

        sound.owner = NULL;
        FUN_0017bf24(&sound, (OcarinaMgrUnk00Owner*)player);
        f((SeqPlayerHandle*)&sound);
        sound.FUN_00155014();
    }
    return f;
}

// About 34 words off: the game keeps the entry's address on the stack.
void SfxStopMgr::StopByPosAndId(u32 sfxId, Vec3f* pos) {
    s32 i;
    u32 bits = activeEntries;

    for (i = 0; i < 24; i++, bits >>= 1) {
        if (bits == 0) {
            break;
        }
        if (entries[i].pos == pos) {
            D_006A0DE4.stopped = false;
            D_006A0DE4.id = sfxId;
            for (s32 j = 0; j < 4; j++) {
                ForEachSound(entries[i].sounds[j], FUN_0014db3c);
            }
            if (D_006A0DE4.stopped) {
                FUN_001c0390(&entries[i], NULL);
                activeEntries &= ~(1 << i);
            }
        }
    }
}
#endif
