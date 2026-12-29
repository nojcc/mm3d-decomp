/* armcc 5.04 b82 matched TU. */
/* Zeroing stores and byte equality tests. No assert string names the file.
 * Unk17E3C4's constructor is 0x17E4A4, which FUN_00168400 calls on a new one (0x1684A8). */
#include "global.h"
#include "grezzo/class_0063b1dc.h"
#include "grezzo/class_0063c128.h"
#include "grezzo/class_0063c7e4.h"
#include "grezzo/class_0063d460.h"
#include "tha.h"
#include "unk_158448.h"
#include "unk_168600.h"

// An object the class at 0x63BDA0 keeps at +0x2B4, and the object 0x1320C4 sets up at +0x60.
struct Unk156B1C {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
};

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

u32 FUN_00146384(Unk63C7E4* self) {
    return self->movie.state == 5;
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

uint32_t FUN_0015a3dc(SfxPlayMgr* self) {
    return self->unk_6D4 == 0;
}

u32 FUN_0015ac18(Unk63C7E4* self) {
    return self->movie.state == 4;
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

Unk17E3C4::Unk17E3C4() {
    model = NULL;
    target = NULL;
    player = NULL;
}

void FUN_00194fb4(uint32_t* dst, uint32_t* src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void FUN_001cc1e0(char* self) {
    *(uint32_t*)self = 0;
    *(uint32_t*)(self + 4) = 0;
    *(uint32_t*)(self + 8) = 0;
}

// mm's Player_IsHoldingHookshot.
u32 FUN_0021b868(Player* self) {
    return self->heldItemAction == PLAYER_IA_HOOKSHOT;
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

void FUN_005d1df4(Unk63B1DC* self) {
    self->buffer = NULL;
    self->size = 0;
    self->pos = 0;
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
