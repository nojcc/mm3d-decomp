/* armcc 5.04 b82. NON_MATCHING: see the functions. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Demo_Getitem/z_demo_getitem.c.
 * DemoGetitem_Init. `this` is `self`. A missing object (slot < 0) is the else of `slot >= 0`, which is mm's
 * `slot <= OBJECT_SLOT_NONE` with the branches reversed. The draw ids, cue types and object ids are the tables at
 * 0x66893C, 0x668940 and 0x668938. DemoGetitem_PerformCutsceneActions multiplies the gameplay frame by 0x29B, and the
 * yaw step is 0x29B, both mm's 1000. The position step is FUN_003f1b20. */
#include "game/actors/Demo_Getitem/z_demo_getitem.h"

extern "C" {

#ifdef NON_MATCHING
// 6 words off, same length. The draw-id and cue-type tables are loaded around the action store; the game loads
// the action, the draw ids and the cue types first, then stores the action.
extern s16 sDemoGetitemObjectIds[];
extern u16 sDemoGetitemDrawIds[];
extern u16 sDemoGetitemCueTypes[];

void DemoGetitem_Init(Actor* thisx, PlayState* play) {
    s32 objectSlot;
    s32 itemIndex;
    DemoGetitem* self = (DemoGetitem*)thisx;

    itemIndex = DEMOGETITEM_ITEM_MASK_GREAT_FAIRY;
    if (DEMOGETITEM_GET_F(&self->actor) == 1) {
        itemIndex = DEMOGETITEM_ITEM_SWORD_GREAT_FAIRY;
    }

    Actor_SetScale(&self->actor, 0.25f);
    self->actionFunc = DemoGetitem_Wait;
    self->getItemDrawId = sDemoGetitemDrawIds[itemIndex];
    self->cueType = sDemoGetitemCueTypes[itemIndex];

    objectSlot = Object_GetSlot(&play->objectCtx, sDemoGetitemObjectIds[itemIndex]);
    if (objectSlot >= 0) {
        self->objectSlot = objectSlot;
    } else {
        Actor_Kill(&self->actor);
    }
}
#endif

#ifdef NON_MATCHING
// 7 words off, same length. `self` and `play` are saved in the other order, so the frame multiply's operands are
// swapped. The frame multiplier and the yaw step are both 0x29B, mm's 1000. The position step is FUN_003f1b20.
// mm's Cutscene_ActorTranslate.
void FUN_003f1b20(Actor* actor, PlayState* play, s32 cueChannel);

void DemoGetitem_PerformCutsceneActions(DemoGetitem* self, PlayState* play) {
    s16 bobPhase = play->gameplayFrames * 0x29B;

    if (Cutscene_IsCueInChannel(play, self->cueType)) {
        if (play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id != 4) {
            self->actor.shape.yOffset = 0.0f;
        }

        switch (play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id) {
            case 2:
                self->actor.draw = DemoGetitem_Draw;
                FUN_003f1b20(&self->actor, play, Cutscene_GetCueChannel(play, self->cueType));
                self->actor.shape.rot.y += 0x29B;
                break;

            case 3:
                Actor_Kill(&self->actor);
                break;

            case 4:
                self->actor.draw = DemoGetitem_Draw;
                Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, self->cueType));
                self->actor.shape.yOffset = Math_SinS(bobPhase) * 15.0f;
                break;

            default:
                self->actor.draw = NULL;
                break;
        }
    } else {
        self->actor.draw = NULL;
    }
}
#endif

// 0x450224, mm's DemoGetitem_Destroy by the destroy slot of the actor's profile (0x668918); mm's is empty, MM3D's frees
// the model.
void FUN_00450224(Actor* thisx, PlayState* play) {
    DemoGetitem* self = (DemoGetitem*)thisx;

    FUN_00511728(&self->model);
}
}
