// A spot where Tatl speaks up. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Elf_Msg6/z_elf_msg6.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_ELF_MSG6_H
#define MM3D_Z_ELF_MSG6_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ElfMsg6;

typedef void (*ElfMsg6ActionFunc)(struct ElfMsg6*, PlayState*);

#define ELFMSG6_GET_F0(thisx) (((thisx)->params & 0xF0) >> 4)
#define ELFMSG6_SWITCH_FLAG(thisx) (((thisx)->params & 0xFE00) >> 9)

typedef struct ElfMsg6 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ElfMsg6ActionFunc actionFunc;
} ElfMsg6;

#define WEEKEVENTREG_83_02 PACK_WEEKEVENTREG_FLAG(83, 0x02)

void func_80BA215C(ElfMsg6* self, PlayState* play); // 0x28536C
void func_80BA1F80(ElfMsg6* self, PlayState* play); // 0x259D40

#ifdef __cplusplus
}
#endif

#endif
