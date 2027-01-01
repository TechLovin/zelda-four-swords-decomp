// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ otherXY = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = otherXY;
        z = otherZ;
    }

    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ otherXY = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = otherXY;
        z = otherZ;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct TBox2 {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
};

/* 'WARP' actor, as in text_80298978.c; also used for the 'DOOR' actors, which share the start */
struct UnkWarp {
    /* layer the warp leads to, from its spawn parameters */
    s32 getDestLayer() const {
        s32 layer = (mParams >> 24) & 7;

        return layer == 0 ? layer : layer + 7;
    }

    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x244 - 0x94];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
};

/* same actor as in text_80298978.c and text_8029B2EC.c */
struct UnkActor {
    s32 getDestLayer() const {
        s32 layer = (mParams >> 7) & 0x1F;

        return layer == 0 ? 0 : layer + 7;
    }

    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ TBox2 mBox; /* relative to mPos */
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x244 - 0x94];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x25C - 0x248];
    /* 0x25C */ s32 mWarpIds[4];     /* warps from the other layer to this one */
    /* 0x26C */ s32 mExitWarpIds[4]; /* warps from this layer to the other one */
    /* 0x27C */ s32 mFlameIds[4];
    /* 0x28C */ s32 mDoorIds[4];
    /* 0x29C */ s32 mWarpCount;
    /* 0x2A0 */ s32 mExitWarpCount;
    /* 0x2A4 */ s32 mFlameCount;
    /* 0x2A8 */ s32 mDoorCount;
    /* 0x2AC */ u8 unk_0x2AC[0x2B5 - 0x2AC];
    /* 0x2B5 */ u8 unk_0x2B5;
    /* 0x2B6 */ u8 unk_0x2B6[0x2DC - 0x2B6];
    /* 0x2DC */ Vec2f mWarpPos[4];
    /* 0x2FC */ u8 unk_0x2FC[0x320 - 0x2FC];
    /* 0x320 */ u16 unk_0x320[6][6]; /* tiles under the actor, layer 1 */
    /* 0x368 */ u16 unk_0x368[6][6]; /* tiles under the actor, layer 0 */
    /* 0x3B0 */ u16 unk_0x3B0[6][6]; /* tiles */
};

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
};

extern "C" {
extern const f32 lbl_80540674; /* 0.0f */
extern const f32 lbl_80540678; /* 8.0f */
extern const f32 lbl_8054067C; /* 16.0f */
extern const f32 lbl_8054068C; /* 2.0f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */
u16 fn_80226850(const Vec3f* pos, s32 layer);         /* the tile at a position */
UnkScene* fn_802D6A9C(void);
}

/* remembers the 6 x 6 tiles under the actor, and chooses the ones to put there */
static inline void UnkActor_initTiles(UnkActor* self) {
    Vec3f pos;
    Vec3f start;

    start = self->mPos;
    start.x += self->mBox.x0;
    start.y += self->mBox.y0;
    start.x += lbl_80540678;
    start.y += lbl_80540678;
    start.z = lbl_80540674;

    pos = start;
    for (int i = 0; i < 6; i++) {
        pos.y = start.y;
        for (int j = 0; j < 6; j++) {
            self->unk_0x320[i][j] = fn_80226850(&pos, 1);
            self->unk_0x368[i][j] = fn_80226850(&pos, 0);
            if (self->unk_0x2B5 == 0) {
                if (self->unk_0x244 == 0 || self->unk_0x244 == 2) {
                    self->unk_0x3B0[i][j] = 0x78;
                } else {
                    self->unk_0x3B0[i][j] = 0x360;
                }
            }
            pos.y += lbl_8054067C;
        }
        pos.x += lbl_8054067C;
    }
    self->unk_0x2B5 = 1;
}

static inline bool isInside(const Vec3f& pos, f32 left, f32 top, f32 right, f32 bottom) {
    return pos.x >= left && pos.y >= top && pos.x < right && pos.y < bottom;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8029AE58(UnkActor* self) {
    Vec3f warpPos;
    Vec3f pos;
    Vec3f start;

    start = self->mPos;
    start.x += self->mBox.x0;
    start.y += self->mBox.y0;
    start.x += lbl_80540678;
    start.y += lbl_80540678;
    start.z = lbl_80540674;

    pos = start;
    for (int i = 0; i < 6; i++) {
        pos.y = start.y;
        for (int j = 0; j < 6; j++) {
            self->unk_0x320[0][i * 6 + j] = fn_80226850(&pos, 1);
            self->unk_0x368[0][i * 6 + j] = fn_80226850(&pos, 0);
            if (self->unk_0x2B5 == 0) {
                if (self->unk_0x244 == 0 || self->unk_0x244 == 2) {
                    self->unk_0x3B0[0][i * 6 + j] = 0x78;
                } else {
                    self->unk_0x3B0[0][i * 6 + j] = 0x360;
                }
            }
            pos.y += lbl_8054067C;
        }
        pos.x += lbl_8054067C;
    }
    self->unk_0x2B5 = 1;

    s32 warpId = -1;
    s32 flameId = -1;
    s32 doorId = -1;
    f32 left = self->mBox.x0 + self->mPos.x;
    f32 top = self->mBox.y0 + self->mPos.y;
    f32 right = self->mBox.x1 + self->mPos.x;
    f32 bottom = self->mBox.y1 + self->mPos.y;

    while (TRUE) {
        warpId = fn_801F78F4(fn_801F856C(), 'WARP', warpId);
        if (warpId < 0) {
            break;
        }

        UnkWarp* warp = (UnkWarp*)fn_801F666C(fn_801F856C(), warpId);
        if (warp != NULL && fn_802D6A9C()->unk_0x14 == warp->unk_0x244 &&
            fn_802D6A9C()->unk_0x18 == warp->unk_0x248) {
            if (warp->mLayer == self->getDestLayer() && self->mLayer == warp->getDestLayer()) {
                if (self->mWarpCount < 4) {
                    self->mWarpIds[self->mWarpCount] = warpId;
                    self->mWarpCount++;
                }
            } else if (self->getDestLayer() == warp->getDestLayer() && self->mLayer == warp->mLayer) {
                if (self->mExitWarpCount < 4) {
                    self->mExitWarpIds[self->mExitWarpCount] = warpId;
                    self->mExitWarpCount++;

                    warpPos = warp->mPos;
                    switch ((s32)(warp->mParams & 0x7F)) {
                        case 0:
                        case 3:
                            warpPos.y -= lbl_8054068C;
                            break;
                        case 1:
                        case 2:
                            warpPos.y += lbl_8054068C;
                            break;
                        case 0x17:
                            warpPos.x += lbl_8054068C;
                            break;
                    }
                    warp->mPos = warpPos;
                }
            }
        }
    }

    for (int i = 0; i < self->mWarpCount; i++) {
        UnkWarp* warp = (UnkWarp*)fn_801F666C(fn_801F856C(), self->mWarpIds[i]);
        if (warp != NULL) {
            self->mWarpPos[i].x = warp->mPos.x;
            self->mWarpPos[i].y = warp->mPos.y;
        }
    }

    while (TRUE) {
        flameId = fn_801F78F4(fn_801F856C(), 'FLME', flameId);
        if (flameId < 0) {
            break;
        }
        if (fn_801F666C(fn_801F856C(), flameId) != NULL) {
            if (self->mFlameCount >= 4) {
                break;
            }
            self->mFlameIds[self->mFlameCount] = flameId;
            self->mFlameCount++;
        }
    }

    while (TRUE) {
        doorId = fn_801F78F4(fn_801F856C(), 'DOOR', doorId);
        if (doorId < 0) {
            break;
        }

        UnkWarp* door = (UnkWarp*)fn_801F666C(fn_801F856C(), doorId);
        if (door != NULL && isInside(door->mPos, left, top, right, bottom)) {
            if (self->mDoorCount >= 4) {
                break;
            }
            self->mDoorIds[self->mDoorCount] = doorId;
            self->mDoorCount++;
        }
    }
}
#pragma cplusplus reset
