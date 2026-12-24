/* RVCT 4.1 b1049 matched TU. */
/* The graphics library: a list kept in order, and a wait with a limit (docs/sdk.md). No assert string names the file,
 * so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "grezzo/os_scoped_lock.h"
#include "unk_6a3e14.h"
#include "unk_7b2700.h"

extern "C" {
extern OsCriticalSection D_007B28B0;

s64 svcGetSystemTick(void);
void FUN_00123650(void); // 0x123650: waits for the GPU's event

// Adds a node before the first one with a larger unk_10, unless it is on the list already.
void FUN_001542a4(Unk6A3E14Node* node) {
    OsCriticalSection* lock = &D_007B28B0;

    FUN_00192be0(lock);
    if (node->prev != NULL || node->next != NULL || D_006A3E14.head == node) {
        FUN_00192c40(lock);
        return;
    }

    Unk6A3E14Node* other = D_006A3E14.head;

    if (other == NULL) {
        D_006A3E14.head = node;
        D_006A3E14.tail = node;
        node->prev = NULL;
        FUN_00192c40(lock);
        return;
    }
    for (; other != NULL; other = other->next) {
        if (other->unk_10 > node->unk_10) {
            node->prev = other->prev;
            node->next = other;
            if (other->prev == NULL) {
                D_006A3E14.head = node;
            } else {
                other->prev->next = node;
            }
            other->prev = node;
            FUN_00192c40(lock);
            return;
        }
    }
    D_006A3E14.tail->next = node;
    node->prev = D_006A3E14.tail;
    node->next = NULL;
    D_006A3E14.tail = node;
    FUN_00192c40(lock);
}

void FUN_00148a14(void) {
    s64 start = 0;

    if (D_007B2700.unk_178 != 0) {
        start = svcGetSystemTick();
    }
    for (;;) {
        if (!D_007B2700.unk_011) {
            return;
        }
        if (D_007B2700.unk_178 != 0 && D_007B2700.unk_178 < svcGetSystemTick() - start) {
            if (D_007B2700.unk_170 != NULL) {
                D_007B2700.unk_170();
            }
            return;
        }
        FUN_00123650();
    }
}
}
