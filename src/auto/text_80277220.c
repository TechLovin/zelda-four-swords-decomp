// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mFlags;
} JPABaseEmitter;

typedef struct UnkEmitterCallback {
    /* 0x00 */ void* vtable;
    /* 0x04 */ Vec3f mPos;
} UnkEmitterCallback;

/* same object as in text_80281A90.c */
typedef struct UnkPlayer {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x350 - 0x14];
    /* 0x0350 */ Vec3f unk_0x350; /* added to mPos every frame */
    /* 0x035C */ u8 unk_0x035C[0x3B4 - 0x35C];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x3FA - 0x3B8];
    /* 0x03FA */ u8 mAnimTimer;
    /* 0x03FB */ u8 mAnimFrame;
    /* 0x03FC */ u8 unk_0x3FC; /* frames in this state */
    /* 0x03FD */ u8 unk_0x03FD[0x45C - 0x3FD];
    /* 0x045C */ s32 unk_0x45C; /* animation, 0-4 */
    /* 0x0460 */ u8 unk_0x0460[0x136C - 0x460];
    /* 0x136C */ JPABaseEmitter* unk_0x136C;
    /* 0x1370 */ JPABaseEmitter* unk_0x1370; /* on tile type 0x39 */
    /* 0x1374 */ u8 unk_0x1374[0x1398 - 0x1374];
    /* 0x1398 */ UnkEmitterCallback unk_0x1398;
    /* 0x13A8 */ UnkEmitterCallback unk_0x13A8;
} UnkPlayer;

extern const f32 lbl_80540288;
extern const f32 lbl_8054028C; /* 0.0f */
extern const f32 lbl_805402A4;

u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7,
                            f32 scale);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
void fn_80268B3C(UnkPlayer* player);
void fn_802808E8(UnkPlayer* player, f32 speed);

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void JPABaseEmitter_becomeInvalidEmitter(JPABaseEmitter* emitter) {
    emitter->mFlags |= 1;
    emitter->mMaxFrame = 1;
}
