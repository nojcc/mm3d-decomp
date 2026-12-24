/* armcc 5.04 b82 matched TU. */
/* Wrappers that add a constant to the first argument and tail-call. No assert string names the file. */
#include "global.h"
#include "grezzo/class_0063bc30.h"

extern "C" {

void FUN_005a9430(char* arg);

void FUN_00124dc0(Unk124DF0* self) {
    FUN_0017a900(&self->unk_0C);
}

void FUN_00155d7c(char* self) {
    FUN_0013c6ac((OsCriticalSection*)(self + 452));
}

void FUN_001cc85c(void* self) {
    FUN_0017a900((OsLightEvent*)((char*)self + 4));
}

void FUN_002d9370(char* self) {
    FUN_001fd148((SkelAnime*)(self + 504));
}

void FUN_002d94b0(char* self) {
    FUN_001fd148((SkelAnime*)(self + 504));
}

void FUN_002db72c(char* self) {
    FUN_001fd148((SkelAnime*)(self + 508));
}

void FUN_00324e48(char* self) {
    func_0048E654((void**)(self + 504));
}

void FUN_00327e7c(char* self) {
    FUN_001fd148((SkelAnime*)(self + 504));
}

void FUN_0038eb5c(char* self) {
    func_0048E654((void**)(self + 508));
}

void FUN_0038f23c(char* self) {
    func_0048E654((void**)(self + 508));
}

void FUN_0039a7a0(char* self) {
    FUN_001fd148((SkelAnime*)(self + 504));
}

void FUN_003b31f4(char* self) {
    func_0048E654((void**)(self + 504));
}

void FUN_003b4b7c(char* self) {
    func_0048E654((void**)(self + 508));
}

void FUN_003c7188(char* self) {
    func_0048E654((void**)(self + 504));
}

void FUN_003c7cf8(char* self) {
    FUN_005a9430(self + 504);
}

void FUN_003c8200(char* self) {
    func_0048E654((void**)(self + 596));
}

void FUN_0040384c(char* self) {
    FUN_001fd148((SkelAnime*)(self + 540));
}

void FUN_00414f1c(char* self) {
    FUN_004cfab0((SkelAnime*)(self + 580));
}

void FUN_0041f83c(char* self) {
    func_0048E654((void**)(self + 504));
}

void FUN_004248f4(char* self) {
    func_0048E654((void**)(self + 544));
}

void FUN_00450224(char* self) {
    FUN_00511728((void**)(self + 516));
}

void FUN_00450a18(char* self) {
    FUN_005a9430(self + 504);
}

void FUN_00458f9c(char* self) {
    FUN_001fd148((SkelAnime*)(self + 504));
}

void FUN_0045e168(char* self) {
    func_0048E654((void**)(self + 512));
}

void FUN_00464848(char* self) {
    func_0048E654((void**)(self + 544));
}

void FUN_0048865c(char* self) {
    func_0048E654((void**)(self + 504));
}

void FUN_0048e6d0(char* self) {
    FUN_00511728((void**)(self + 524));
}

void FUN_004a9428(char* self) {
    SkelAnime_Update((SkelAnime*)(self + 504));
}

void FUN_004b703c(char* self) {
    FUN_001fd148((SkelAnime*)(self + 504));
}

void FUN_004b7160(char* self) {
    FUN_001fd148((SkelAnime*)(self + 504));
}

void FUN_004b72d4(char* self) {
    FUN_001fd148((SkelAnime*)(self + 504));
}

void FUN_004b74f0(char* self) {
    FUN_001fd148((SkelAnime*)(self + 504));
}

void FUN_004c81e4(char* self) {
    func_0048E654((void**)(self + 608));
}

void FUN_0052d218(char* self) {
    func_0048E654((void**)(self + 504));
}

void FUN_00571060(char* self) {
    FUN_004cfab0((SkelAnime*)(self + 504));
}

void FUN_0057c440(char* self) {
    FUN_004cfab0((SkelAnime*)(self + 504));
}

// Sets a model's matrix (+0x18). The game's tail branch to FUN_001fe8a0, the next function, is a NOP
// (armlink's --branchnop).
void FUN_001fe898(void* model, MtxF* mtx) {
    FUN_001fe8a0((MtxF*)((char*)model + 0x18), mtx);
}

void FUN_005dcb24(char* self, MtxF* src) {
    FUN_001fe8a0((MtxF*)(self + 44), src);
}
}
