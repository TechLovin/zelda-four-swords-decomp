// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) { copy(other); }

    void copy(const Vec3f& other) {
        __vec2x32float__ otherXY = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = otherXY;
        z = otherZ;
    }
    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }
    void add(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
    }
    void scale(f32 factor) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x * factor;
        z *= factor;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct JPABaseEmitter {
    enum {
        STATUS_STOP_EMIT = 0x01
    };

    void setStatus(u32 status) { mStatus |= status; }
    void becomeInvalidEmitter() {
        setStatus(STATUS_STOP_EMIT);
        mMaxFrame = 1;
    }

    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mStatus;
};

// same actor as in text_80295C40.c and text_8029B2EC.c
class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();

    s32 getParamsLayer() const {
        s32 layer = (mParams >> 7) & 0x1F;

        return layer == 0 ? 0 : layer + 7;
    }

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x54 - 0x48];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ u8 unk_0x060[0x90 - 0x60];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x2C4 - 0x94];
    /* 0x2C4 */ s32 mMoveTimer;    // frames left, counts down
    /* 0x2C8 */ s32 mMoveDuration; // start value of mMoveTimer
    /* 0x2CC */ s32 unk_0x2CC;
    /* 0x2D0 */ Vec3f mMoveVelocity;
    /* 0x2DC */ u8 unk_0x2DC[0x2FC - 0x2DC];
    /* 0x2FC */ JPABaseEmitter* mEmitters[2][2];
};

extern "C" {
u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
u8 fn_80235274(s32 player);
u8 fn_80238548(s32 player, s32 arg1, const Vec3f* pos, s32 arg3);
s32 fn_8023DE58(s32 player);          /* the player's layer */
const Vec3f* fn_8023E724(s32 player); /* the player's position */
}

static inline void releaseEmitter(JPABaseEmitter*& emitter) {
    if (emitter != 0) {
        emitter->becomeInvalidEmitter();
        emitter = 0;
    }
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80295EE8(UnkActor* self) {
    if (self->mMoveTimer <= 0) {
        self->unkVirtual_0x24();
        return;
    }

    if (self->mMoveDuration - self->mMoveTimer < 60) {
        self->mVelocity.copy(self->mMoveVelocity);
        self->mVelocity.scale(2.0f * ((self->mMoveTimer + 60 - self->mMoveDuration) / 60.0f));
        self->mPos.add(self->mVelocity);
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 2; j++) {
                if (self->mEmitters[i][j] != 0) {
                    Vec3f pos(self->mPos);

                    pos.x += (50.0f * i - 25.0f) * self->mScale.x;
                    pos.y += (50.0f * j - 25.0f) * self->mScale.x;
                    fn_8013CB44(self->mEmitters[i][j], &pos, 0, -1, 1);
                }
            }
        }
    } else {
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 2; j++) {
                releaseEmitter(self->mEmitters[i][j]);
            }
        }
        self->mVelocity.set(0.0f, 0.0f, 0.0f);
    }

    for (s32 i = 0; i < 4; i++) {
        if (fn_8023DE58(i) == self->getParamsLayer() && !fn_80235274(i)) {
            fn_80238548(i, 0, fn_8023E724(i), 0xC);
        }
    }
    self->mMoveTimer--;
}
#pragma cplusplus reset
