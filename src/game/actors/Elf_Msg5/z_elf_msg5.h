// A fairy-message trigger. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Elf_Msg5/z_elf_msg5.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_ELF_MSG5_H
#define MM3D_Z_ELF_MSG5_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ElfMsg5;

typedef void (*ElfMsg5ActionFunc)(struct ElfMsg5*, PlayState*);

typedef struct ElfMsg5 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ElfMsg5ActionFunc actionFunc;
} ElfMsg5;

#ifdef __cplusplus
}
#endif

#endif
