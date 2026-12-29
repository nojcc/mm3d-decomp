// The graphics library's lists of textures and framebuffers, as far as FUN_0061bd64 reads them. Nothing names the
// types.
#ifndef MM3D_UNK_6A3A94_H
#define MM3D_UNK_6A3A94_H

#include "types.h"

// A texture the graphics library made, as far as this function reads it.
typedef struct Unk61BD64Texture {
    /* 0x00 */ void* data;
    /* 0x04 */ char unk_04[0x38];
    /* 0x3C */ u32 location;
    /* 0x40 */ u32 name; // the list is sorted by it
    /* 0x44 */ struct Unk61BD64Texture* next;
} Unk61BD64Texture;

typedef struct {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
    /* 0xC */ Unk61BD64Texture* texture;
} Unk61BD64Attachment;

// A framebuffer object, as far as this function reads it.
typedef struct Unk61BD64Framebuffer {
    /* 0x00 */ Unk61BD64Attachment attachments[2];
    /* 0x20 */ u32 name; // the list is sorted by it (0x1286F0)
    /* 0x24 */ struct Unk61BD64Framebuffer* next;
} Unk61BD64Framebuffer;

typedef struct {
    /* 0x0 */ Unk61BD64Framebuffer* framebuffers;
    /* 0x4 */ Unk61BD64Texture* textures;
    /* 0x8 */ Unk61BD64Framebuffer* boundFramebuffer;
    /* 0xC */ Unk61BD64Texture* boundTexture;
} Unk6A3A94;

extern "C" {
extern Unk6A3A94* D_006A3A94;             // 0x006A3A94
Unk61BD64Framebuffer* FUN_0013664c(void); // 0x13664C: makes one
}

#endif
