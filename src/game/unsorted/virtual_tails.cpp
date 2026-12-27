/* armcc 5.04 b82 matched TU. */
/* Tails to a virtual function. No assert string names the file. */
#include "global.h"

extern "C" {

struct VCall {
    virtual void* v0();
    virtual void* v1();
    virtual void* v2();
    virtual void* v3();
    virtual void* v4();
    virtual void* v5();
    virtual void* v6();
    virtual void* v7();
    virtual void* v8();
    virtual void* v9();
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void* v13();
    virtual void* v14();
    virtual void* v15();
    virtual void* v16();
    virtual void* v17();
    virtual void* v18();
    virtual void* v19();
};

struct H8 {
    char pad[8];
    VCall* obj;
};

struct H20 {
    char pad[20];
    VCall* obj;
};

struct H160 {
    char pad[160];
    VCall* obj;
};

ModelMaterial* FUN_001f26c8(void* model) {
    return (ModelMaterial*)((H160*)model)->obj->v9();
}

void* FUN_0021b484(H160* self) {
    return self->obj->v8();
}

void* FUN_005d56c8(H20* self) {
    return self->obj->v14();
}

void* FUN_005ec1c4(void* model) {
    return ((H160*)model)->obj->v3();
}

void* FUN_0060776c(H8* self) {
    return self->obj->v2();
}

void* FUN_0060c2f8(H20* self) {
    return self->obj->v3();
}

void* FUN_0060c308(H20* self) {
    return self->obj->v19();
}

void* FUN_0060c318(H20* self) {
    return self->obj->v15();
}
}
