// The class whose vtable address point is 0x63AE28 (header at 0x63AE20), a file over a kernel session handle (the
// nn SDK's file classes, by their IPC: each slot puts a command in the thread's buffer and sends it with svc 0x32;
// the command numbers are the 3DS FS file session's: 0x0802 Read, 0x0804 GetSize, 0x0805 SetSize, 0x080A
// SetPriority, 0x080C OpenLinkFile, 0x0808 Close). Its slots make a client on the handle and call it; the code at
// 0x113170, 0x5C6A84 and 0x5C6B28 refers to it. No assert string names it.
#ifndef MM3D_CLASS_0063AE28_H
#define MM3D_CLASS_0063AE28_H

#include "global.h"

// The handle's commands; each returns the result, and the reply's values through the pointers.
struct Unk63AE28Client {
    Unk63AE28Client(u32 handle) : handle(handle) {
    }
    s32 Read(s32* readSize, s64 offset, void* buffer, u32 size); // 0x5C6D34: command 0x080200C2
    s32 GetSize(s64* size);                                      // 0x5C6E18: command 0x08040000
    s32 SetSize(s64 size);                                       // 0x5C6E50: command 0x08050080
    s32 SetPriority(u32 priority);                               // 0x5C6CCC: command 0x080A0040
    s32 OpenLinkFile(u32* linkHandle);                           // 0x5C6CFC: command 0x080C0000
    s32 Close();                                                 // 0x5C6D8C: command 0x08080000

    /* 0x00 */ u32 handle;
};

struct Unk63AE28 {
    s32 Read(s32* readSize, s64 offset, void* buffer, u32 size); // [0] 0x5C68D4
    s32 GetSize(s64* size);                                      // [3] 0x60AF6C
    s32 SetSize(s64 size);                                       // [4] 0x5C67FC
    s32 SetPriority(u32 priority);                               // [6] 0x5C6844
    s32 OpenLinkFile(u32* linkHandle);                           // [9] 0x5C6824
    u32 GetHandle();                                             // 0x60AF8C: the handle, which must be set

    /* 0x00 */ void* vtable;
    /* 0x04 */ u32 handle;
};

#endif
