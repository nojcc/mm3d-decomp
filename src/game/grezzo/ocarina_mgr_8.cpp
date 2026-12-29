/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/audio/code_8019AF00.c.
 * OcarinaMgr::FUN_005a0364 (0x5A0364) is mm's AudioOcarina_TerminaWallGenerateNotes, with
 * AudioOcarina_MapSongFromPitchToButton and AudioOcarina_TerminaWallValidateNotes inlined. */
#include "z3Docarina.h"
#include "global.h"

#ifdef NON_MATCHING
// About 99 words off.
static inline void AudioOcarina_MapSongFromPitchToButton(u8 noteSongIndex, u8 buttonSongIndex, u8 numButtons) {
    u8 buttonSongPos = 0;
    u8 noteSongPos = 0;
    u8 pitch;

    while ((buttonSongPos < numButtons) && (noteSongPos < 16)) {
        pitch = D_006A1886[noteSongIndex][noteSongPos++].pitch;

        if (pitch != OCARINA_PITCH_NONE) {
            D_006A2AF6[buttonSongIndex].buttonIndex[buttonSongPos++] = D_006A2AE6[pitch];
        }
    }

    D_006A2AF6[buttonSongIndex].numButtons = numButtons;
}

static inline s32 AudioOcarina_TerminaWallValidateNotes(u8 songIndex, u8 maxSongIndex) {
    u8 curSongIndex;
    u8 j;
    u8 k;

    for (curSongIndex = 0; curSongIndex < maxSongIndex; curSongIndex++) {
        if (D_0062791C[curSongIndex]) {
            for (j = 0; j < (9 - D_006A2AF6[curSongIndex].numButtons); j++) {
                for (k = 0; (k < D_006A2AF6[curSongIndex].numButtons) && ((k + j) < 8) &&
                            (D_006A2AF6[curSongIndex].buttonIndex[k] == D_006A2AF6[songIndex].buttonIndex[(k + j)]);
                     k++) {
                    continue;
                }

                if (k == D_006A2AF6[curSongIndex].numButtons) {
                    return -1;
                }
            }
        }
    }

    return 0;
}

void OcarinaMgr::FUN_005a0364(void) {
    OcarinaNote* ocarinaNote;
    u8 randomButtonIndex;
    u8 i;
    u8 j;

    do {
        i = 0;
        if (unk_1C4++ % 2) {
            j = 0;

            for (; i < 8; i++) {
                randomButtonIndex = Rand_Next() % ARRAY_COUNT(D_006A1880);
                D_006A1886[OCARINA_SONG_TERMINA_WALL][j].pitch = D_006A1880[randomButtonIndex];
                D_006A1886[OCARINA_SONG_TERMINA_WALL][j].length = 19;
                D_006A1886[OCARINA_SONG_TERMINA_WALL][j].volume = 80;
                D_006A1886[OCARINA_SONG_TERMINA_WALL][j].vibrato = 0;
                D_006A1886[OCARINA_SONG_TERMINA_WALL][j].bend = 0;
                j++;
                D_006A1886[OCARINA_SONG_TERMINA_WALL][j].pitch = OCARINA_PITCH_NONE;
                D_006A1886[OCARINA_SONG_TERMINA_WALL][j].length = 3;
                D_006A1886[OCARINA_SONG_TERMINA_WALL][j].volume = 0;
                D_006A1886[OCARINA_SONG_TERMINA_WALL][j].vibrato = 0;
                D_006A1886[OCARINA_SONG_TERMINA_WALL][j].bend = 0;
                j++;
            }

            D_006A1886[OCARINA_SONG_TERMINA_WALL][j - 2].length = 90;
            D_006A1886[OCARINA_SONG_TERMINA_WALL][j - 1].length = 22;
            D_006A1886[OCARINA_SONG_TERMINA_WALL][j + 1].pitch = OCARINA_PITCH_NONE;
            D_006A1886[OCARINA_SONG_TERMINA_WALL][j + 1].length = 0;
            AudioOcarina_MapSongFromPitchToButton(OCARINA_SONG_TERMINA_WALL, OCARINA_SONG_TERMINA_WALL, 8);
        } else {
            j = Rand_Next() % ARRAY_COUNT(D_006A2BCE);
            ocarinaNote = D_006A2BCE[j];

            for (; ocarinaNote[i].length != 0; i++) {
                D_006A1886[OCARINA_SONG_TERMINA_WALL][i] = ocarinaNote[i];
            }

            D_006A1886[OCARINA_SONG_TERMINA_WALL][i].pitch = OCARINA_PITCH_NONE;
            D_006A1886[OCARINA_SONG_TERMINA_WALL][i].length = 0;
            AudioOcarina_MapSongFromPitchToButton(OCARINA_SONG_TERMINA_WALL, OCARINA_SONG_TERMINA_WALL, D_006A3570[j]);
        }
    } while (AudioOcarina_TerminaWallValidateNotes(OCARINA_SONG_TERMINA_WALL, OCARINA_SONG_TERMINA_WALL) != 0);
}
#endif
