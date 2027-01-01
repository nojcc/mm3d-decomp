// The graphics library's lists of renderbuffers and framebuffers, as far as FUN_0061bd64 reads them. Nothing names the
// types.
#ifndef MM3D_UNK_6A3A94_H
#define MM3D_UNK_6A3A94_H

#include "types.h"

// An image's data: one of a texture's (FUN_00149370) or a renderbuffer's. A framebuffer can draw to either (0x1464D0).
typedef struct Unk149370 {
    /* 0x00 */ void* data;
    /* 0x04 */ void* unk_04; // a second allocation, freed as one from the heap in FCRAM (0x1493DC)
    /* 0x08 */ void* unk_08;
    /* 0x0C */ s32 width;
    /* 0x10 */ s32 height;
    /* 0x14 */ u32 format;
    /* 0x18 */ char unk_18[0x8];
    /* 0x20 */ u32 size;       // of data, in bytes
    /* 0x24 */ s32 unk_24[6];  // bits of red, green, blue, alpha or depth, stencil (0x1290D4, 0x129130)
    /* 0x3C */ u32 location;   // of data
    /* 0x40 */ u32 name;       // a list is sorted by it
} Unk149370;                   // size = 0x44

// A renderbuffer the graphics library made.
typedef struct Unk61BD64Renderbuffer {
    /* 0x00 */ Unk149370 image;
    /* 0x44 */ struct Unk61BD64Renderbuffer* next;
} Unk61BD64Renderbuffer;

typedef struct {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
    /* 0xC */ Unk149370* image;
} Unk61BD64Attachment;

// A framebuffer object, as far as this function reads it.
typedef struct Unk61BD64Framebuffer {
    /* 0x00 */ Unk61BD64Attachment attachments[2];
    /* 0x20 */ u32 name; // the list is sorted by it (0x1286F0)
    /* 0x24 */ struct Unk61BD64Framebuffer* next;
} Unk61BD64Framebuffer;

typedef struct {
    /* 0x0 */ Unk61BD64Framebuffer* framebuffers;
    /* 0x4 */ Unk61BD64Renderbuffer* renderbuffers;
    /* 0x8 */ Unk61BD64Framebuffer* boundFramebuffer;
    /* 0xC */ Unk61BD64Renderbuffer* boundRenderbuffer;
} Unk6A3A94;

extern "C" {
extern Unk6A3A94* D_006A3A94;             // 0x006A3A94
Unk61BD64Framebuffer* FUN_0013664c(void); // 0x13664C: makes one
void FUN_0015af78(s32 width, s32 height, u32 format, u32 arg3, u32 arg4, u32 arg5, Unk149370* image); // 0x15AF78
}

#endif
