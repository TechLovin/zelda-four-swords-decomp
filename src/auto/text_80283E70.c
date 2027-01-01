// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x, y;
} Vec2f;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x98];
    /* 0x98 */ Vec3f mGlobalScl;
    /* 0xA4 */ u8 unk_0xA4[0xC];
    /* 0xB0 */ Vec2f mGlobalPScl;
} JPABaseEmitter;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x324 - 0x14];
    /* 0x0324 */ Vec3f unk_0x324; /* target position */
    /* 0x0330 */ u8 unk_0x330[0x344 - 0x330];
    /* 0x0344 */ Vec3f unk_0x344; /* velocity */
    /* 0x0350 */ u8 unk_0x350[0x3B4 - 0x350];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x43F - 0x3B8];
    /* 0x043F */ u8 unk_0x43F;
    /* 0x0440 */ u8 unk_0x440;
    /* 0x0441 */ u8 unk_0x441;
    /* 0x0442 */ u8 unk_0x442[0xCAD - 0x442];
    /* 0x0CAD */ u8 unk_0xCAD;
    /* 0x0CAE */ u8 unk_0xCAE[0x124D - 0xCAE];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern void* lbl_8053AAF8;
extern const f32 lbl_80540360; /* 0.0f */
extern const f32 lbl_80540364;
extern const f32 lbl_8054036C; /* 1.0f */
extern const f32 lbl_8054037C; /* 0.5f */
extern const f32 lbl_80540398;
extern const f32 lbl_805403D4;
extern const f32 lbl_805403DC;
extern const f32 lbl_805403F8;

void fn_80134DE4(void* self, s32 arg1, s32 arg2);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */

static inline void Vec3f_copy(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(const __vec2x32float__*)&other->x;
    self->z = other->z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void JPABaseEmitter_setGlobalScale(JPABaseEmitter* emitter, f32 scale) {
    Vec3f_set(&emitter->mGlobalScl, scale, scale, scale);
    Vec2f_set(&emitter->mGlobalPScl, scale, scale);
}
