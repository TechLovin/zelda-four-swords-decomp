// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct ResTIMG {
    /* 0x0 */ u8 format;
    /* 0x1 */ u8 transparency;
    /* 0x2 */ u16 width;
    /* 0x4 */ u16 height;
};

struct UnkVec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;

    void set(f32 newX, f32 newY) {
        x = newX;
        y = newY;
    }
};

struct Vec3f {
    Vec3f() {}
    Vec3f(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }
    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    Vec3f& operator-=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x - *(const __vec2x32float__*)&other.x;
        z -= other.z;
        return *this;
    }

    f32 squared() const { return x * x + y * y + z * z; }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

static inline Vec3f operator-(const Vec3f& a, const Vec3f& b) {
    Vec3f diff(a);

    diff -= b;
    return diff;
}

struct Rect {
    void set(f32 newLeft, f32 newTop, f32 newRight, f32 newBottom) {
        left = newLeft;
        top = newTop;
        right = newRight;
        bottom = newBottom;
    }

    f32 getCenterX() const { return right + 0.5f * (left - right); }
    f32 getCenterY() const { return bottom + 0.5f * (top - bottom); }
    void getCenter(Vec3f* center) const {
        f32 x = right + 0.5f * (left - right);
        f32 y = bottom + 0.5f * (top - bottom);

        center->x = x;
        center->y = y;
        center->z = 0.0f;
    }
    Vec3f getCenter() const {
        f32 x = right + 0.5f * (left - right);
        f32 y = bottom + 0.5f * (top - bottom);

        return Vec3f(x, y, 0.0f);
    }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

/* same object as in text_80289F6C.c and text_802896A8.c */
struct UnkStruct_80289F6C {
    /* 0x08 */ virtual void virtual_0x08();
    /* 0x0C */ virtual void virtual_0x0C();
    /* 0x10 */ virtual void virtual_0x10();
    /* 0x14 */ virtual void virtual_0x14();
    /* 0x18 */ virtual void virtual_0x18();
    /* 0x1C */ virtual void virtual_0x1C();
    /* 0x20 */ virtual void virtual_0x20();
    /* 0x24 */ virtual void virtual_0x24();
    /* 0x28 */ virtual void virtual_0x28();
    /* 0x2C */ virtual void virtual_0x2C();
    /* 0x30 */ virtual void virtual_0x30();
    /* 0x34 */ virtual bool virtual_0x34(); /* is it switched on? */

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect mRect; /* relative to mPos */
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 unk_0x090; /* placement parameters */
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ UnkVec2 unk_0x230; /* unk_0x238 in texture repeats */
    /* 0x238 */ UnkVec2 unk_0x238; /* size */
    /* 0x240 */ ResTIMG* unk_0x240;
    /* 0x244 */ u8 unk_0x244; /* is it extending? */

    /* 0, 1: along y; 2, 3: along x */
    s32 getDirection() const { return (unk_0x090 >> 12) & 0x1F; }
    /* full extent in tiles */
    s32 getParam17() const { return (unk_0x090 >> 17) & 0x1F; }
};

extern "C" {
extern f32 lbl_80539D44[];     /* __float_epsilon */
extern const f32 lbl_80540464; /* 0.0f */

void fn_801F0E34(UnkStruct_80289F6C* self, u32 soundId, s32 arg2);
void fn_8022DF48(s32 player);
void fn_8022E088(s32 player, s32 index, Vec3f* pos);
s32 fn_8023DE58(s32 player); /* the player's layer */
void fn_8023DF68(s32 player, const Vec3f& offset);
}

static inline bool isZero(const Vec3f& v) {
    return v.squared() <= 32.0f * lbl_80539D44[0];
}

static inline bool isPlayerLayer(s32 layer, s32 player) {
    s32 playerLayer = fn_8023DE58(player);

    return playerLayer == layer;
}

static inline bool isInside(const Vec3f* pos, f32 left, f32 top, f32 right, f32 bottom) {
    return pos->x >= left && pos->y >= top && pos->x < right && pos->y < bottom;
}

/* Is any of the player's 8 points inside the actor's rect? */
static inline bool isPlayerOn(const UnkStruct_80289F6C* self, s32 player) {
    if (!isPlayerLayer(self->mLayer, player)) {
        return false;
    }
    for (s32 i = 0; i < 8; i++) {
        Vec3f pos;

        fn_8022E088(player, i, &pos);
        pos -= self->mPos;
        pos.z = lbl_80540464;
        if (isInside(&pos, self->mRect.left, self->mRect.top, self->mRect.right, self->mRect.bottom)) {
            fn_8022DF48(player);
            return true;
        }
    }
    return false;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80289A88(UnkStruct_80289F6C* self) {
    Vec3f prevCenter;
    Vec3f center;

    if (self->virtual_0x34()) {
        if (self->unk_0x244 == 0) {
            fn_801F0E34(self, 0x30041, 0);
        }
        self->unk_0x244 = 1;
    } else if ((self->unk_0x090 & 0x7F) == 0) {
        if (self->unk_0x244 == 1) {
            fn_801F0E34(self, 0x30041, 0);
        }
        self->unk_0x244 = 0;
    }

    if (self->unk_0x244 != 0) {
        if (self->getDirection() < 2) {
            self->unk_0x238.x += 1.0f;
            if (self->unk_0x238.x >= self->getParam17() * 16) {
                self->unk_0x238.x = self->getParam17() * 16;
            }
        } else {
            self->unk_0x238.y += 1.0f;
            if (self->unk_0x238.y >= self->getParam17() * 16) {
                self->unk_0x238.y = self->getParam17() * 16;
            }
        }
    } else {
        if (self->getDirection() < 2) {
            self->unk_0x238.x -= 1.0f;
            if (self->unk_0x238.x <= 0.0f) {
                self->unk_0x238.x = 0.0f;
            }
        } else {
            self->unk_0x238.y -= 1.0f;
            if (self->unk_0x238.y <= 0.0f) {
                self->unk_0x238.y = 0.0f;
            }
        }
    }

    self->mRect.getCenter(&prevCenter);

    switch (self->getDirection()) {
    case 0:
        self->mRect.set(0.0f, 3.0f, self->unk_0x238.x, self->unk_0x238.y - 3.0f);
        break;
    case 1:
        self->mRect.set(-self->unk_0x238.x, 3.0f, 0.0f, self->unk_0x238.y - 3.0f);
        break;
    case 2:
        self->mRect.set(3.0f, 0.0f, self->unk_0x238.x - 3.0f, self->unk_0x238.y);
        break;
    case 3:
        self->mRect.set(3.0f, -self->unk_0x238.y, self->unk_0x238.x - 3.0f, 0.0f);
        break;
    }

    self->unk_0x230.set(self->unk_0x238.x / self->unk_0x240->width, self->unk_0x238.y / self->unk_0x240->height);
    self->mRect.getCenter(&center);

    for (s32 i = 0; i < 4; i++) {
        if (isPlayerOn(self, i) && !isZero(center - prevCenter)) {
            fn_8023DF68(i, center - prevCenter);
        }
    }
}
#pragma cplusplus reset
