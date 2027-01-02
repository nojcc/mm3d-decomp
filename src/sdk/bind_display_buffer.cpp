/* RVCT 4.1 b1049 matched TU. */
/* FUN_00129288 (0x129288): makes the display buffer of a name the one at the current index, allocating it first when
 * there is none of that name; name 0 has none. Written from the game's code. */
#include "global.h"
#include "z3Dgfx.h"

extern "C" {

void FUN_00129288(u32 name) {
    NngxDisplayBuffer* buffer;

    for (buffer = gNngxState.displayBuffers[name % 32]; buffer != NULL; buffer = buffer->next) {
        if (buffer->name == name) {
            break;
        }
    }

    if (name != 0 && buffer == NULL) {
        buffer =
            D_006A3DB0 != NULL ? (NngxDisplayBuffer*)D_006A3DB0(0x10000, 0x100, 0, sizeof(NngxDisplayBuffer)) : NULL;
        buffer->data = NULL;
        buffer->format = 0;
        buffer->width = 0;
        buffer->height = 0;
        buffer->location = 0;
        buffer->next = NULL;
        buffer->name = name;

        NngxDisplayBuffer* prev = gNngxState.displayBuffers[name % 32];

        if (prev == NULL) {
            gNngxState.displayBuffers[name % 32] = buffer;
        } else if (prev->name > name) {
            buffer->next = prev;
            gNngxState.displayBuffers[name % 32] = buffer;
        } else {
            NngxDisplayBuffer* next;

            for (next = prev->next; next != NULL; prev = next, next = next->next) {
                if (next->name > name) {
                    prev->next = buffer;
                    buffer->next = next;
                    break;
                }
            }
            if (next == NULL) {
                prev->next = buffer;
            }
        }
    }

    gNngxState.unk_128[gNngxState.unk_124] = buffer;
}
}
