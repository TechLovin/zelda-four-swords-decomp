// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec3f {
    Vec3f() {}
    Vec3f(f32 x, f32 y, f32 z) { set(x, y, z); }

    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Vec2f {
    Vec2f() {}
    Vec2f(f32 newX, f32 newY) {
        x = newX;
        y = newY;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

inline f32 lerp(f32 ratio, f32 start, f32 end) {
    return ratio * (end - start) + start;
}

struct UnkBox {
    void getCenter(Vec2f* center) const {
        center->x = 0.5f * (left - right) + right;
        center->y = 0.5f * (top - bottom) + bottom;
    }
    Vec2f getCenter() const { return Vec2f(0.5f * (left - right) + right, 0.5f * (top - bottom) + bottom); }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
};

struct JPABaseEmitter {
    enum {
        STATUS_STOP_EMIT = 0x01
    };

    void setStatus(u32 status) { mStatus |= status; }

    /* 0x00 */ u8 unk_0x00[0xF4];
    /* 0xF4 */ u32 mStatus;
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x90 - 0x8];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 unk_0x231;
    /* 0x232 */ u8 unk_0x232[0x23C - 0x232];
    /* 0x23C */ JPABaseEmitter* mEmitter;
};

extern "C" {
UnkScene* fn_802D6A9C(void);
void fn_801F5938(UnkActor* self);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8012D6E8(UnkActor* self) {
    fn_801F5938(self);
    self->unk_0x230 = self->unk_0x090 & 1;
    self->unk_0x231 = (self->unk_0x090 >> 1) & 1;
    if (self->mEmitter == 0) {
        Vec3f pos;
        UnkBox box = fn_802D6A9C()->unk_0xCC;
        Vec2f center;

        box.getCenter(&center);
        pos.set(center.x, center.y, 0.0f);
        self->mEmitter = fn_8013CC50(self->mLayer, &pos, 0x58, 1, 0, 0, 0, 1, 1.0f);
    }
    if (self->mEmitter != 0) {
        self->mEmitter->setStatus(JPABaseEmitter::STATUS_STOP_EMIT);
    }
}
#pragma cplusplus reset
