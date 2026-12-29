/* RVCT 4.1 b1049 NON_MATCHING. */
/* The graphics library's framebuffer delete, FUN_0061bb88 (0x61BB88), beside the texture delete: takes each name's
 * framebuffer off the list, binds none if it was bound (0x1286F0, inlined) and frees it. Written from the game's code.
 */
#include "global.h"
#include "unk_6a3a94.h"
#include "z3Dgfx.h"

extern "C" {

#ifdef NON_MATCHING
// About 47 words off.
// The framebuffer bind, which the game also has on its own at 0x1286F0. It loads the flags' address on entry there.
static inline void BindFramebuffer(u32 name) {
    u32* flags = (u32*)D_006A44E4;
    Unk61BD64Framebuffer* framebuffer;

    if (D_006A3A94->boundFramebuffer->name == name) {
        return;
    }
    for (framebuffer = D_006A3A94->framebuffers; framebuffer != NULL; framebuffer = framebuffer->next) {
        if (name <= framebuffer->name) {
            break;
        }
    }
    if (framebuffer == NULL || framebuffer->name != name) {
        framebuffer = FUN_0013664c();
        framebuffer->next = NULL;
        framebuffer->name = name;
        if (D_006A3A94->framebuffers == NULL) {
            D_006A3A94->framebuffers = framebuffer;
        } else if (D_006A3A94->framebuffers->name > name) {
            framebuffer->next = D_006A3A94->framebuffers;
            D_006A3A94->framebuffers = framebuffer;
        } else {
            Unk61BD64Framebuffer* prev = D_006A3A94->framebuffers;
            Unk61BD64Framebuffer* next;

            for (next = prev->next; next != NULL; prev = next, next = next->next) {
                if (next->name > name) {
                    prev->next = framebuffer;
                    framebuffer->next = next;
                    break;
                }
            }
            if (next == NULL) {
                prev->next = framebuffer;
            }
        }
    }
    D_006A3A94->boundFramebuffer = framebuffer;
    *flags |= 1;
}

void FUN_0061bb88(s32 count, u32* names) {
    u32* flags = (u32*)D_006A44E4;
    s32 i;

    for (i = 0; i < count; i++) {
        if (names[i] != 0) {
            Unk61BD64Framebuffer* prev = NULL;
            Unk61BD64Framebuffer* framebuffer;

            for (framebuffer = D_006A3A94->framebuffers; framebuffer != NULL;
                 prev = framebuffer, framebuffer = framebuffer->next) {
                if (names[i] <= framebuffer->name) {
                    break;
                }
            }
            if (framebuffer == NULL || framebuffer->name != names[i]) {
                continue;
            }
            if (D_006A3A94->boundFramebuffer == framebuffer) {
                BindFramebuffer(0);
            }
            if (prev == NULL) {
                D_006A3A94->framebuffers = D_006A3A94->framebuffers->next;
            } else {
                prev->next = framebuffer->next;
            }
            if (framebuffer != NULL && D_006A3DB0.free != NULL) {
                D_006A3DB0.free(0x10000, 0x100, 0, framebuffer);
            }
        }
    }
    *flags |= 1;
}
#endif
}
