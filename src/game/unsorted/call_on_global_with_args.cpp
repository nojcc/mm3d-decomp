/* armcc 5.04 b82 matched TU. */
/* FUN_00111078 (0x111078): calls FUN_0011f3ec on D_007B1558 with its two arguments. FUN_001cbb0c (0x1CBB0C): calls
 * FUN_001d0360 on D_007C1704 with its two arguments. FUN_001cbb20 (0x1CBB20): calls FUN_001d0404 on D_007C1704 with
 * its two arguments. FUN_001938f0 (0x1938F0): calls FUN_0019347c on D_007C1704 with its three arguments.
 * FUN_001d60d0 (0x1D60D0): calls FUN_001d96d0 on D_007C2D58 with its three arguments. FUN_00105afc (0x105AFC): calls
 * FUN_00108328 on D_007B2D30 with the service name at +8 of D_0062BCA4. FUN_001cbafc (0x1CBAFC): calls FUN_001c1628
 * on D_007C1704 with its two arguments. Written from the game's code. */
#include "global.h"
#include "sdk/sound.h"
#include "unk_7b1558.h"

typedef struct Unk105AFCGlobal {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ const char* serviceName;
} Unk105AFCGlobal;

extern "C" {

void FUN_0011f3ec(void* self, u32 a, u32 b); // 0x11F3EC

void FUN_00111078(u32 a, u32 b) {
    FUN_0011f3ec(&D_007B1558, a, b);
}

void FUN_001cbafc(s32 i, f32 value) {
    FUN_001c1628(&D_007C1704, i, value);
}

void FUN_001cbb0c(s32 i, Unk1D6628* effect) {
    FUN_001d0360(&D_007C1704, i, effect);
}

void FUN_001cbb20(s32 i, Unk1D6780* effect) {
    FUN_001d0404(&D_007C1704, i, effect);
}

void FUN_001938f0(s32 i, SoundMixFunc func, void* arg) {
    FUN_0019347c(&D_007C1704, i, func, arg);
}

extern char D_007C2D58;
void FUN_001d96d0(void* self, void* a, void* b, void* c); // 0x1D96D0

void FUN_001d60d0(void* a, void* b, void* c) {
    FUN_001d96d0(&D_007C2D58, a, b, c);
}

extern Unk105AFCGlobal D_0062BCA4;
extern char D_007B2D30;
void FUN_00108328(void* self, const char* serviceName); // 0x108328: hands the name to srvGetServiceHandle

void FUN_00105afc(void) {
    FUN_00108328(&D_007B2D30, D_0062BCA4.serviceName);
}
}
