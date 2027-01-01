// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(f32 x_, f32 y_, f32 z_) {
        set(x_, y_, z_);
    }
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
        return *this;
    }

    Vec3f& operator-=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x - *(const __vec2x32float__*)&other.x;
        z -= other.z;
        return *this;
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

static inline Vec3f operator-(const Vec3f& a, const Vec3f& b) {
    Vec3f diff(a);

    diff -= b;
    return diff;
}

struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

// the actor fn_8028A894 initialises: a platform that rises while a player stands on it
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
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg1, s32 arg2);
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f mHomePos;
    /* 0x030 */ u8 unk_0x030[0x3C - 0x30];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkBox mBox;
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ Vec3f unk_0x230; // where the player is held
    /* 0x23C */ s32 mFrame;
    /* 0x240 */ u8 unk_0x240; // fully raised
    /* 0x244 */ f32 mHeight;
    /* 0x248 */ s32 mTimer;
    /* 0x24C */ s32 mPlayer; // -1 if none
};

extern "C" {
extern const f32 lbl_80540490; // 1.0f
extern const f32 lbl_80540494; // 0.0f
extern const f32 lbl_80540498; // 8.0f
extern const f32 lbl_8054049C; // 2.0f
extern const f32 lbl_805404A0; // 4.0f
extern const f32 lbl_805404A4; // 0.1f
extern const f32 lbl_805404A8; // 16.0f
extern const f32 lbl_805404AC; // 0.25f
extern const f32 lbl_805404B0; // -0.25f
extern const f32 lbl_805404B4; // 3.0f

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_802300EC(s32 player);
u8 fn_80230224(s32 player, s32 arg1);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 fn_80230AD4(s32 player);
s32 fn_80239470(UnkBox* box, s32 layer, s32 id); // player in the box, -1 if none
void fn_80239914(UnkBox* box, s32 layer, s32 id);
void fn_8023DFF4(s32 player, const Vec3f& offset);
Vec3f* fn_8023E724(s32 player); // the player's position
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8028A460(UnkActor* self) {
    UnkBox box;
    box.left = self->mBox.left;
    box.top = self->mBox.top;
    box.right = self->mBox.right;
    box.bottom = self->mBox.bottom;
    box.left += self->mPos.x;
    box.top += self->mPos.y;
    box.right += self->mPos.x;
    box.bottom += self->mPos.y;
    self->mVelocity.set(lbl_80540494, lbl_80540494, lbl_80540494);

    if (self->mTimer > 0) {
        self->mTimer--;
    }
    if (self->mPlayer >= 0) {
        if (self->mTimer == 0) {
            if (fn_80230224(self->mPlayer, 0)) {
                self->mPlayer = -1;
            }
        } else {
            Vec3f pos(self->unk_0x230);
            pos.y += lbl_80540498;
            if (self->mTimer >= 0x70) {
                fn_80230498(self->mPlayer, &pos, 0x2E2, 0xFF, -0x80, -0x80, 1);
            } else if (self->mTimer >= 0x68) {
                fn_80230498(self->mPlayer, &pos, 0x2E3, 0xFF, -0x80, -0x80, 1);
            } else {
                fn_80230498(self->mPlayer, &pos, 0x2E4, 0xFF, -0x80, -0x80, 1);
            }
        }
    }

    s32 player = fn_80239470(&box, self->mLayer, self->mId);
    if (player >= 0) {
        fn_80239914(&box, self->mLayer, self->mId);
        f32 dx = self->mPos.x - fn_8023E724(player)->x;
        if (__fabsf(dx) >= lbl_8054049C) {
            fn_8023DFF4(player, Vec3f(dx, lbl_80540494, lbl_80540494));
        }
        if (self->unk_0x240) {
            self->mHeight = lbl_80540498;
            self->mPos.y = self->mHomePos.y + self->mHeight;
        } else if (self->mHeight >= 4.0f) {
            self->mHeight += 0.1f;
            if (self->mHeight >= 8.0f) {
                self->mHeight = 8.0f;
                self->unk_0x240 = TRUE;
                fn_801F0E34(self, 0x3004B, 0);
                self->unkVirtual_0x30(0xFF, 1);
                self->mPos.y = self->mHomePos.y + self->mHeight;
                self->mVelocity.set(0.0f, 4.0f, 0.0f);
                if (fn_802300EC(player)) {
                    fn_80230AD4(player);
                    self->mTimer = 30;
                    self->mPlayer = player;
                }
            } else {
                self->mPos.y = 4.0f + self->mHomePos.y;
            }
        } else {
            if (self->mHeight <= lbl_80540494) {
                self->unk_0x230 = self->mPos;
                self->unk_0x230.y += lbl_805404A8;
                Vec3f playerPos(*fn_8023E724(player));
                fn_8023DFF4(player, self->unk_0x230 - playerPos);
            }
            self->mHeight += lbl_805404AC;
            self->mVelocity.set(lbl_80540494, lbl_805404AC, lbl_80540494);
            self->mPos.y = self->mHomePos.y + self->mHeight;
        }
    } else if (self->unk_0x240) {
        self->mHeight = lbl_80540498;
        self->mPos.y = self->mHomePos.y + self->mHeight;
    } else {
        self->mHeight -= lbl_805404AC;
        if (self->mHeight < lbl_80540494) {
            self->mHeight = lbl_80540494;
        }
        self->mVelocity.set(lbl_80540494, lbl_805404B0, lbl_80540494);
        self->mPos.y = self->mHomePos.y + self->mHeight;
    }

    if (self->mHeight < lbl_80540490) {
        self->mFrame = 0;
    } else if (self->mHeight < lbl_805404B4) {
        self->mFrame = 1;
    } else if (self->mHeight < lbl_80540498) {
        self->mFrame = 2;
    } else {
        self->mFrame = 4;
    }
}
#pragma cplusplus reset
