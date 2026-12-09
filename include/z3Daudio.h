// MM3D's sequence player manager, a singleton reached through its inline getter, SeqPlayerMgr::Get(): where mm issues
// SEQCMD_STOP_SEQUENCE, MM3D calls a method of it. The getter's static is the game's COMDAT static at 0x7CB49C (guard
// 0x6B0A3C, 137 sites): built on first use by its constructor (0x1E0FE8), its destructor (0x1E1030) registered through
// __aeabi_atexit (docs/compiler.md, Function-local statics).
#ifndef MM3D_Z3DAUDIO_H
#define MM3D_Z3DAUDIO_H

#include "types.h"

#ifdef __cplusplus
class SeqPlayerMgr {
  public:
    // The getter: the static is built on first use and destroyed at exit.
    static SeqPlayerMgr& Get() {
        static SeqPlayerMgr sInstance;
        return sInstance;
    }
    SeqPlayerMgr();  // 0x1E0FE8
    ~SeqPlayerMgr(); // 0x1E1030
    // Where mm issues SEQCMD_STOP_SEQUENCE(seqPlayerIndex, fadeOutDuration); the frames are MM3D's (30 a second).
    void StopSequence(s32 seqPlayerIndex, s32 fadeOutFrames, s32 arg3); // 0x1DC0E0

  private:
    char unk_00[0x10]; // more than 8 bytes (it is in .bss); its size is not known, at most 0x980 (the next static)
};
#endif

#endif
