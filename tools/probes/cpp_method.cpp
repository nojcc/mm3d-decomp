// Compiler probe: a C++ member function with a virtual call (docs/compiler.md "C++").
// AnimPlayerList_Update (0x194B4C) walks its players and calls each one's Update through its
// vtable (+0xC). With compile.py's flags, armcc 5.04 b82 compiles this to its 72 bytes.
// Run: python3 tools/probes/run.py
typedef unsigned short u16;
struct AnimPlayer {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Update();
    char rest[0xA0];
};
struct AnimPlayerList {
    u16 count;
    AnimPlayer* players;
    void Update();
};
void AnimPlayerList::Update() {
    for (int i = 0; i < count; i++) {
        players[i].Update();
    }
}
