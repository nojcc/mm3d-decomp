// Tatl’s hint spot that the player talks to. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Elf_Msg2/z_elf_msg2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_ELF_MSG2_H
#define MM3D_Z_ELF_MSG2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ELFMSG2_GET_SWITCH_FLAG(thisx) (((thisx)->params >> 8) & 0x7F)
#define ELFMSG2_GET_FF(thisx) ((thisx)->params & 0xFF)

struct ElfMsg2;

typedef void (*ElfMsg2ActionFunc)(struct ElfMsg2*, PlayState*);

typedef struct ElfMsg2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ElfMsg2ActionFunc actionFunc;
} ElfMsg2;

s32 func_8096EC4C(ElfMsg2* self, PlayState* play);  // 0x46AC88
void func_8096EF98(ElfMsg2* self, PlayState* play); // 0x57C3C0
void func_8096EFD0(ElfMsg2* self, PlayState* play); // 0x58AB5C

static void ElfMsg2_SetupAction(ElfMsg2* self, ElfMsg2ActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

static s32 func_8096EE50(ElfMsg2* self) {
    return ELFMSG2_GET_FF(&self->actor) + 0x200;
}

#ifdef __cplusplus
}
#endif

#endif
