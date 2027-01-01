// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* the parent of the 'SLR4' actor, see text_80175024.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x23C - 0x9C];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 mFrameTimer;
    /* 0x244 */ u8 unk_0x244[0x25C - 0x244];
    /* 0x25C */ s32 unk_0x25C; /* timer of unk_0x274 */
    /* 0x260 */ u8 unk_0x260[0x264 - 0x260];
    /* 0x264 */ s32 mFrameIndex;
    /* 0x268 */ u8 unk_0x268[0x274 - 0x268];
    /* 0x274 */ s32 unk_0x274; /* counts from 0 to 5 */
    /* 0x278 */ u8 unk_0x278[0x280 - 0x278];
    /* 0x280 */ s32 mFrame;
    /* 0x284 */ u8 unk_0x284[0x29C - 0x284];
    /* 0x29C */ s32 mState;
    /* 0x2A0 */ s32 mPrevState;
    /* 0x2A4 */ u8 mAnimDone;
} UnkActor;

/* animation tables, the first index of the 2D ones is the direction */
typedef struct UnkAnimTables {
    /* 0x000 */ Vec2f effectOffsets[4];
    /* 0x020 */ s32 frames0[4][4];
    /* 0x060 */ s32 unk_0x060[4];
    /* 0x070 */ s32 durations0[4];
    /* 0x080 */ s32 frames1[4][8];
    /* 0x100 */ s32 durations1[8];
    /* 0x120 */ s32 frames2[4][6];
    /* 0x180 */ s32 durations2[6];
} UnkAnimTables;

extern UnkAnimTables lbl_804A08C0;
extern const f32 lbl_8053DAB8;
extern const f32 lbl_8053DAC0;
extern const f32 lbl_8053DAC8;
extern const f32 lbl_8053DB10;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}
