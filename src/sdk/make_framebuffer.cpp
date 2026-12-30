/* RVCT 4.1 b1049 matched TU. */
/* FUN_0013664c (0x13664C): allocates one of the graphics library's framebuffer objects and clears it. Written from the
 * game's code. */
#include "global.h"
#include "unk_6a3a94.h"
#include "z3Dgfx.h"

extern "C" {

Unk61BD64Framebuffer* FUN_0013664c(void) {
    Unk61BD64Framebuffer* framebuffer =
        D_006A3DB0 != NULL ? (Unk61BD64Framebuffer*)D_006A3DB0(0x10000, 0x100, 0, sizeof(Unk61BD64Framebuffer)) : NULL;

    if (framebuffer != NULL) {
        framebuffer->attachments[0].unk_0 = 0;
        framebuffer->attachments[0].unk_4 = 0;
        framebuffer->attachments[0].unk_8 = 0;
        framebuffer->attachments[0].image = NULL;
        framebuffer->attachments[1].unk_0 = 0;
        framebuffer->attachments[1].unk_4 = 0;
        framebuffer->attachments[1].unk_8 = 0;
        framebuffer->attachments[1].image = NULL;
        framebuffer->name = 0;
        framebuffer->next = NULL;
    }
    return framebuffer;
}
}
