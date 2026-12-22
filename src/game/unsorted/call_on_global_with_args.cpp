/* armcc 5.04 b82 matched TU. */
/* FUN_00111078 (0x111078): calls FUN_0011f3ec on D_007B1558 with its two arguments. FUN_001cbb0c (0x1CBB0C): calls
 * FUN_001d0360 on D_007C1704 with its two arguments. FUN_001cbb20 (0x1CBB20): calls FUN_001d0404 on D_007C1704 with
 * its two arguments. FUN_001938f0 (0x1938F0): calls FUN_0019347c on D_007C1704 with its three arguments.
 * FUN_001d60d0 (0x1D60D0): calls FUN_001d96d0 on D_007C2D58 with its three arguments. FUN_00105afc (0x105AFC): calls
 * FUN_00108328 on D_007B2D30 with the word at +8 of D_0062BCA4. Written from the game's code. */
#include "global.h"

typedef struct Unk105AFCGlobal {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u32 unk_8;
} Unk105AFCGlobal;

extern "C" {

extern char D_007B1558;
void FUN_0011f3ec(void* self, u32 a, u32 b); // 0x11F3EC

void FUN_00111078(u32 a, u32 b) {
    FUN_0011f3ec(&D_007B1558, a, b);
}

extern char D_007C1704;
void FUN_001d0360(void* self, void* a, void* b); // 0x1D0360

void FUN_001cbb0c(void* a, void* b) {
    FUN_001d0360(&D_007C1704, a, b);
}

extern char D_007C1704;
void FUN_001d0404(void* self, void* a, void* b); // 0x1D0404

void FUN_001cbb20(void* a, void* b) {
    FUN_001d0404(&D_007C1704, a, b);
}

extern char D_007C1704;
void FUN_0019347c(void* self, void* a, void* b, void* c); // 0x19347C

void FUN_001938f0(void* a, void* b, void* c) {
    FUN_0019347c(&D_007C1704, a, b, c);
}

extern char D_007C2D58;
void FUN_001d96d0(void* self, void* a, void* b, void* c); // 0x1D96D0

void FUN_001d60d0(void* a, void* b, void* c) {
    FUN_001d96d0(&D_007C2D58, a, b, c);
}

extern Unk105AFCGlobal D_0062BCA4;
extern char D_007B2D30;
void FUN_00108328(void* self, u32 value); // 0x108328

void FUN_00105afc(void) {
    FUN_00108328(&D_007B2D30, D_0062BCA4.unk_8);
}
}
