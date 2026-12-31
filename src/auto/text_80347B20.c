// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f; // size 0xC

typedef struct UnkActorParams {
    u32 unk_b0 : 3;
    u32 mSpeed : 2; /* 0: not moving, else the row of lbl_80472010 plus one */
    u32 unk_b5 : 3;
    u32 mDirection : 2;
    u32 unk_b10 : 13;
    u32 unk_b23 : 1;
    u32 unk_b24 : 3;
    u32 unk_b27 : 1;
    u32 unk_b28 : 3;
    u32 unk_b31 : 1;
} UnkActorParams; // size 0x4

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 pad_0x48[0x60 - 0x48];
    /* 0x060 */ Vec2f unk_0x60;
    /* 0x068 */ Vec2f unk_0x68;
    /* 0x070 */ u8 pad_0x70[0x80 - 0x70];
    /* 0x080 */ Vec2f unk_0x80;
    /* 0x088 */ Vec2f unk_0x88;
    /* 0x090 */ union {
        UnkActorParams mParams;
        u32 mParam;
    };
    /* 0x094 */ u8 pad_0x94[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 pad_0xB4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 pad_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ Vec3f unk_0x234;
    /* 0x240 */ u8 pad_0x240[0x24C - 0x240];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 mSpeed;
    /* 0x258 */ s32 mDirection;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ u8 pad_0x260[0x264 - 0x260];
    /* 0x264 */ u16 mTile;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ u8 unk_0x270;
    /* 0x271 */ u8 unk_0x271;
} UnkActor;

extern const Vec3f lbl_80472010[12]; /* velocities: 3 speeds of 4 directions */
extern const f32 lbl_80542438; /* 0.0f */
extern const f32 lbl_8054243C; /* 1.0f */
extern const f32 lbl_80542468; /* -4.0f */
extern const f32 lbl_8054246C; /* 4.0f */

s32 fn_80226850(Vec3f* pos, s32 layer); /* the tile at a position */

void fn_80347B20(UnkActor* self) {
    self->unk_0x60.x = lbl_80542468;
    self->unk_0x60.y = lbl_80542468;
    self->unk_0x68.x = lbl_8054246C;
    self->unk_0x68.y = lbl_8054246C;
    self->unk_0x80.x = lbl_80542468;
    self->unk_0x80.y = lbl_80542468;
    self->unk_0x88.x = lbl_8054246C;
    self->unk_0x88.y = lbl_8054246C;
    self->unk_0x108 = 8;
    self->mTile = 0;
    self->unk_0x26C = lbl_8054243C;
    self->unk_0x268 = lbl_80542438;
    self->unk_0x234.x = self->unk_0x234.y = self->unk_0x234.z = lbl_80542438;
    self->unk_0x270 = (self->mParam >> 8) & 1;
    self->unk_0x24C = 0x400;
    if (((self->mParam >> 4) & 1) == 1) {
        self->mState = 1;
        self->mTile = fn_80226850(&self->mPos, self->mLayer);
        self->unk_0xB0 = 0;
    } else {
        self->mState = 0;
        self->unk_0xB0 = 0x20000;
    }
    self->mSpeed = (self->mParam >> 27) & 3; /* 0: not moving */
    if (self->mSpeed != 0) {
        const Vec3f* velocity;

        self->mDirection = (self->mParam >> 22) & 3;
        velocity = &lbl_80472010[self->mDirection | ((self->mSpeed - 1) << 2)];
        self->mVelocity.x = velocity->x;
        self->mVelocity.y = velocity->y;
        self->mVelocity.z = velocity->z;
    }
    self->unk_0x250 = -1;
    self->unk_0x271 = self->mParam & 1;
    self->unk_0x25C = 0;
}
