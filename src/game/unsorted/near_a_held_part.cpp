/* armcc 5.04 b82 matched TU. */
/* FUN_004ebf90 (0x4EBF90): whether the part's owner holds another part near this one; counts up while it does.
 * FUN_004ec068 (0x4EC068): like FUN_004ebf90, for a held part of type 17. FUN_004f6618 (0x4F6618): like
 * FUN_004ebf90, for a held part under 40 high. FUN_004f690c (0x4F690C): like FUN_004ebf90, for a held part under 50
 * high. Written from the game's code. */
#include "global.h"

struct Unk4EBF90;
struct Unk4EBF90Owner;
struct Unk4EBF90Info {
    f32 Radius() {
        return radius * 0.01f;
    }

    /* 0x00 */ char unk_00[2];
    /* 0x02 */ u8 unk_2;
    /* 0x03 */ char unk_03[0x19];
    /* 0x1C */ s32 radius;
}; // size = 0x20

struct Unk4EBF90Owner {
    /* 0x0000 */ char unk_0000[0x495];
    /* 0x0495 */ u8 state;
    /* 0x0496 */ char unk_0496[0x4146];
    /* 0x45DC */ Unk4EBF90* target;
}; // size = 0x45E0

struct Unk4EBF90 {
    /* 0x000 */ char unk_000[0x24];
    /* 0x024 */ Vec3f pos;
    /* 0x030 */ char unk_030[0x258];
    /* 0x288 */ Unk4EBF90Owner* owner;
    /* 0x28C */ char unk_28C[4];
    /* 0x290 */ Unk4EBF90Info* info;
    /* 0x294 */ u8* unk_294;
    /* 0x298 */ char unk_298[0x6C];
    /* 0x304 */ s16 unk_304;
    /* 0x306 */ s16 unk_306;
    /* 0x308 */ u16 unk_308;
    /* 0x30A */ char unk_30A[2];
    /* 0x30C */ f32 unk_30C;
    /* 0x310 */ char unk_310[8];
    /* 0x318 */ f32 unk_318;
    /* 0x31C */ char unk_31C[0x12];
    /* 0x32E */ u8 unk_32E;
}; // size = 0x330

static inline f32 DistSq(Vec3f* a, Vec3f* b) {
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;
    return x * x + y * y + z * z;
}

static inline f32 DistSqFrom(Vec3f a, Vec3f* b) {
    f32 x = a.x - b->x;
    f32 y = a.y - b->y;
    f32 z = a.z - b->z;
    return x * x + y * y + z * z;
}

extern "C" {

void FUN_004ebf90(Unk4EBF90* self) {
    self->unk_308 |= 1;
    if (self->owner->state == 4) {
        Unk4EBF90* target = self->owner->target;
        if (target != self && target->unk_30C < 100.0f &&
            DistSq(&self->pos, &target->pos) < self->info->Radius() * self->info->Radius()) {
            self->unk_306 = 1;
            self->unk_318 += 0.01f;
            return;
        }
    }
    self->unk_306 = 0;
    if (self->unk_304 != 0) {
        self->unk_304--;
    }
}

void FUN_004ec068(Unk4EBF90* self) {
    self->unk_308 |= 1;
    if (self->owner->state == 4) {
        Unk4EBF90* target = self->owner->target;
        if (target != self && *target->unk_294 == 17 &&
            DistSqFrom(self->pos, &target->pos) < self->info->Radius() * self->info->Radius()) {
            self->unk_32E = 1;
            self->unk_306 = 1;
            self->unk_318 += 0.01f;
            return;
        }
    }
    self->unk_32E = self->info->unk_2;
    self->unk_306 = 0;
}

void FUN_004f6618(Unk4EBF90* self) {
    self->unk_308 |= 1;
    if (self->owner->state == 4) {
        Unk4EBF90* target = self->owner->target;
        if (target != self && target->unk_30C < 40.0f &&
            DistSq(&self->pos, &target->pos) < self->info->Radius() * self->info->Radius()) {
            self->unk_32E = 1;
            self->unk_306 = 1;
            self->unk_318 += 0.01f;
            return;
        }
    }
    self->unk_32E = self->info->unk_2;
    self->unk_306 = 0;
}

void FUN_004f690c(Unk4EBF90* self) {
    self->unk_308 |= 1;
    if (self->owner->state == 4) {
        Unk4EBF90* target = self->owner->target;
        if (target != self && target->unk_30C < 50.0f &&
            DistSq(&self->pos, &target->pos) < self->info->Radius() * self->info->Radius()) {
            self->unk_32E = 1;
            self->unk_306 = 1;
            self->unk_318 += 0.01f;
            return;
        }
    }
    self->unk_32E = self->info->unk_2;
    self->unk_306 = 0;
}
}
