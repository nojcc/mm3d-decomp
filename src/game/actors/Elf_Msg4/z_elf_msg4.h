// A trigger for one of Tatl's hints. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Elf_Msg4/z_elf_msg4.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_ELF_MSG4_H
#define MM3D_Z_ELF_MSG4_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ElfMsg4;

typedef void (*ElfMsg4ActionFunc)(struct ElfMsg4*, PlayState*);

#define ELFMSG4_GET_SWITCH_FLAG(thisx) (((thisx)->params & 0x7F00) >> 8)

typedef struct ElfMsg4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Actor* elfMsg5;
    /* 0x1FC */ ElfMsg4ActionFunc actionFunc;
    /* 0x200 */ char unk_200[0x4];
} ElfMsg4;

void ElfMsg4_Update(Actor* thisx, PlayState* play); // 0x3F3F30

#ifdef __cplusplus
}
#endif

#endif
