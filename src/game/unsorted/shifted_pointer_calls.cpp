/* armcc 5.04 b82 matched TU. */
/* Calls with a shifted pointer and shifts the result back; Unk196C44's constructor (0x196C44) and
 * destructor (0x196C58) do for their member at +0x10. No assert string names the file. */
#include "global.h"
#include "grezzo/class_0063c740.h"
#include "grezzo/unk_encoding.h"
#include "unk_17f1f4.h"

// FUN_001b8998 (0x1B8998): the constructor that builds an array of them.
struct Unk1B8998 {
    Unk1B8998();

    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ UnkEncodedString text;
};

Unk1B8998::Unk1B8998() {
}

Unk196C44::Unk196C44() {
}

Unk196C44::~Unk196C44() {
}

// FUN_005fb598 (0x5FB598)
Unk5FB598::Unk5FB598() {
}

// FUN_00130cdc (0x130CDC)
SeqPlayerMgrUnk194::~SeqPlayerMgrUnk194() {
}

extern "C" {

void* FUN_00166d30(void* p);

char* FUN_005f8d7c(char* self) {
    return (char*)FUN_00166d30(self + 0x8) - 0x8;
}
}
