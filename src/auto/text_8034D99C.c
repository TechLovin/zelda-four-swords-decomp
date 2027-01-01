// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

/* an actor taken by fn_8034D99C */
typedef struct UnkEntry_8034D99C {
    /* 0x00 */ u32 mName;
    /* 0x04 */ Vec3f mPos;
    /* 0x10 */ u32 mParams;
    /* 0x14 */ s32 unk_0x14;
} UnkEntry_8034D99C; // size 0x18

/* fn_8034DBF4 sets the fields from 0x230 on */
typedef struct UnkActor_8034D99C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x024;
    /* 0x030 */ u8 unk_0x030[0x80 - 0x30];
    /* 0x080 */ UnkRect unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x16C - 0x11D];
    /* 0x16C */ s32 unk_0x16C; /* shared by linked actors, -1 if none */
    /* 0x170 */ u8 unk_0x170[0x198 - 0x170];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ u32 mName;
    /* 0x1A4 */ u8 unk_0x1A4[0x1A8 - 0x1A4];
    /* 0x1A8 */ u8 unk_0x1A8;
    /* 0x1A9 */ u8 unk_0x1A9[0x260 - 0x1A9];
    /* 0x260 */ UnkEntry_8034D99C mEntries[8];
    /* 0x320 */ u8 unk_0x320[0x370 - 0x320];
    /* 0x370 */ s32 unk_0x370;
    /* 0x374 */ s32 mEntryCount;
    /* 0x378 */ u8 unk_0x378[0x380 - 0x378];
    /* 0x380 */ u8 unk_0x380;
    /* 0x381 */ u8 unk_0x381;
    /* 0x382 */ u8 unk_0x382;
    /* 0x383 */ u8 unk_0x383;
    /* 0x384 */ u8 unk_0x384;
    /* 0x385 */ u8 unk_0x385;
} UnkActor_8034D99C;

typedef struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor_8034D99C* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkActorManager;

UnkActorManager* fn_801F856C(void);
u16 fn_80226850(const Vec3f* pos, s32 layer); /* the tile at a position */

static inline u8 isInside(const Vec3f* pos, f32 left, f32 top, f32 right, f32 bottom) {
    u8 result = FALSE;

    if (pos->x >= left && pos->y >= top && pos->x < right && pos->y < bottom) {
        result = TRUE;
    }
    return result;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
