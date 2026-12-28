// The requests to read and write files that another thread carries out, in the order they are queued: the base class
// (vtable address point 0x639D78) and the three kinds, 0x63A094 (reads a file; fileUtility.cpp makes them), 0x63A240
// (the save file's writes) and 0x63A268. The caller queues a request (FUN_001f1990), waits until it is done
// (FUN_00160e94) or asks whether it is (FUN_001cdb04), reads the result, the data and the size, and frees it
// (FUN_001de154). No assert string names the classes, so the names are placeholders (docs/grezzo_classes.md). Written
// from the game's code: no zeldaret counterpart.
#ifndef MM3D_CLASS_00639D78_H
#define MM3D_CLASS_00639D78_H

#include "global.h"
#include "sdk/error.h"
#include "unk_15cc28.h"

struct Unk6F8180;

struct Unk639D78 {
    Unk639D78();                           // 0x1786B4
    virtual ~Unk639D78();                  // [0] 0x14F778, [1] 0 (--vfe removed the deleting one)
    virtual s32 vfunc_08() = 0;            // [2] the kind: 0, 1 or 2
    virtual void vfunc_0C(Unk6F8180* mgr); // [3] 0x592E0C
    virtual void vfunc_10();               // [4] 0x592E00
    virtual void vfunc_14() = 0;           // [5] reads the file, for kind 0
    virtual void vfunc_18() = 0;           // [6] kind 1's
    virtual void vfunc_1C() = 0;           // [7] kind 2's

    // One instruction each: the linker put it at every call, and the game has no copy of them (symbols/removed.csv).
    SdkResult GetResult();
    u32 GetSize();
    void* GetData();
    void SetUnk0C(u32 value);
    void SetUnk1B(u8 value);

    void Wait() {
        while (!done) {
            FUN_0014e9d4();
            svcSleepThread(0);
        }
    }

    /* 0x04 */ Unk6F8180* mgr;
    /* 0x08 */ SdkResult result; // 0xE7E3FFFF until the request is carried out
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 size;
    /* 0x14 */ void* data;
    /* 0x18 */ s8 done;
    /* 0x19 */ u8 flags; // 0x1: the data is the request's own, to allocate and free; 0x2: see 0x592E14
    /* 0x1A */ char unk_1A[0x1];
    /* 0x1B */ u8 unk_1B;
    /* 0x1C */ char path[0x80];
}; // size = 0x9C

struct Unk63A094 : Unk639D78 {
    Unk63A094();             // 0x12C024
    virtual ~Unk63A094();    // [0] 0x14F774, [1] 0
    virtual s32 vfunc_08();  // [2] 0x60A638
    virtual void vfunc_14(); // [5] 0x5A08CC
    virtual void vfunc_18(); // [6] 0x5A0D68
    virtual void vfunc_1C(); // [7] 0x5A0D6C
};

struct Unk63A240 : Unk639D78 {
    Unk63A240();             // 0x1B3878
    virtual ~Unk63A240();    // [0] 0x5A517C, [1] 0
    virtual s32 vfunc_08();  // [2] 0x60A68C
    virtual void vfunc_14(); // [5] 0x5A4E98
    virtual void vfunc_18(); // [6] 0x5A4E9C
    virtual void vfunc_1C(); // [7] 0x5A5178
};

struct Unk63A268 : Unk639D78 {
    Unk63A268();             // 0x5A5370
    virtual ~Unk63A268();    // [0] 0x5A5388, [1] 0
    virtual s32 vfunc_08();  // [2] 0x60A694
    virtual void vfunc_14(); // [5] 0x5A5180
    virtual void vfunc_18(); // [6] 0x5A5184
    virtual void vfunc_1C(); // [7] 0x5A5188
};

// The queue the requests go through, at 0x6F8180 (constructor 0x5B4B90, not matched).
struct Unk6F8180 {
    bool TryAdd(Unk639D78* request);
    void Add(Unk639D78* request);

    /* 0x00 */ void* heap; // the data comes from it
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ Unk15CC28 queue;
    /* 0x3C */ char unk_3C[0x2204C];
    /* 0x22088 */ OsLightEvent unk_22088; // FUN_00162090 clears it
};

extern "C" {
extern Unk6F8180 D_006F8180;

void FUN_00178690(Unk639D78* self, void* data, u32 size);           // 0x178690: sets where the data goes, or comes from
void FUN_003028f8(Unk639D78* self, const char* path);               // 0x3028F8: sets the path
void FUN_0010052c(Unk639D78* self, const wchar_t* path);            // 0x10052C: the same
void FUN_0024115c(Unk639D78* self, s32 on);                         // 0x24115C: sets or clears flag 0x2
void FUN_001f1990(Unk6F8180* self, Unk639D78* request);             // 0x1F1990: queues a request
void FUN_001de154(Unk639D78* self);                                 // 0x1DE154: destroys and frees it
u32 FUN_0014f91c(const wchar_t* path);                              // 0x14F91C: the file's size
Unk63A094* FUN_0014fa88(const wchar_t* path, void* data, u32 size); // 0x14FA88: FUN_0012b24c with a wide path
Unk63A094* FUN_0020a9dc(const char* path);                          // 0x20A9DC: a request to read the file at path
Unk63A094* FUN_0012b24c(const char* path, void* data, u32 size);    // 0x12B24C: the same, into the caller's buffer
}

#endif
