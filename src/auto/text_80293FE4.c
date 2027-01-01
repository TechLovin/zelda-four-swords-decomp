// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* Partial player layout: only the fields used here */
typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x398 - 0x14];
    /* 0x0398 */ Vec3f unk_0x398; // start of the move
    /* 0x03A4 */ Vec3f mTargetPos;
    /* 0x03B0 */ u8 unk_0x3B0[0x3B4 - 0x3B0];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3F8 - 0x3B8];
    /* 0x03F8 */ u8 mFrameTimer;
    /* 0x03F9 */ u8 mFrame;
    /* 0x03FA */ u8 unk_0x3FA[0x3FC - 0x3FA];
    /* 0x03FC */ u8 unk_0x3FC; // frame counter
    /* 0x03FD */ u8 unk_0x3FD[0xCE0 - 0x3FD];
    /* 0x0CE0 */ s32 unk_0xCE0;
    /* 0x0CE4 */ s32 unk_0xCE4;
    /* 0x0CE8 */ u8 unk_0xCE8[0xCEB - 0xCE8];
    /* 0x0CEB */ u8 unk_0xCEB;
    /* 0x0CEC */ u8 unk_0xCEC;
    /* 0x0CED */ u8 unk_0xCED[0xCF4 - 0xCED];
    /* 0x0CF4 */ s32 unk_0xCF4;
    /* 0x0CF8 */ u8 unk_0xCF8[0x124D - 0xCF8];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_80540614; // 32.0f
extern const f32 lbl_80540648; // 0.5f

u8 fn_80240670(UnkPlayer* player);
void fn_80241454(UnkPlayer* player, s8 arg1);
s32 fn_8024189C(UnkPlayer* player);
void fn_8024F0E8(UnkPlayer* player, s32 sound);
u8 fn_80251AEC(UnkPlayer* player, s32 state); // requests a state change
u8 fn_8025F684(UnkPlayer* player);
void fn_8026152C(UnkPlayer* player, u8 isSlow);
void fn_80265D8C(UnkPlayer* player);
void fn_80268B3C(UnkPlayer* player);
void fn_8027E5BC(UnkPlayer* player, f32 speed); // moves towards mTargetPos
void fn_8027EE84(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);
u8 fn_80303750(s32 index);
void fn_803037D4(s32 index, s32 arg1);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline void Vec3f_sub(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    Vec3f diff;

    Vec3f_copy(&diff, a);
    Vec3f_subFrom(&diff, b);
    Vec3f_copy(dst, &diff);
}

static inline f32 Vec3f_squared(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

static inline BOOL Vec3f_isZero(const Vec3f* self) {
    return Vec3f_squared(self) <= lbl_80540614 * lbl_80539D44[0];
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}
