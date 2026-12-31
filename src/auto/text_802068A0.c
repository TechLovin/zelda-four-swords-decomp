/* Functions from 0x802068A0 to 0x8020690C, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec2f mPos;
} UnkActor;

extern Vec2f lbl_8053AC60; // position the actors are sorted around

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 distanceSquared(const Vec2f* a, const Vec2f* b) {
    return square(a->x - b->x) + square(a->y - b->y);
}

s32 fn_802068A0(UnkActor** a, UnkActor** b) {
    f32 distA = distanceSquared(&(*a)->mPos, &lbl_8053AC60);
    f32 distB = distanceSquared(&(*b)->mPos, &lbl_8053AC60);
    s32 result = 0;

    if (distA < distB) {
        result = -1;
    } else if (distA > distB) {
        result = 1;
    }
    return result;
}
