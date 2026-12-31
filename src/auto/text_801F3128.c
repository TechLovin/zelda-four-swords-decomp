/* Functions from 0x801F3128 to 0x801F320C, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} Rect;

typedef struct {
    /* 0x00 */ u8 unk_0x0[0xC];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x60 */ Rect unk_0x60;
    /* 0x70 */ Rect unk_0x70;
} UnkActor;

extern const f32 lbl_8053F74C;

