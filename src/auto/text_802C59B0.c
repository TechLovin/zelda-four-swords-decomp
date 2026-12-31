/* Functions from 0x802C59B0 to 0x802C59D8, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x258];
    /* 0x258 */ Vec2f unk_0x258;
} UnkActor;

void fn_802C59B0(UnkActor* __restrict actor, const Vec2f* __restrict offset) {
    actor->unk_0x258.x += offset->x;
    actor->unk_0x258.y += offset->y;
}

void fn_802C59D4(void) {

}
