/* armcc 5.04 b82 matched TU. */
/* FUN_0061137c (0x61137C): the cell an entry leads to, by whether its kind is the one asked for; NULL when it leads
 * to none. FUN_006113d4 (0x6113D4): the cell an entry leads to, by whether its kind is the one asked for; NULL when
 * it leads to none. FUN_0061142c (0x61142C): the cell an entry leads to, by whether its kind is the one asked for;
 * NULL when it leads to none. FUN_00611484 (0x611484): the cell an entry leads to, by whether its kind is the one
 * asked for; NULL when it leads to none. Written from the game's code. */
#include "global.h"

typedef struct Unk61137CKind {
    /* 0x0 */ char unk_0[0x1];
    /* 0x1 */ u8 flags;
    /* 0x2 */ u8 kind;

    u8 GetKind() {
        return (flags & 1) ? flags : kind;
    }
} Unk61137CKind;

typedef struct Unk61137CEntry {
    /* 0x0 */ Unk61137CKind* kind;
    /* 0x4 */ char unk_4[0x4];
    /* 0x8 */ u8 other;
    /* 0x9 */ char unk_9[0x1];
    /* 0xA */ u8 same;
} Unk61137CEntry;

typedef struct Unk61137CCell {
    /* 0x00 */ char unk_00[0x18];
} Unk61137CCell; // size = 0x18

typedef struct Unk61137C {
    /* 0x000 */ char unk_000[0x2C0];
    /* 0x2C0 */ Unk61137CCell cells[1];
} Unk61137C;

typedef struct Unk6113D4Kind {
    /* 0x0 */ char unk_0[0x1];
    /* 0x1 */ u8 flags;
    /* 0x2 */ u8 kind;

    u8 GetKind() {
        return (flags & 1) ? flags : kind;
    }
} Unk6113D4Kind;

typedef struct Unk6113D4Entry {
    /* 0x0 */ Unk6113D4Kind* kind;
    /* 0x4 */ char unk_4[0x5];
    /* 0x9 */ u8 other;
    /* 0xA */ char unk_A[0x1];
    /* 0xB */ u8 same;
} Unk6113D4Entry;

typedef struct Unk6113D4Cell {
    /* 0x00 */ char unk_00[0x18];
} Unk6113D4Cell; // size = 0x18

typedef struct Unk6113D4 {
    /* 0x000 */ char unk_000[0x2C0];
    /* 0x2C0 */ Unk6113D4Cell cells[1];
} Unk6113D4;

typedef struct Unk61142CKind {
    /* 0x0 */ char unk_0[0x1];
    /* 0x1 */ u8 flags;
    /* 0x2 */ u8 kind;

    u8 GetKind() {
        return (flags & 1) ? flags : kind;
    }
} Unk61142CKind;

typedef struct Unk61142CEntry {
    /* 0x0 */ Unk61142CKind* kind;
    /* 0x4 */ char unk_4[0x8];
    /* 0xC */ u8 other;
    /* 0xD */ u8 same;
} Unk61142CEntry;

typedef struct Unk61142CCell {
    /* 0x00 */ char unk_00[0x18];
} Unk61142CCell; // size = 0x18

typedef struct Unk61142C {
    /* 0x000 */ char unk_000[0x2C0];
    /* 0x2C0 */ Unk61142CCell cells[1];
} Unk61142C;

typedef struct Unk611484Kind {
    /* 0x0 */ char unk_0[0x1];
    /* 0x1 */ u8 flags;
    /* 0x2 */ u8 kind;

    u8 GetKind() {
        return (flags & 1) ? flags : kind;
    }
} Unk611484Kind;

typedef struct Unk611484Entry {
    /* 0x0 */ Unk611484Kind* kind;
    /* 0x4 */ char unk_4[0xA];
    /* 0xE */ u8 other;
    /* 0xF */ u8 same;
} Unk611484Entry;

typedef struct Unk611484Cell {
    /* 0x00 */ char unk_00[0x18];
} Unk611484Cell; // size = 0x18

typedef struct Unk611484 {
    /* 0x000 */ char unk_000[0x2C0];
    /* 0x2C0 */ Unk611484Cell cells[1];
} Unk611484;

extern "C" {

void* FUN_0061137c(Unk61137C* self, Unk61137CEntry* entry, s32 kind) {
    if (entry->kind->GetKind() == kind) {
        if (entry->same != 0xFF) {
            return &self->cells[entry->same];
        }
    } else if (entry->other != 0xFF) {
        return &self->cells[entry->other];
    }
    return NULL;
}

void* FUN_006113d4(Unk6113D4* self, Unk6113D4Entry* entry, s32 kind) {
    if (entry->kind->GetKind() == kind) {
        if (entry->same != 0xFF) {
            return &self->cells[entry->same];
        }
    } else if (entry->other != 0xFF) {
        return &self->cells[entry->other];
    }
    return NULL;
}

void* FUN_0061142c(Unk61142C* self, Unk61142CEntry* entry, s32 kind) {
    if (entry->kind->GetKind() == kind) {
        if (entry->same != 0xFF) {
            return &self->cells[entry->same];
        }
    } else if (entry->other != 0xFF) {
        return &self->cells[entry->other];
    }
    return NULL;
}

void* FUN_00611484(Unk611484* self, Unk611484Entry* entry, s32 kind) {
    if (entry->kind->GetKind() == kind) {
        if (entry->same != 0xFF) {
            return &self->cells[entry->same];
        }
    } else if (entry->other != 0xFF) {
        return &self->cells[entry->other];
    }
    return NULL;
}
}
