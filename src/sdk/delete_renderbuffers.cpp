/* RVCT 4.1 b1049 NON_MATCHING. */
/* The graphics library's renderbuffer delete, FUN_0061bd64 (0x61BD64): takes each name's renderbuffer off the list,
 * unbinds it from the framebuffers and frees it. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063bc70.h"
#include "unk_6a3a94.h"
#include "z3Dgfx.h"

extern "C" {

#ifdef NON_MATCHING
// About 86 words off: registers, and the order of the search.
void FUN_0061bd64(s32 count, void* namesArg) {
    u32* names = (u32*)namesArg;
    s32 i;
    s32 j;

    for (i = 0; i < count; i++) {
        if (names[i] != 0) {
            Unk6A3A94* state = D_006A3A94;
            Unk61BD64Renderbuffer* prev = NULL;
            Unk61BD64Renderbuffer* renderbuffer;
            Unk61BD64Framebuffer* framebuffer;

            for (renderbuffer = state->renderbuffers; renderbuffer != NULL;
                 prev = renderbuffer, renderbuffer = renderbuffer->next) {
                if (names[i] <= renderbuffer->image.name) {
                    break;
                }
            }
            if (renderbuffer == NULL || renderbuffer->image.name != names[i]) {
                continue;
            }
            if (prev == NULL) {
                state->renderbuffers = state->renderbuffers->next;
            } else {
                prev->next = renderbuffer->next;
            }
            if (state->boundRenderbuffer == renderbuffer) {
                state->boundRenderbuffer = NULL;
            }

            for (framebuffer = state->framebuffers; framebuffer != NULL; framebuffer = framebuffer->next) {
                for (j = 0; j < 2; j++) {
                    if (framebuffer->attachments[j].image == &renderbuffer->image) {
                        if (state->boundFramebuffer == framebuffer) {
                            *(u32*)D_006A44E4 |= 1;
                        }
                        framebuffer->attachments[j].image = NULL;
                        framebuffer->attachments[j].unk_0 = 0;
                        framebuffer->attachments[j].unk_4 = 0;
                        framebuffer->attachments[j].unk_8 = 0;
                    }
                }
            }

            if (renderbuffer->image.data != NULL && D_006A3DB4 != NULL) {
                D_006A3DB4(renderbuffer->image.location, 0x103, renderbuffer->image.name, renderbuffer->image.data);
            }
            if (D_006A3DB4 != NULL) {
                D_006A3DB4(0x10000, 0x100, 0, renderbuffer);
            }
        }
    }
    *(u32*)D_006A44E4 |= 1;
}
#endif
}
