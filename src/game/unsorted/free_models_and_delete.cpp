/* armcc 5.04 b82 matched TU. */
/* FUN_003b4c94 (0x3B4C94): frees the model slots from +0x1FC with FUN_004d196c, then deletes the object at +0x200
 * and clears it. FUN_0031b114 (0x31B114): runs FUN_001fd148 on the skeleton, then frees the model slots from +0xC44
 * and +0xC48 with FUN_004d196c. Written from the game's code. */
#include "global.h"

class Unk3B4C94Obj {
  public:
    virtual ~Unk3B4C94Obj();
};

typedef struct Unk3B4C94 {
    /* 0x000 */ char unk_000[0x1FC];
    /* 0x1FC */ void* models[1];
    /* 0x200 */ Unk3B4C94Obj* obj;
} Unk3B4C94;

typedef struct Unk31B114 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x9C0];
    /* 0xC44 */ void* models1[1];
    /* 0xC48 */ void* models2[1];
} Unk31B114;

extern "C" {

void FUN_003b4c94(Unk3B4C94* self) {
    FUN_004d196c(self, &self->models[0], NULL);
    delete self->obj;
    self->obj = NULL;
}

void FUN_0031b114(Unk31B114* self) {
    FUN_001fd148(&self->skelAnime);
    FUN_004d196c(self, &self->models1[0], NULL);
    FUN_004d196c(self, &self->models2[0], NULL);
}
}
