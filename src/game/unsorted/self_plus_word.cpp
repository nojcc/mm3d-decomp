/* armcc 5.04 b82 matched TU. */
/* self plus a word, and a byte masked with a constant. No assert string names the file. */
#include "sdk/sound_archive.h"

// A file with the offset of its data, from its start, at +4 (FUN_00180420's).
struct Unk199584 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 dataOffset;
};

extern "C" {

uint32_t FUN_00126db0(char* self) {
    return *(uint8_t*)(self + 736) & 1;
}

void* FUN_00198bdc(Unk198BE8* self) {
    return (char*)self + self->table04Offset;
}

Unk1BD4CCTable* FUN_0019900c(Unk1BD4CC* self) {
    return (Unk1BD4CCTable*)((char*)self + self->table2Offset);
}

Unk1BD4CCTable* FUN_00199018(Unk1BD4CC* self) {
    return (Unk1BD4CCTable*)((char*)self + self->table3COffset);
}

Unk1BD4CCTable* FUN_00199024(Unk1BD4CC* self) {
    return (Unk1BD4CCTable*)((char*)self + self->table4Offset);
}

char* FUN_00199584(Unk199584* file) {
    return (char*)file + file->dataOffset;
}

char* FUN_001bd5ac(char* self) {
    return self + *(uint32_t*)(self + 12);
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

Unk1BD4CCTable* FUN_0060c5a4(Unk1BD4CC* self) {
    return (Unk1BD4CCTable*)((char*)self + self->table6Offset);
}

Unk1BD4CCTable* FUN_0060c5b0(Unk1BD4CC* self) {
    return (Unk1BD4CCTable*)((char*)self + self->table5Offset);
}

Unk1BD4CCTable* FUN_0060c5bc(Unk1BD4CC* self) {
    return (Unk1BD4CCTable*)((char*)self + self->tableOffset);
}

char* FUN_0060e9e8(char* self) {
    return self + *(uint32_t*)(self + 12);
}

char* FUN_0060ed70(char* self) {
    return self + *(uint32_t*)(self + 12);
}
}
