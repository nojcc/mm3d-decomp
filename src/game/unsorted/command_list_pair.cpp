/* armcc 5.04 b82 matched TU. */
/* The pair of command lists of include/grezzo/unk_12522c.h. FUN_00115af8 (0x115AF8) records the pair's size and, the
 * first time, makes the two lists with storage for that size, unless flag and arg5 are both nonzero. FUN_0012522c
 * (0x12522C) submits the filled list: its commands are added to the bound list, or the filled list is run.
 * FUN_0012531c (0x12531C) ends the list being filled and records how much of it was used. FUN_00125404 (0x125404)
 * moves on to the other list. Written from the game's code. */
#include "grezzo/unk_12522c.h"
#include "global.h"

extern "C" {

void FUN_00115af8(Unk12522C* self, s32 size, s32 requestCount, u8 flag, s32 arg5) {
    self->unk_28 = 0x2AB0;
    self->size = size;
    self->requestCount = requestCount;
    self->maxUsed = 0;
    self->unk_30 = flag;

    if (!self->initialized) {
        self->unk_2C = arg5;
        if (!flag || arg5 == 0) {
            FUN_00136c28(0x207, &self->previousList);
            FUN_0011b050(2, self->lists);
            nngxBindCmdlist(self->lists[0]);
            FUN_0011ae00(self->size, self->requestCount);
            nngxBindCmdlist(self->lists[1]);
            FUN_0011ae00(self->size, self->requestCount);
            nngxBindCmdlist(self->previousList);
        }
        self->initialized = 1;
    }
}

void FUN_0012522c(Unk12522C* self) {
    if (self->unk_30) {
        u32 value;

        FUN_00136c28(0x208, &value);
        if (self->used > 0) {
            s32 size = self->unk_18 > 0 ? self->unk_18 : self->used;

            if (self->unk_2C) {
                FUN_001366cc((const u32*)self->start, size, self->unk_2C);
            } else {
                FUN_001367ac((const u32*)self->start, size);
            }
        }
    } else {
        FUN_00136c28(0x207, &self->previousList);
        if (self->unk_2C) {
            FUN_00136e30(self->lists[self->index], self->unk_10, self->used, self->unk_1C, self->unk_20, self->unk_28,
                         self->unk_2C);
        } else {
            FUN_0013735c(self->lists[self->index], self->unk_10, self->used, self->unk_1C, self->unk_20, self->unk_28);
        }
    }
}

void FUN_0012531c(Unk12522C* self) {
    if (self->unk_30) {
        u32 value;

        FUN_00136c28(0x208, &value);
        if (!self->unk_2C) {
            FUN_0012961c();
            FUN_00136c28(0x208, &value);
            nngxBindCmdlist(self->previousList);
        }
        self->used = value - self->start;
        self->unk_18 = 0;
        if (FUN_00132afc()) {
            value = FUN_00132b0c();
            self->unk_18 = value - self->start;
        }
        self->maxUsed = self->used > self->maxUsed ? self->used : self->maxUsed;
    } else {
        if (!self->unk_2C) {
            FUN_001486e4();
        }
        FUN_00129ad0(&self->unk_10, &self->used, &self->unk_1C, &self->unk_20);
        FUN_00136c28(0x206, &self->start);
        self->start += self->unk_10;
        FUN_00136e00(0x800);
        nngxBindCmdlist(self->previousList);
    }
}

void FUN_00125404(Unk12522C* self) {
    if (self->unk_30) {
        if (!self->unk_2C) {
            FUN_00136c28(0x207, &self->previousList);
            self->index = 1 - self->index;
            nngxBindCmdlist(self->lists[self->index]);
            FUN_00136b5c();
        }
        FUN_00136c28(0x208, &self->start);
        FUN_00132b1c(0x7FFFFFFF);
    } else {
        FUN_00136c28(0x207, &self->previousList);
        self->index = 1 - self->index;
        nngxBindCmdlist(self->lists[self->index]);
        FUN_00136b5c();
        FUN_00136e00(0x801);
        FUN_00129a44();
    }
}
}
