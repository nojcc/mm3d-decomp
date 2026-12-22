/* armcc 5.04 b82 matched TU. */
/* Model_Update (0x223EDC): updates the parts the model has. Written from the game's code. */
#include "global.h"

class Unk223EDCPart {
  public:
    virtual void v00() = 0;
    virtual void v04() = 0;
    virtual void SetMatrix(MtxF* mtx) = 0; // +0x08
    virtual void Update() = 0;             // +0x0C
    virtual void v10() = 0;
    virtual void v14() = 0;
    virtual void v18() = 0;
    virtual void v1C() = 0;
    virtual void v20() = 0;
    virtual void v24() = 0;
    virtual void v28() = 0;
    virtual void UpdateMaterial() = 0; // +0x2C
};

class Unk223EDC {
  public:
    virtual void v00() = 0;
    virtual void v04() = 0;
    virtual void v08() = 0;
    virtual void UpdateMatrix() = 0; // +0x0C

    /* 0x04 */ char unk_04[0x44];
    /* 0x48 */ MtxF mtx;
    /* 0x78 */ char unk_78[0x18];
    /* 0x90 */ Unk223EDCPart* unk_90;
    /* 0x94 */ Unk223EDCPart* unk_94;
    /* 0x98 */ Unk223EDCPart* unk_98;
    /* 0x9C */ char unk_9C[0x4];
    /* 0xA0 */ Unk223EDCPart* unk_A0;
    /* 0xA4 */ Unk223EDCPart* unk_A4;
};

extern "C" {

void Model_Update(Unk223EDC* self) {
    self->UpdateMatrix();
    if (self->unk_94 != NULL) {
        self->unk_94->Update();
    }
    self->unk_90->SetMatrix(&self->mtx);
    if (self->unk_98 != NULL) {
        self->unk_98->Update();
    }
    self->unk_A0->UpdateMaterial();
    if (self->unk_A4 != NULL) {
        self->unk_A4->UpdateMaterial();
    }
}
}
