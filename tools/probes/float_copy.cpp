/* The float-copy probe (tools/probes/float_copy.py, docs/compiler.md "Pure float copies").
 *
 * Plain C over an Actor-like layout: an f32 field only copied, and a control where the same field also feeds
 * arithmetic. The game's code at the addresses float_copy.py names does the same work:
 *   copy_field     scale.x copied to scale.z and scale.y after a call      EnWallmas_Die (0x555048): ldr/str
 *   copy_to_stack  world.pos copied member by member to a stack Vec3f      EnHitTag_WaitForHit (0x58BF84): ldr/str
 *   control_arith  scale.x copied to scale.z and used in arithmetic       0x4AEF04: vldr/vstr
 */

typedef float f32;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct Actor {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ Vec3f pos;
    /* 0x30 */ char unk_30[0x28];
    /* 0x58 */ Vec3f scale;
} Actor;

#ifdef __cplusplus
extern "C" {
#endif

void Probe_Kill(Actor* actor);
void Probe_Use(void* play, Vec3f* vec);

void copy_field(Actor* actor) {
    Probe_Kill(actor);
    actor->scale.z = actor->scale.x;
    actor->scale.y = actor->scale.x;
}

void copy_to_stack(Actor* actor, void* play) {
    Vec3f pos;

    Probe_Kill(actor);
    pos.x = actor->pos.x;
    pos.y = actor->pos.y;
    pos.z = actor->pos.z;
    Probe_Use(play, &pos);
}

void control_arith(Actor* actor, f32 target) {
    Probe_Kill(actor);
    actor->scale.z = actor->scale.x;
    actor->scale.y = (target - actor->scale.x) * 0.5f + target;
}
#ifdef __cplusplus
}
#endif
