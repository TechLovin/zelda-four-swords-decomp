// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Box2f {
    /* 0x0 */ Vec2f min;
    /* 0x8 */ Vec2f max;
}; // size 0x10

struct UnkScene {
    const Box2f& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }

    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ Box2f unk_0xCC; // layers 0-7
    /* 0xDC */ Box2f unk_0xDC; // layers 8 and up
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x23C - 0x18];
    /* 0x23C */ Box2f unk_0x23C; // free area around mPos
};

extern "C" {
u32 fn_80067334(f64 value);                   /* __cvt_fp2unsigned */
u16 fn_80226850(const Vec3f* pos, s32 layer); /* the tile at a position */
UnkScene* fn_802D6A9C(void);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802BDCC0(UnkActor* self) {
    s32 layer = self->mLayer;
    if (layer < 8) {
        self->unk_0x23C = fn_802D6A9C()->getLayerBox(layer);
        return;
    }

    Vec3f point(self->mPos);
    u32 x = fn_80067334(point.x) & ~7;
    u32 y = fn_80067334(point.y) & ~7;

    point.set(x, y, 0.0f);
    for (s32 i = 0; i < 64; i++) {
        if (point.x >= 512.0f) {
            point.x = 512.0f;
            break;
        }
        u16 tile = fn_80226850(&point, self->mLayer);
        if (tile >= 8 && tile < 16 && (tile & 1)) {
            break;
        }
        point.x += 8.0f;
    }
    self->unk_0x23C.max.x = point.x;

    point.x = x;
    for (s32 i = 0; i < 64; i++) {
        if (point.x < 8.0f) {
            point.x = 0.0f;
            break;
        }
        u16 tile = fn_80226850(&point, self->mLayer);
        if (tile >= 8 && tile < 16 && (tile & 1)) {
            point.x += 8.0f;
            break;
        }
        point.x -= 8.0f;
    }
    self->unk_0x23C.min.x = point.x;

    point.set(x, y, 0.0f);
    for (s32 i = 0; i < 64; i++) {
        if (point.y >= 512.0f) {
            point.y = 512.0f;
            break;
        }
        u16 tile = fn_80226850(&point, self->mLayer);
        if (tile >= 8 && tile < 16 && (tile & 1)) {
            break;
        }
        point.y += 8.0f;
    }
    self->unk_0x23C.max.y = point.y;

    point.y = y;
    for (s32 i = 0; i < 64; i++) {
        if (point.y < 8.0f) {
            point.y = 0.0f;
            break;
        }
        u16 tile = fn_80226850(&point, self->mLayer);
        if (tile >= 8 && tile < 16 && (tile & 1)) {
            point.y += 8.0f;
            break;
        }
        point.y -= 8.0f;
    }
    self->unk_0x23C.min.y = point.y;
}
#pragma cplusplus reset
