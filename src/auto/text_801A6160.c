// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma cplusplus on
#pragma exceptions on

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;

    Vec2f(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }
}; // size 0x8

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;

    Vec3f() {}
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Vec3f& operator=(const Vec3f& other) {
        f32 otherZ = other.z;
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;

        z = otherZ;
        *(__vec2x32float__*)&x = xy;
        return *this;
    }
}; // size 0xC

struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;

    Rect() {}
    Rect(const Rect& other) {
        left = other.left;
        top = other.top;
        right = other.right;
        bottom = other.bottom;
    }
    void move(const Vec2f& offset) {
        left += offset.x;
        top += offset.y;
        right += offset.x;
        bottom += offset.y;
    }
}; // size 0x10

// Same actor as in text_801A4D74.c
class UnkActor {
public:
    virtual void unkVirtual_0x08();
    virtual void unkVirtual_0x0C();
    virtual void unkVirtual_0x10();
    virtual void unkVirtual_0x14();
    virtual void unkVirtual_0x18();
    virtual void unkVirtual_0x1C();
    virtual void unkVirtual_0x20();
    virtual void unkVirtual_0x24();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x70 - 0x48];
    /* 0x070 */ Rect unk_0x070; // hit box, relative to the position
    /* 0x080 */ u8 unk_0x080[0xA4 - 0x80];
    /* 0x0A4 */ s32 unk_0x0A4;
    /* 0x0A8 */ s32 unk_0x0A8; // frames left until the defeated actor goes away
    /* 0x0AC */ u8 unk_0x0AC[0xB0 - 0xAC];
    /* 0x0B0 */ u32 unk_0x0B0; // how the actor reacts to each kind of hit
    /* 0x0B4 */ u8 unk_0x0B4[0xBC - 0xB4];
    /* 0x0BC */ s32 unk_0x0BC;
    /* 0x0C0 */ u8 unk_0x0C0[0x108 - 0xC0];
    /* 0x108 */ s32 mHealth;
};

extern "C" {
extern s32 lbl_8053A100;
extern const f32 lbl_8053E5D0; /* 1.0f */
extern const f32 lbl_8053E5D4; /* 0.0f */

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
s32 fn_801A41D8(UnkActor* self, const Rect* rect, Vec2f* center);
s32 fn_801A4754(UnkActor* self, const Rect* rect, Vec2f* center);
s32 fn_801A4D74(UnkActor* self, const Rect* rect, Vec2f* center);
s32 fn_801A4FB4(UnkActor* self);
s32 fn_801A5400(UnkActor* self, const Rect* rect, Vec2f* center);
f32 fn_801EE4F0(UnkActor* self);
u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
u8 fn_801F305C(UnkActor* self);
u8 fn_802242F4(UnkActor* self);
s32 fn_801A6160(UnkActor* self);
}

// Counts down to the end of a defeated actor; TRUE while it is running
static inline BOOL updateDefeat(UnkActor* self) {
    s32 timer = self->unk_0x0A8;

    if (timer != 0) {
        if (timer == 30) {
            f32 scale = fn_801EE4F0(self);

            if (scale < lbl_8053E5D0) {
                scale = lbl_8053E5D0;
            }
            fn_8013CC50(self->mLayer, &self->mPos, 0x17C, 0, 1, 0, 0, 1, scale);
        }
        if (timer - 1 <= 0) {
            self->unkVirtual_0x24();
        }
        self->unk_0x0A8 = timer - 1;
        return TRUE;
    }
    return FALSE;
}

s32 fn_801A6160(UnkActor* self) {
    Rect rect(self->unk_0x070);
    Vec2f center(self->mPos.x, self->mPos.y - self->mPos.z);
    s32 timer = self->unk_0x0A8;
    s32 result = 0;
    s32 hit;

    if (timer != 0) {
        if (timer == 30) {
            f32 scale = fn_801EE4F0(self);

            if (scale < lbl_8053E5D0) {
                scale = lbl_8053E5D0;
            }
            fn_8013CC50(self->mLayer, &self->mPos, 0x17C, 0, 1, 0, 0, 1, scale);
        }
        if (timer - 1 <= 0) {
            self->unkVirtual_0x24();
        }
        self->unk_0x0A8 = timer - 1;
        return 1;
    }
    if (self->mHealth > 0 && fn_802242F4(self)) {
        return 1;
    }
    if (self->unk_0x0B0 == 0 || self->mHealth <= 0) {
        return 0;
    }

    lbl_8053A100 = -1;
    rect.move(center);
    if ((hit = fn_801A5400(self, &rect, &center)) != 0) {
        result = 3;
    } else if ((hit = fn_801A4D74(self, &rect, &center)) != 0) {
        result = 3;
    } else if ((hit = fn_801A4754(self, &rect, &center)) != 0) {
        result = 1;
    } else if ((hit = fn_801A41D8(self, &rect, &center)) == 0x32) {
        result = 1;
    }
    if (hit == 0xFF) {
        return 0;
    }
    if (result <= 1 && fn_801A4FB4(self)) {
        result = 2;
    }

    if (self->unk_0x0A4 != 0) {
        if (self->mPos.z > lbl_8053E5D4) {
            self->mVelocity = Vec3f(self->mVelocity.x, self->mVelocity.y, lbl_8053E5D4);
            self->mPos = Vec3f(self->mPos.x, self->mPos.y, self->mPos.z - lbl_8053E5D0);
        } else {
            self->mPos = Vec3f(self->mPos.x, self->mPos.y, lbl_8053E5D4);
        }
        self->unk_0x0A4--;
        result = 1;
        if (fn_801F305C(self)) {
            if (self->unk_0x0BC == 3) {
                self->mVelocity = Vec3f(lbl_8053E5D4, lbl_8053E5D4, lbl_8053E5D4);
            }
            result = 2;
            fn_801F2618(self, 0, 0);
        }
    }
    if (result > 1) {
        self->unk_0x0A4 = 0;
    }
    return result;
}
