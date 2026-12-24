/* armcc 5.04 b82 matched TU. */
/* Zeroing stores and byte equality tests. No assert string names the file. */
#include "global.h"
#include "grezzo/class_0063c128.h"
#include "grezzo/class_0063d460.h"
#include "tha.h"

// An object the class at 0x63BDA0 keeps at +0x2B4, and the object 0x1320C4 sets up at +0x60.
struct Unk156B1C {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
};

struct Unk168600Entry {
    /* 0x0 */ void* unk_0;
    /* 0x4 */ s32 id;
};

// The first of the two loaders FUN_0014ed64 makes. FUN_001682a8 fills it in from the archive of an object.
struct Unk168600 {
    /* 0x00 */ void* unk_00;
    /* 0x04 */ void* unk_04;
    /* 0x08 */ s32 count;
    /* 0x0C */ ZARInfo* zarInfo;
    /* 0x10 */ void* cmb;
    /* 0x14 */ void* unk_14[3];
    /* 0x20 */ Unk168600Entry entries[4]; // FUN_00168400 adds one for each new id
}; // size = 0x40

extern "C" {

void FUN_00109564(char* self) {
    *(uint32_t*)self = 0;
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 8) = 0;
    *(uint32_t*)(self + 12) = 0;
}

void FUN_00125d3c(Unk63C128* self) {
    self->unk_04 = 0;
    self->unk_08 = 0;
    self->unk_0C = 0;
    self->unk_10 = 0;
}

void FUN_00138d64(char* self) {
    *(uint32_t*)self = 0;
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 8) = 0;
    *(uint32_t*)(self + 12) = 0;
}

void FUN_001393b8(TwoHeadArena* tha) {
    tha->size = 0;
    tha->start = NULL;
    tha->head = NULL;
    tha->tail = NULL;
}

void FUN_0014554c(Unk63D460* self) {
    self->unk_04 = 0;
    self->unk_08 = 0;
    self->unk_0C = 0;
    self->unk_10 = 0;
}

uint32_t FUN_00146384(char* self) {
    return *(uint8_t*)(self + 12) == 5;
}

void FUN_00155d54(char* self) {
    *(uint32_t*)(self + 56) = 0;
    *(uint32_t*)(self + 60) = 0;
    *(uint32_t*)(self + 64) = 0;
}

void FUN_00155d68(char* self) {
    *(uint32_t*)(self + 56) = 0;
    *(uint32_t*)(self + 60) = 0;
    *(uint32_t*)(self + 64) = 0;
}

void FUN_00156b1c(Unk156B1C* self) {
    self->unk_04 = 0;
    self->unk_00 = 0;
    self->unk_10 = 0;
    self->unk_0C = 0;
    self->unk_08 = 0;
}

uint32_t FUN_0015a3dc(char* self) {
    return *(uint8_t*)(self + 1748) == 0;
}

uint32_t FUN_0015ac18(char* self) {
    return *(uint8_t*)(self + 12) == 4;
}

Unk168600* FUN_00168600(Unk168600* self) {
    self->unk_00 = NULL;
    self->unk_04 = NULL;
    self->count = 0;
    self->zarInfo = NULL;
    self->cmb = NULL;
    self->unk_14[0] = NULL;
    self->unk_14[1] = NULL;
    self->unk_14[2] = NULL;
    self->entries[0].unk_0 = NULL;
    self->entries[0].id = 0;
    self->entries[1].unk_0 = NULL;
    self->entries[1].id = 0;
    self->entries[2].unk_0 = NULL;
    self->entries[2].id = 0;
    self->entries[3].unk_0 = NULL;
    self->entries[3].id = 0;
    return self;
}

void FUN_0017e4a4(char* self) {
    *(uint32_t*)self = 0;
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 8) = 0;
}

void FUN_00194fb4(uint32_t* dst, uint32_t* src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void* FUN_001b8b28(void* p) {
    char* self = (char*)p;
    *(uint32_t*)self = 0;
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 8) = 0;
    return p;
}

void FUN_001cc1e0(char* self) {
    *(uint32_t*)self = 0;
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 8) = 0;
}

uint32_t FUN_0021b868(char* self) {
    return *(uint8_t*)(self + 507) == 13;
}

void FUN_003b8420(char* self) {
    *(uint32_t*)self = 0;
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 8) = 0;
    *(uint32_t*)(self + 12) = 0;
}

void FUN_003b8738(char* self) {
    *(uint32_t*)self = 0;
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 8) = 0;
    *(uint32_t*)(self + 12) = 0;
    *(uint32_t*)(self + 16) = 0;
    *(uint32_t*)(self + 20) = 0;
}

void FUN_003b8830(char* self) {
    *(uint32_t*)self = 0;
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 8) = 0;
    *(uint32_t*)(self + 12) = 0;
    *(uint32_t*)(self + 16) = 0;
}

void FUN_003b8888(char* self) {
    *(uint32_t*)self = 0;
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 8) = 0;
    *(uint32_t*)(self + 12) = 0;
    *(uint32_t*)(self + 16) = 0;
}

void FUN_0059e004(char* self) {
    *(uint32_t*)self = 0;
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 8) = 0;
    *(uint32_t*)(self + 12) = 0;
    *(uint32_t*)(self + 16) = 0;
    *(uint32_t*)(self + 20) = 0;
}

void FUN_005b5160(char* self) {
    *(uint32_t*)self = 0;
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 8) = 0;
    *(uint32_t*)(self + 12) = 0;
    *(uint32_t*)(self + 16) = 0;
}

void FUN_005d1df4(char* self) {
    *(uint32_t*)(self + 20) = 0;
    *(uint32_t*)(self + 24) = 0;
    *(uint32_t*)(self + 28) = 0;
}

void FUN_00607748(char* self) {
    *(uint32_t*)(self + 48) = 0;
    *(uint32_t*)(self + 52) = 0;
    *(uint32_t*)(self + 56) = 0;
}

uint32_t FUN_00613e54(char* self) {
    return *(uint8_t*)(self + 388) == 3;
}

void FUN_0061872c(char* self) {
    *(uint32_t*)self = 0;
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 8) = 0;
}
}
