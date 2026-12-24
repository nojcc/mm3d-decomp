/* armcc 5.04 b82 matched TU. */
/* self plus a word, and a byte masked with a constant. No assert string names the file. */
#include "global.h"

// A file with the offset of its data, from its start, at +4 (FUN_00180420's).
struct Unk199584 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 dataOffset;
};

extern "C" {

uint32_t FUN_00126db0(char* self) {
    return *(uint8_t*)(self + 736) & 1;
}

char* FUN_00198bdc(char* self) {
    return self + *(uint32_t*)(self + 4);
}

char* FUN_0019900c(char* self) {
    return self + *(uint32_t*)(self + 52);
}

char* FUN_00199018(char* self) {
    return self + *(uint32_t*)(self + 60);
}

char* FUN_00199024(char* self) {
    return self + *(uint32_t*)(self + 44);
}

char* FUN_00199584(Unk199584* file) {
    return (char*)file + file->dataOffset;
}

char* FUN_001bd5ac(char* self) {
    return self + *(uint32_t*)(self + 12);
}

char* FUN_001bd780(char* self) {
    return self + *(uint32_t*)(self + 16);
}

char* FUN_001bd78c(char* self) {
    return self + *(uint32_t*)(self + 16);
}

char* FUN_001d1ff4(char* self) {
    return self + *(uint32_t*)(self + 16);
}

uint32_t FUN_0060a4b8(char* self) {
    return *(uint8_t*)(self + 25) & 1;
}

char* FUN_0060bbf8(char* self) {
    return self + *(uint32_t*)(self + 4);
}

char* FUN_0060c5a4(char* self) {
    return self + *(uint32_t*)(self + 36);
}

char* FUN_0060c5b0(char* self) {
    return self + *(uint32_t*)(self + 28);
}

char* FUN_0060c5bc(char* self) {
    return self + *(uint32_t*)(self + 20);
}

char* FUN_0060c718(char* self) {
    return self + *(uint32_t*)(self + 16);
}

char* FUN_0060c724(char* self) {
    return self + *(uint32_t*)(self + 16);
}

char* FUN_0060e9e8(char* self) {
    return self + *(uint32_t*)(self + 12);
}

char* FUN_0060ed70(char* self) {
    return self + *(uint32_t*)(self + 12);
}
}
