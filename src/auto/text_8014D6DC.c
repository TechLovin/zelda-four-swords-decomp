// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x230 - 0x48];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x284 - 0x234];
    /* 0x284 */ Vec3f unk_0x284; // mPos when it touched the tile
} UnkActor;

extern const f32 lbl_8053D128; // 0.0f
extern const f32 lbl_8053D12C; // 0.5f
extern const f32 lbl_8053D160;
extern const f32 lbl_8053D178;
extern const f32 lbl_8053D198;

u16 fn_802265FC(const Vec2f* pos, s32 layer);
u8 fn_802DE9A0(void);
u8 fn_802DEB58(void);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void UnkActor_stop(UnkActor* self) {
    Vec3f_set(&self->unk_0x284, self->mPos.x, self->mPos.y, self->mPos.z);
    self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_8053D128;
}
