// A trigger for one of Tatl's hints. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Elf_Msg3/z_elf_msg3.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_ELF_MSG3_H
#define MM3D_Z_ELF_MSG3_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ElfMsg3;

typedef void (*ElfMsg3ActionFunc)(struct ElfMsg3*, PlayState*);

#define ELFMSG3_GET_FF(thisx) ((thisx)->params & 0xFF)
#define ELFMSG3_GET_8000(thisx) ((thisx)->params & 0x8000)
#define ELFMSG3_GET_SWITCH_FLAG(thisx) (((thisx)->params & 0x7F00) >> 8)

typedef struct ElfMsg3 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ElfMsg3ActionFunc actionFunc;
    /* 0x1FC */ void* model; // MM3D's: ElfMsg3_Init clears it
} ElfMsg3;

void func_80A2CF7C(ElfMsg3* self, PlayState* play); // 0x543394
void ElfMsg3_Init(Actor* thisx, PlayState* play);   // 0x38EA0C
void FUN_0038eb5c(Actor* thisx, PlayState* play);   // 0x38EB5C, mm's ElfMsg3_Destroy

#ifdef __cplusplus
}
#endif

#endif
