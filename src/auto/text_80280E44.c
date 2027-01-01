// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x46C - 0x3B8];
    /* 0x046C */ s32 unk_0x046C; /* frames left, pressing buttons shortens it */
    /* 0x0470 */ s32 unk_0x0470; /* frames left of the shake offset */
    /* 0x0474 */ Vec3f unk_0x0474; /* shake offset */
    /* 0x0480 */ s32 unk_0x0480;
    /* 0x0484 */ u8 unk_0x0484;
    /* 0x0485 */ u8 unk_0x0485[0x1350 - 0x485];
    /* 0x1350 */ JPABaseEmitter* mEmitter;
} UnkPlayer;

extern const f32 lbl_80540360; /* 0.0f */
extern const f32 lbl_8054036C; /* 1.0f */
extern const f32 lbl_805403AC; /* -1.0f */

u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u32 fn_80246D1C(UnkPlayer* player, u32 mask);
void fn_8024E3D8(UnkPlayer* player);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
void fn_80268B3C(UnkPlayer* player);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_sub(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}
