// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec3f {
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
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct UnkBox {
    void getCenter(Vec2f* center) const {
        center->x = 0.5f * (left - right) + right;
        center->y = 0.5f * (top - bottom) + bottom;
    }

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
    /* 0x094 */ u8 unk_0x094[0x234 - 0x94];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x240 - 0x23C];
    /* 0x240 */ JPABaseEmitter* mEmitter;
};

extern "C" {
UnkScene* fn_802D6A9C(void);
void fn_801F5938(UnkActor* self);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80106EE0(UnkActor* self) {
    fn_801F5938(self);
    self->unk_0x234 = self->unk_0x090 & 0xF;
    self->unk_0x238 = (self->unk_0x090 >> 4) & 0xF;

    s32 type = self->unk_0x234;
    Vec3f pos;
    UnkBox box = fn_802D6A9C()->unk_0xCC;
    Vec2f center;

    box.getCenter(&center);
    pos.set(center.x, center.y, 0.0f);
    switch (type) {
    case 0:
        self->mEmitter = fn_8013CC50(self->mLayer, &pos, 0x505, 0, 0, 0, 0, 1, 1.0f);
        break;
    case 1:
        self->mEmitter = fn_8013CC50(self->mLayer, &pos, 0x504, 0, 0, 0, 0, 1, 1.0f);
        break;
    }
    if (self->mEmitter != 0) {
        self->mEmitter->setStatus(JPABaseEmitter::STATUS_STOP_EMIT);
    }
}
#pragma cplusplus reset
