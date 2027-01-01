// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBF0 {
    /* 0x00 */ u8 unk_0x00[0xA0];
    /* 0xA0 */ s32 unk_0xA0;
    /* 0xA4 */ s32 unk_0xA4;
} UnkBF0;

/* Partial player layout: only the fields used here */
typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mIndex;
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x014[0x3B4 - 0x14];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x3DC */ s32 mDirection;
    /* 0x3E0 */ u8 unk_0x3E0[0x3F8 - 0x3E0];
    /* 0x3F8 */ u8 mFrameTimer;
    /* 0x3F9 */ u8 mFrame;
    /* 0x3FA */ u8 unk_0x3FA[0xBF0 - 0x3FA];
    /* 0xBF0 */ UnkBF0* unk_0xBF0;
    /* 0xBF4 */ u8 unk_0xBF4[0xD94 - 0xBF4];
    /* 0xD94 */ s32 unk_0xD94;
    /* 0xD98 */ s32 unk_0xD98;
    /* 0xD9C */ s32 unk_0xD9C;
} UnkPlayer;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ Vec3f mPrevPos;
} UnkActor;

extern const Vec3f lbl_8046BDA8[4]; // offset per direction
extern const u8 lbl_8046C098[4][8]; // walk frames per direction
extern const f32 lbl_80540378;      // 1.5f
extern const f32 lbl_805403B8;      // 0.1f

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
u8 fn_802265DC(const Vec3f* pos, s32 layer, s32 arg2);
f32 fn_8022C76C(s32 index); /* y input */
f32 fn_8022C82C(s32 index); /* x input */
f32 fn_80047090(const Vec3f* v); /* PSVECMag */
u32 fn_80246B10(UnkPlayer* player, u32 mask);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);
s32 fn_8024FF84(UnkPlayer* player);
u8 fn_80250090(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
void fn_80261480(UnkPlayer* player);
u8 fn_802684A4(UnkPlayer* player, const Vec3f* pos, s32 layer);
void fn_80268B3C(UnkPlayer* player);
s32 fn_80275D9C(UnkPlayer* player);
void fn_8027EB04(UnkPlayer* player);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline f32 getMoveDistance(const UnkActor* actor) {
    Vec3f temp;
    Vec3f diff;

    Vec3f_copy(&temp, &actor->mPos);
    Vec3f_subFrom(&temp, &actor->mPrevPos);
    Vec3f_copy(&diff, &temp);
    return fn_80047090(&diff);
}
