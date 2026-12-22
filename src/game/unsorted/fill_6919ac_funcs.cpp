/* armcc 5.04 b82 matched TU. */
/* FUN_001f45dc (0x1F45DC): fills the four function words of D_006919AC with FUN_001f5c78, FUN_001f6fdc, FUN_001f9c70
 * and FUN_001f8e28, then calls the first with its two arguments. Written from the game's code. */
#include "global.h"

typedef struct Unk6919AC {
    /* 0x0 */ void (*unk_0)(void* a, void* b);
    /* 0x4 */ void (*unk_4)(void);
    /* 0x8 */ void (*unk_8)(void);
    /* 0xC */ void (*unk_C)(void);
} Unk6919AC;

extern "C" {

extern Unk6919AC D_006919AC;
void FUN_001f5c78(void* a, void* b); // 0x1F5C78
void FUN_001f6fdc(void);             // 0x1F6FDC
void FUN_001f9c70(void);             // 0x1F9C70
void FUN_001f8e28(void);             // 0x1F8E28

void FUN_001f45dc(void* a, void* b) {
    D_006919AC.unk_0 = FUN_001f5c78;
    D_006919AC.unk_4 = FUN_001f6fdc;
    D_006919AC.unk_8 = FUN_001f9c70;
    D_006919AC.unk_C = FUN_001f8e28;
    FUN_001f5c78(a, b);
}
}
