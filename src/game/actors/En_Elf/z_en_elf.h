// Tatl and the fairies. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Elf/z_en_elf.h, as
// far as it is used; mm's unk_264 is at 0x5F0 in MM3D.
#ifndef MM3D_Z_EN_ELF_H
#define MM3D_Z_EN_ELF_H

#include "global.h"

typedef struct EnElf {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x3C4];
    /* 0x5BC */ Actor* elfMsg;
    /* 0x5C0 */ char unk_5C0[0x30];
    /* 0x5F0 */ u16 unk_264;
} EnElf;

#endif
