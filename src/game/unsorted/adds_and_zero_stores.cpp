/* armcc 5.04 b82 matched TU. */
/* Adds, zeroing stores, and a nonzero test. No assert string names the file. */
#include "global.h"
#include "grezzo/anim_player_factories.h"
#include "grezzo/class_0063c740.h"
#include "unk_60b690.h"
#include "sound/player.h"

// The object at 0x6A40B0; 0x140064 stores a block and its size in it.
struct Unk6A40B0 {
    /* 0x0 */ void* block;
    /* 0x4 */ u32 size;
};

// FUN_001f202c (0x1F202C)
Unk1F202C::Unk1F202C() : unk_0(0), unk_4(0) {
}

// Not in the game: the linker put NOPs in place of its calls.
Unk1F202C::~Unk1F202C() {
}

extern "C" {

void FUN_00109554(char* self) {
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 8) = 0;
}

uint32_t FUN_00135ef4(char* self) {
    return *(uint32_t*)(self + 0) != 0;
}

u32 FUN_0015a78c(Unk60B690* self) {
    return self->unk_04 != NULL;
}

u32 FUN_0017c72c(Unk193F34* self) {
    return self->unk_0C.handle != NULL;
}

Unk17DE10* FUN_0017de10(Unk17DE10* self) {
    self->unk_0 = NULL;
    self->unk_4 = NULL;
    return self;
}

void FUN_001b5730(char* self) {
    *(uint32_t*)(self + 0) = 0;
    *(uint32_t*)(self + 4) = 0;
}

void FUN_0020af54(Model* model, Unk63BDE4* callback) {
    model->skeleton->limbCallback = callback;
}

u32 FUN_005d41dc(Unk193F34* self) {
    return self->unk_08.handle != NULL;
}

Unk63B5F4* FUN_005d4880(Unk17C7AC* self) {
    return &self->unk_0114;
}

void FUN_005d4ad4(Unk6A40B0* self) {
    self->block = NULL;
    self->size = 0;
}

Unk1B5E04* FUN_005d51fc(Unk19416C* self) {
    return &self->unk_124;
}

u32 FUN_005d5204(Unk19416C* self) {
    return self->unk_114 != NULL;
}

Unk1B5CD8* FUN_005db05c(Unk194B14* self) {
    return &self->unk_120;
}

u32 FUN_005db064(Unk194B14* self) {
    return self->unk_114 != NULL;
}

void FUN_005f23d8(char* self, uint32_t value) {
    char* p = *(char**)(self + 688);
    *(uint32_t*)(p + 388) = value;
}

void FUN_005f23e4(char* self, uint32_t value) {
    char* p = *(char**)(self + 696);
    *(uint32_t*)(p + 388) = value;
}

void FUN_005f23f0(char* self, uint32_t value) {
    char* p = *(char**)(self + 692);
    *(uint32_t*)(p + 388) = value;
}

void FUN_005f27bc(char* self, uint32_t value) {
    char* p = *(char**)(self + 700);
    *(uint32_t*)(p + 388) = value;
}

void FUN_00609d8c(char* self) {
    *(uint32_t*)(self + 0) = 0;
    *(uint32_t*)(self + 4) = 0;
}

char* FUN_0060fb2c(char* self) {
    return self + 116;
}

char* FUN_006109ac(char* self) {
    return self + 4;
}

char* FUN_00610a78(char* self) {
    return self + 72;
}

char* FUN_00610a80(char* self) {
    return self + 132;
}

char* FUN_00610ad8(char* self) {
    return self + 72;
}

char* FUN_00610ae0(char* self) {
    return self + 132;
}
}
