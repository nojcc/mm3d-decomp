# The frame

How one 30 Hz tick runs, from the disassembly of the code the USA set runs (`code.bin` of the
installed base mod, loaded at 0x100000). The engine's shape is OoT3D's (decomp/oot3d
`docs/frame.md`); the addresses are MM3D's own.

- `Play_Main` (0x14F550), the play state's main, runs `Play_Update` (0x15F4FC, at +0x78), the
  tick's logic, then `Play_Draw` (0x15E9EC, at +0x160, `PLAY_MAIN_DRAW_CALL`), which records the
  tick's draws. Around the draw it copies the 0x6C bytes at `PlayState + 0x28` aside and back.
  `Play_Draw` sets up the view, draws the scene transition through the function pointer at
  `PlayState + 0xCA94` on the instance at `+0xC860` (when `PlayState + 0xC85A` is 3 or 11, among others), and
  the rest of the scene.
- The game thread's loop (the function that holds 0x104CDC to 0x105138) runs the game state, then
  0x109F14 and 0x110384, then `Graph_DrawFrame` (0x106750) at 0x105128, and loops.
- `Graph_DrawFrame` turns the tick's draws into the PICA command list; its last call, at +0xA04
  (0x107154, `GRAPH_DRAW_FRAME_END_CALL`), is the frame end, `Graph_FrameEnd` (0x124EC0), a direct
  call here where OoT3D's is virtual. The frame end ends with `Graph_RunBoundCmdlist` (0x140B10),
  which runs the bound command list (`nngxRunCmdlist` 0x15BAB8, the same 23 instructions as OoT3D's
  at 0x311954, apart from the addresses they use). Two more calls of the frame end come from 0x1250C4.
- `Graph_RunBoundCmdlist` takes a pair at the frame end's `this` + 0xAC: an index and two list
  ids. It binds the indexed one (`nngxBindCmdlist` 0x1369F4), runs it, flips the index and binds
  the other: the command lists are double-buffered, as in OoT3D.
- The command-list object is OoT3D's (`GxCmdlist`, `GxRequest` in include/z3Dgfx.h; nngxBindCmdlist
  allocates 0x44 bytes for one); the bound one is `gNngxState.boundCmdlist` (0x7B2700 + 0x9C,
  read by nngxRunCmdlist and written by nngxBindCmdlist).

## Requests

A `GxRequest` is nngx's own record, not a GSP command: its first byte is the kind (the GSP
command id it becomes), byte 2 set stops the run after it, and six words follow. The frame end's
dispatcher, 0x148FAC (from `nngxRunCmdlist`), turns each into GSP commands as follows (`r1` to
`r6` the words):

- 0, DMA: source `r1`, destination `r2`, size `r3`.
- 1, command list: address `r1`, size `r2`; bit 0 of `r3` is the GSP command's flag, and unless
  bit 2 of `r3` is set a cache flush of the list (GSP command 5) goes first.
- 2, memory fill: per buffer a start (`r1`, `r4`), a value (`r2`, `r5`) and a size word (`r3`,
  `r6`): the byte count in bits 0 to 22 (the end is start plus count) and the fill width in bits
  23 and 24 (the GSP control is `(word >> 15 & 0x300) | 1`). A start of 0 is no buffer.
- 3, display transfer: input `r1`, output `r2`, the input and output sizes `r3` and `r4` as the
  GSP takes them (width low, height high), and `r5` in nngx's flag bits: bit 6 the flip, bits 0-2
  the input format, 3-5 the output format, 7-8 the scaling, 9 the 32-pixel blocks, 10 linear input,
  11 no swizzle. The GSP's crop bit (2) is set when the output is narrower or shorter than the
  input.
- 4, texture copy: input `r1`, output `r2`, size `r3`; `r4` and `r5` hold the input's and output's
  width and gap with their halves the other way round from the GSP's; the GSP flags are 8, with 4
  when either gap word's low half is nonzero.

## What the draw section touches

The draw section a replay runs again (z3d-mods docs/plans/replay-interpolation.md) is from
`Play_Main` +0x160 to `Graph_DrawFrame` +0xA04. Measured in z3d-mods with the core's store journal
(`interp census` and `probe`, a new file standing in South Clock Town after its first-visit
cutscene, 2026-11-18), per tick:

- About 195 pages stored to (OoT3D: 65), about 1.2 ms of host time, and about 490k instructions in
  a replay: .data/.bss (0x600000-0x7FFFFF, about 28 pages), the 0x08xxxxxx heaps, the linear
  heap's 0x14xxxxxx command lists and buffers, and its stack.
- The bound list's requests: 23 command lists (GX 1), 2 `RequestDma` (GX 0), 1 memory fill (GX 2)
  and the two screens' display transfers (GX 3).
- SVCs on the section's thread (none of OoT3D's ArbitrateAddress signals):
  - three `SendSyncRequest`s to `gsp::Gpu`, FlushDataCache (header 0x00080082, the wrapper
    0x13F2E8): one from `Graph_DrawFrame` +0x9EC (0x10713C, through 0x12F5C4, the size from
    0x192C60) just before the frame end, and two from 0x1379E4, a buffer upload (0x1BDE88 through
    0x16B9B8).
  - two `SleepThread`s (0x10FE28, through 0x151B7C, which takes a time in nanoseconds) of 100 us each:
    0x1996CC binds a vertex buffer (0x16AF44, target 0x8892), uploads to it (0x1BDE88) and then
    sleeps, unconditionally. Its caller, 0x1971E0 (reached through a pointer), blends two byte
    arrays by a float into the buffer (the loop at 0x1972F8) and uploads twice a tick.
- Other threads store while the section runs (the window is preempted): their ArbitrateAddress
  objects at 0x7C8D8C to 0x7C8DAC and in 0x15370000-0x15380000, the heap pages 0x152A0000-
  0x152BA000 and 0x15BA1000-0x15BA3000, DSP memory 0x1FF53000-0x1FF77000, and IPC requests (fs among them) in
  other threads' TLS, 0x1FF82C80 among them.
- Run again from the same start state (t = 1, the replay answering FlushDataCache and SleepThread
  itself), the requests and every PICA list are byte for byte the real ones in 180 of 180 ticks
  (5.66 MB of lists). Memory equals the real run's in 91 of 180; the others differ only in the
  page of 0x153730DC (where other threads' ArbitrateAddress objects sit) and the TLS page at
  0x1FF82C80 (another thread's IPC command buffer, on the page the replay's FlushDataCache reply
  stores to). Both are put down to the other writers above, not proven byte by byte.

## The GSP interrupt lock

- `gGspInterruptLock` (0x7C0F50) is a lock its holder can take again (`OsCriticalSection`): a light
  event, the holder's TLS address and its nested entries. Enter (0x192BE0) takes the event unless
  the caller holds it already (0x13C5A8 tries it, then waits with ArbitrateAddress WaitIfLessThan
  0, the call at 0x13C654); leave (0x192C40) gives it back at the last entry (0x13C524 signals one
  waiter). Event 1 is free, -1 held, one lower for each waiter.
- It heads nngx's GSP interrupt dispatcher, which the interrupt thread's function (0x15404C) gets
  as its argument: the interrupt event's handle at +0x2C, the callbacks by interrupt from +0x10, an
  event at +0x64 and a state byte at +0x76.
- The interrupt thread (priority 26, TLS 0x1FF82800 in a title-screen run) loops in 0x15404C: it
  waits on the interrupt event (WaitSynchronization1 at 0x154070) and clears it, then under the
  lock (enter 0x15414C, leave 0x154180) runs the interrupt's callback, sets the state byte to 2 and
  signals the event at +0x64 (0x17A900) when the byte was 1. The callback ends in GetSystemTick
  (0x5E56C0), whose wrapper stores the time at 0x6A3A10.
- 0x1378E8, which the interrupt callbacks branch to (from 0x129F34 to 0x129FD0), takes the lock
  (0x12F7D0), steps the request index (+0x28) of the list at `gNngxState` +0xA0, the one running,
  and runs its next request: the interrupt thread runs the previous tick's list while the draw
  section fills the bound one.
- On the title screen (2026-11-18, run title-census from boot) the draw section's thread waits on
  the lock 755 times in 90 sections and the interrupt thread leaves it 1045 times meanwhile; at
  every section's start (60 of 60) the interrupt thread holds it (event -1, one entry) and at the
  close it is free. In play in South Clock Town the section never waits on it.

## Fades

- A scene's fade is the transition's screen fill, OoT3D's `TransitionFade`. `Play_Draw` calls
  `PlayState.transitionCtx.draw` (+0xC860 + 0x234) on the instance at +0xC860 while
  `transitionMode` (+0xC85A) is 3 or 0xB, then `TransitionFade_Draw` (0x171EA8) on
  `transitionFadeFlash` (+0xCAAC). `TransitionFade_Draw` skips a fill whose alpha (+4) is 0 and
  draws it in the colour at +4, alpha first.
- A warp to South Clock Town (entrance 0xD800, run mm-fade-peek): the draw is
  `TransitionFade_Draw`, type 1; the fade out raises alpha 0x11, 0x44, 0x90 with the timer at +8
  stepping 4, 0x10, 0x22, to white; after the load the fade in lowers it from 0xEE through 0x6F to
  0 in black, and the mode goes back to 0. The fade flash stays at alpha 0.

## Material animations

- Texture scroll and the other material animations (CMAB files) play through `AnimPlayer`s (0xA4
  bytes, vtable 0x63BF20, include/z3Dactor.h). The scene's are stepped in the update, not the draw as
  in OoT3D: `Play_Update` calls `Scene_UpdateRoomAnims` (0x171C44, from 0x15FAF4), which for the
  current room (`PlayState` +0xC260) and the previous one (+0xC2C4), while each is loaded (+7) and
  bit 0 of `PlayState` +0xAAC is clear, runs `AnimPlayerList_Update` (0x194B4C) on the room's
  list at +0x20, then the scene's update handler from the table at 0x69B098 (16-byte entries by
  `PlayState` +0x14A, the function at +4).
- `AnimPlayerList_Update` calls each player's `AnimPlayer_Update` (vtable +0xC, 0x223F8C) at
  +0x30 (`ANIM_PLAYER_LIST_UPDATE_CALL`, r0 the player). `AnimPlayer_Update` calls `AnimPlayer_Step`
  (vtable +8, 0x5EC308) when `autoStep` is set, then applies the frame to each target, which
  writes the materials the draw reads. `AnimPlayer_Step` adds `speed` to `frame`, wraps it at the
  animation's frame count when `loop` is set (holds it there otherwise, setting `done`), and does
  nothing while `paused` or the player's group bit (+0x1C) is set in the word at 0x6A3A18. The
  frame count is the CMAB's: `anim->file` (+4 of the `CmabResource` at +0xC), its block at
  `animOffset`, the count at the block's +4.
- Found by a memory scan for a float stepping by the word after it each tick, then write watches
  on it and on the game thread's stack (the step's pushed return addresses): South Clock Town's
  room list holds one player (2400 frames, speed 1, looping), the actors' players are updated
  elsewhere (`AnimPlayer_Update` returning to 0x223F38).
- A model's own material animation is the `AnimPlayer` at the model's +0x98: `Model_Update`
  (0x223EDC) calls its update through the vtable at +0x58 (`MODEL_UPDATE_MATERIAL_CALL`, r0 the
  player), between its other parts' updates (+0x94, +0x90, then +0xA0's). The Southern Swamp's
  far water band (entrance 0x8410, by the Tourist Center's bridge) is such a model's, a player
  in the linear heap on the room's 2400-frame animation, frame for frame. It is stepped in the
  draw section: its frame reads one less at the section's start than at its close, every tick
  (run swamp-mat), and holding it halves the band's change a tick (2.5 to 1.1 mean, run
  freeze-ap2), while holding the room's player, `gameplayFrames` or the camera changes nothing.
  In the swamp the section's thread makes no `Model_Update` call between sections; two a tick
  come from the section.
- Other calls of `AnimPlayer_Update` in the swamp's section: 0x208434 (a frame set first, from
  +0xBF8 of r6, at 0x208428) and 0x21B104 (a loop over three players at +4 of r5, 0xA4 apart),
  three players a tick between them.
