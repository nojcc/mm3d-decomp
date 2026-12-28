/* armcc 5.04 b82 matched TU. */
/* LayoutProject (include/z3Dlayout.h), the layout project rom:/layout/Joker.mfpj. No zeldaret counterpart.
 * FUN_001988e8 tells whether an entry is loaded (its state 2). FUN_001512d4 and FUN_00161b6c hand an entry to the
 * functions that do the work; FUN_00161b6c's tail branch to FUN_00161b7c, the next function, is a NOP (armlink's
 * --branchnop).
 * FUN_0012d118 (0x12D118) frees the project's arrays and clears it. */
#include "global.h"
#include <string.h>

u16 LayoutProject::FindId(const char* name) {
    u16 i;

    for (i = 0; i < numNames; i++) {
        if (strcmp(names[i].name, name) == 0) {
            return i;
        }
    }
    return LAYOUT_ID_NONE;
}

int LayoutProject::FUN_001988e8(u16 id) {
    return entries[id].state == 2;
}

int LayoutProject::FUN_001512d4(u16 id, s32 arg) {
    if (id < numEntries) {
        return FUN_0012cebc(&entries[id], arg);
    }
    return 0;
}

void LayoutProject::FUN_00161b6c(u16 id) {
    FUN_00161b7c(&entries[id]);
}

extern "C" {
void FUN_0012d118(LayoutProject* self) {
    s32 i;

    if (self->entries != NULL) {
        for (i = 0; i < self->numEntries; i++) {
            FUN_0013bfd0(&self->entries[i]);
            self->entries[i].vfunc_10();
        }
        FUN_001dace8(self->heap, self->entries);
        self->entries = NULL;
    }
    if (self->names != NULL) {
        FUN_001dace8(self->heap, self->names);
        self->names = NULL;
    }
    if (self->groups != NULL) {
        FUN_001dace8(self->heap, self->groups);
        self->groups = NULL;
    }
    if (self->unk_28 != NULL) {
        FUN_001dace8(self->heap, self->unk_28);
        self->unk_28 = NULL;
    }
    self->numEntries = 0;
    self->numNames = 0;
    self->unk_14 = 0;
    self->unk_16 = 0;
    self->unk_18 = 0;
    self->heap = NULL;
    self->unk_30 = NULL;
    self->unk_34 = NULL;
}
}
