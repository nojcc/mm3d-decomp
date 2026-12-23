/* armcc 5.04 b82 matched TU. */
/* FUN_005b51d0 (0x5B51D0): draws a list's models and panes, the models' near or far part. Written from the game's code.
 */
#include "global.h"

class Unk5B51D0Pane {
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();

    char unk_004[0x23C];
    void* unk_240;
};

struct Unk5B51D0Model {
    /* 0x00 */ char unk_00[0xA0];
    /* 0xA0 */ Unk5B51D0Pane* near;
    /* 0xA4 */ Unk5B51D0Pane* far;
    /* 0xA8 */ char unk_A8[0x28];
    /* 0xD0 */ u8 isOn;
};

struct Unk5B51D0Resource {
    /* 0x000 */ char unk_000[0x4F0];
    /* 0x4F0 */ u8 unk_4F0;
};

struct Unk5B51D0Entry {
    /* 0x0 */ void* object;
    /* 0x4 */ u8 kind; // 0 a model, 1 a pane
};

static inline void Draw(Unk5B51D0Pane* pane) {
    pane->v3();
    pane->v4();
}

extern "C" {

void FUN_005b51d0(void* self, Unk5B51D0Entry* entries, s32 count, s32 second) {
    s32 i;

    for (i = 0; i < count; i++) {
        Unk5B51D0Entry* entry = &entries[i];

        if (entry->object != NULL) {
            if (entry->kind == 0) {
                Unk5B51D0Model* model = (Unk5B51D0Model*)entry->object;

                if (model->isOn) {
                    if (second) {
                        if (((Unk5B51D0Resource*)FUN_001f26c8(model))->unk_4F0) {
                            Draw(model->far);
                        }
                    } else {
                        Draw(model->near);
                    }
                }
            } else if (entry->kind == 1 && !second) {
                Unk5B51D0Pane* pane = (Unk5B51D0Pane*)entry->object;

                if (pane->unk_240 != NULL) {
                    pane->v12();
                }
            }
        }
    }
}
}
