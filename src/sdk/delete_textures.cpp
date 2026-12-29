/* RVCT 4.1 b1049 NON_MATCHING. */
/* The graphics library's texture delete, FUN_0061bd64 (0x61BD64): takes each name's texture off the list, unbinds it
 * from the framebuffers and frees it. Written from the game's code. */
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
            Unk61BD64Texture* prev = NULL;
            Unk61BD64Texture* texture;
            Unk61BD64Framebuffer* framebuffer;

            for (texture = state->textures; texture != NULL; prev = texture, texture = texture->next) {
                if (names[i] <= texture->name) {
                    break;
                }
            }
            if (texture == NULL || texture->name != names[i]) {
                continue;
            }
            if (prev == NULL) {
                state->textures = state->textures->next;
            } else {
                prev->next = texture->next;
            }
            if (state->boundTexture == texture) {
                state->boundTexture = NULL;
            }

            for (framebuffer = state->framebuffers; framebuffer != NULL; framebuffer = framebuffer->next) {
                for (j = 0; j < 2; j++) {
                    if (framebuffer->attachments[j].texture == texture) {
                        if (state->boundFramebuffer == framebuffer) {
                            *(u32*)D_006A44E4 |= 1;
                        }
                        framebuffer->attachments[j].texture = NULL;
                        framebuffer->attachments[j].unk_0 = 0;
                        framebuffer->attachments[j].unk_4 = 0;
                        framebuffer->attachments[j].unk_8 = 0;
                    }
                }
            }

            if (texture->data != NULL && D_006A3DB0.free != NULL) {
                D_006A3DB0.free(texture->location, 0x103, texture->name, texture->data);
            }
            if (D_006A3DB0.free != NULL) {
                D_006A3DB0.free(0x10000, 0x100, 0, texture);
            }
        }
    }
    *(u32*)D_006A44E4 |= 1;
}
#endif
}
