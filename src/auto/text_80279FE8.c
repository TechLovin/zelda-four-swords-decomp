// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3FC - 0x14];
    /* 0x03FC */ u8 unk_0x03FC; /* frame counter */
    /* 0x03FD */ u8 unk_0x03FD; /* animation frame */
    /* 0x03FE */ u8 unk_0x03FE[0x1308 - 0x3FE];
    /* 0x1308 */ UnkEffect* mEffect;
    /* 0x130C */ u8 unk_0x130C[4];
    /* 0x1310 */ Vec3f unk_0x1310;
    /* 0x131C */ u8 unk_0x131C[4];
    /* 0x1320 */ Vec3f unk_0x1320;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_805402D8;

static inline void setVec3f(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

u8 fn_80251AEC(UnkActor* self, s32 state); /* requests a state change */
void fn_80268B3C(UnkActor* self);

