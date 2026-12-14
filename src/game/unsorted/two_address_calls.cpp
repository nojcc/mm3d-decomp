/* armcc 5.04 b82 matched TU. */
/* Passes two addresses and two small constants. No assert string names the file. */
#include "global.h"

extern "C" {

void FUN_00100394(void* data, void (*fn)(void), uint32_t count, uint32_t mode);
void FUN_001007a8(void* data, void (*fn)(void), uint32_t count, uint32_t mode);

void FUN_001c4514(void);
void FUN_00593170(void);
void FUN_005a08c8(void);
void FUN_005c713c(void);
void FUN_005eaec0(void);
void FUN_00609628(void);
void FUN_00609e2c(void);
void FUN_00609e5c(void);

extern char D_00774164;
extern char D_0077500C;
extern char D_0079BBCC;
extern char D_0079C518;
extern char D_0079C8CC;
extern char D_0079CEC0;
extern char D_007BFF44;
extern char debrisEffects[];

void FUN_00241c78(void) {
    FUN_00100394(&D_0079C8CC, FUN_005eaec0, 0x2C, 0x2);
}

void FUN_00241c94(void) {
    FUN_00100394(&D_0079CEC0, FUN_001c4514, 0x204, 0x2);
}

void FUN_00241cb0(void) {
    FUN_00100394(&D_007BFF44, FUN_005c713c, 0x4, 0x3);
}

void FUN_006189d8(void) {
    FUN_001007a8(&D_0079BBCC, FUN_00593170, 0x14, 0x10);
}

void FUN_00618e54(void) {
    FUN_001007a8(&D_0077500C, FUN_005a08c8, 0x68, 0x4);
}

void FUN_00618f64(void) {
    FUN_001007a8(&D_0079C518, FUN_00609e2c, 0x20, 0xC);
}

void FUN_006191a0(void) {
    FUN_001007a8(&D_00774164, FUN_00609628, 0x44, 0x32);
}

void FUN_006191bc(void) {
    FUN_001007a8(&debrisEffects, FUN_00609e5c, 0x28, 0x19);
}
}
