/* armcc 5.04 b82 matched TU. */
/* Stores a function address, a float argument, or a halfword. No assert string names the file. */
#include "global.h"

extern "C" {

void FUN_003106b0(void);
void FUN_0046e618(void);
void FUN_0047f6b8(void);
void FUN_00481db4(void);
void FUN_00491c80(void);
void FUN_00528848(void);
void FUN_005703dc(void);
void ObjMure_CulledState(void);
void ObjWturn_Idle(void);
void ObjSwitch_EyeSwitchClosing(void);
void ObjSwitch_LargeFloorSwitchRiseUp(void);
void func_80ACF9A8(void);

void FUN_002ae8a4(char* self) {
    *(void**)(self + 592) = (void*)FUN_00528848;
}

void FUN_002d296c(char* self) {
    *(void**)(self + 504) = (void*)ObjMure_CulledState;
}

void FUN_0030c358(char* self) {
    *(void**)(self + 524) = (void*)FUN_005703dc;
}

void FUN_003dc0d4(char* self) {
    *(void**)(self + 504) = (void*)ObjWturn_Idle;
}

void FUN_003ec8fc(char* self) {
    *(void**)(self + 524) = (void*)ObjSwitch_EyeSwitchClosing;
}

void FUN_00416f38(char* self) {
    *(void**)(self + 524) = (void*)FUN_003106b0;
}

void FUN_00418618(char* self) {
    *(void**)(self + 524) = (void*)ObjSwitch_LargeFloorSwitchRiseUp;
}

void FUN_00425c54(char* self) {
    *(void**)(self + 552) = (void*)func_80ACF9A8;
}

void FUN_004afcdc(char* self) {
    *(void**)(self + 592) = (void*)FUN_0046e618;
}

void FUN_004e0218(char* self) {
    *(void**)(self + 592) = (void*)FUN_0046e618;
}

void FUN_004e3204(char* self) {
    *(void**)(self + 732) = (void*)FUN_0047f6b8;
}

void FUN_004e3a30(char* self) {
    *(void**)(self + 840) = (void*)FUN_00481db4;
}

void FUN_004e7ca4(char* self) {
    *(void**)(self + 3836) = (void*)FUN_00491c80;
}

void FUN_005d77d8(char* self, float value) {
    *(float*)(self + 260) = value;
}

void FUN_005d7874(char* self, float value) {
    *(float*)(self + 24) = value;
}

void FUN_005d7a04(char* self, float value) {
    *(float*)(self + 20) = value;
}

void FUN_005d7ec8(char* self, float value) {
    *(float*)(self + 16) = value;
}

void FUN_005d7f94(char* self, float value) {
    *(float*)(self + 12) = value;
}

void FUN_005d8114(char* self, float value) {
    *(float*)(self + 8) = value;
}

void FUN_005ec5b4(char* self, float value) {
    *(float*)(self + 20) = value;
}

void FUN_004eb9a8(char* self) {
    *(uint16_t*)(self + 0x2FE) = 1;
}

void FUN_004eb9b8(char* self) {
    *(uint16_t*)(self + 0x2FE) = 1;
}

void FUN_004eb9c8(char* self) {
    *(uint16_t*)(self + 0x2FE) = 1;
}

void FUN_004ebf80(char* self) {
    *(uint16_t*)(self + 0x2FE) = 1;
}

void FUN_004f5e84(char* self) {
    *(uint16_t*)(self + 0x2FE) = 1;
}

void FUN_004f5e94(char* self) {
    *(uint16_t*)(self + 0x2FE) = 1;
}

void FUN_004f5ea4(char* self) {
    *(uint16_t*)(self + 0x2FE) = 1;
}
}
