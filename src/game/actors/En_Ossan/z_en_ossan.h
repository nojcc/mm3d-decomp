// The Curiosity Shop and Trading Post clerks. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ossan/z_en_ossan.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_OSSAN_H
#define MM3D_Z_EN_OSSAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnOssan;

typedef void (*EnOssanBlinkFunc)(struct EnOssan*);

typedef struct EnOssan {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x9F6];
    /* 0xBEE */ s16 blinkTimer;
    /* 0xBF0 */ EnOssanBlinkFunc blinkFunc;
} EnOssan;

void EnOssan_Blink(EnOssan* self); // 0x29A8C0

#ifdef __cplusplus
}
#endif

#endif
