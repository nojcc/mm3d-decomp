/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/audio/code_8019AF00.c.
 * OcarinaMgr::FUN_005a0754 is mm's AudioOcarina_StartForSongCheck, with its state in the manager. MM3D's: the loop ends
 * before OCARINA_SONG_ZELDAS_LULLABY (0x5A07DC). */
#include "z3Docarina.h"
#include "global.h"

#ifdef NON_MATCHING
// 2 words off: the game saves one register fewer (0x5A0754).
void OcarinaMgr::FUN_005a0754(u32 ocarinaFlags, u8 start) {
    u8 songIndex;
    u8 j;

    FUN_0012be74(ocarinaFlags);
    unk_90 = 8;
    unk_91 = start;

    for (songIndex = 0; songIndex < OCARINA_SONG_ZELDAS_LULLABY; songIndex++) {
        for (j = 0; j < start;) {
            if (D_006A1886[songIndex][unk_A8[songIndex]].pitch != OCARINA_PITCH_NONE) {
                j++;
            }
            unk_A8[songIndex]++;
        }

        if (D_006A1886[songIndex][unk_A8[songIndex]].pitch == OCARINA_PITCH_NONE) {
            unk_A8[songIndex]++;
        }
    }
}
#endif
