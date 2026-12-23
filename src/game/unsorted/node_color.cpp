/* armcc 5.04 b82 matched TU. */
/* FUN_005f386c (0x5F386C): returns the color at +0x128 of the object at +0x190. Written from the game's code. */
#include "global.h"

typedef struct Unk5F386CNode {
    /* 0x000 */ char unk_000[0x128];
    /* 0x128 */ Color_RGBAf color;
} Unk5F386CNode;

typedef struct Unk5F386C {
    /* 0x000 */ char unk_000[0x190];
    /* 0x190 */ Unk5F386CNode* node;
} Unk5F386C;

extern "C" {

Color_RGBAf FUN_005f386c(Unk5F386C* self) {
    return self->node->color;
}
}
