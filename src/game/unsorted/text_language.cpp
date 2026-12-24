/* armcc 5.04 b82 matched TU. */
/* FUN_001356bc (0x1356BC): the number of the text language, from the system's region and language. No assert string
 * names the file, so the name is a placeholder. Written from the game's code. */
#include "global.h"

extern "C" {

u8 CFGU_GetSystemLanguage(void);

s32 FUN_001356bc(void) {
    s32 language = CFGU_GetSystemLanguage();

    switch (CFGU_SecureInfoGetRegion_ByValue()) {
        case 1: // USA
            if (language == 1) {
                return 1;
            }
            if (language == 2) {
                return 2;
            }
            if (language == 5) {
                return 3;
            }
            return 1;
        case 2: // Europe
            if (language == 1) {
                return 4;
            }
            if (language == 2) {
                return 6;
            }
            if (language == 3) {
                return 5;
            }
            if (language == 4) {
                return 8;
            }
            if (language == 5) {
                return 7;
            }
            return 4;
        case 4: // China
            return 10;
        case 5: // Korea
            return 13;
        case 6: // Taiwan
            if (language == 11) {
                return 11;
            }
            if (language == 1) {
                return 12;
            }
            return 11;
        case 0: // Japan
        case 3: // Australia
        default:
            return 0;
    }
}
}
