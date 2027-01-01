// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    Vec3f& operator=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&other.x;
        z = other.z;
        return *this;
    }

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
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

static inline Vec3f operator+(const Vec3f& a, const Vec3f& b) {
    Vec3f sum(a);

    sum += b;
    return sum;
}

static inline Vec3f operator-(const Vec3f& a, const Vec3f& b) {
    Vec3f diff(a);

    diff -= b;
    return diff;
}

struct Box2f {
    Box2f(const Box2f& other) {
        minX = other.minX;
        minY = other.minY;
        maxX = other.maxX;
        maxY = other.maxY;
    }

    void move(const f32& x, const f32& y) {
        minX += x;
        minY += y;
        maxX += x;
        maxY += y;
    }

    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
}; // size 0x10

/* Same actor as in text_8036CBBC.c: a platform that rises while a player stands on it */
struct UnkActor_8036CBBC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f mHomePos;
    /* 0x030 */ u8 unk_0x030[0x3C - 0x30];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Box2f mBox; /* relative to mPos */
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x198 - 0x94];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x234 - 0x19C];
    /* 0x234 */ s32 mOtherIds[3]; /* the platforms that have to be up as well */
    /* 0x240 */ Vec3f unk_0x240;  /* where the player is held */
    /* 0x24C */ s32 unk_0x24C;    /* frame shown, by height */
    /* 0x250 */ u8 mPressed;
    /* 0x254 */ f32 mHeight; /* 0-8, added to the home position */
    /* 0x258 */ s32 mTimer;
    /* 0x25C */ s32 mState;
    /* 0x260 */ s32 mFrame;
};

extern "C" {
extern const f32 lbl_80542CD8; /* 0.0f */
extern const f32 lbl_80542CDC; /* 7.0f */
extern const f32 lbl_80542CE0; /* 8.0f */
extern const f32 lbl_80542CE4; /* 1.0f */
extern const f32 lbl_80542CE8; /* 2.0f */
extern const f32 lbl_80542CEC; /* 4.0f */
extern const f32 lbl_80542CF0; /* 0.1f */
extern const f32 lbl_80542CF4; /* 16.0f */
extern const f32 lbl_80542CF8; /* 0.25f */
extern const f32 lbl_80542CFC; /* -0.25f */
extern const f32 lbl_80542D00; /* 3.0f */

void fn_801F0E34(UnkActor_8036CBBC* actor, u32 soundId, s32 arg2);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void);
s32 fn_80230498(s32 index, const Vec3f& pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
u8 fn_8023077C(void);
s32 fn_80239470(const Box2f* box, s32 layer, s32 id); /* player in the box, -1 if none */
void fn_80239914(Box2f* box, s32 layer, s32 id);
void fn_8023DFF4(s32 player, const Vec3f& offset);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_8036CBBC(UnkActor_8036CBBC* self);
}

static inline UnkActor_8036CBBC* getActor(s32 id) {
    return (UnkActor_8036CBBC*)fn_801F666C(fn_801F856C(), id);
}

/* Once all the platforms are up, they stay pressed */
static inline bool pressAll(UnkActor_8036CBBC* self) {
    s32 i;

    if ((self->mParams >> 4) & 3) {
        return false;
    }
    for (i = 0; i < 3; i++) {
        if (getActor(self->mOtherIds[i])->mHeight < 8.0f) {
            return false;
        }
    }
    for (i = 0; i < 3; i++) {
        getActor(self->mOtherIds[i])->mPressed = TRUE;
    }
    return true;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8036CF1C(UnkActor_8036CBBC* self) {
    Box2f box(self->mBox);

    box.move(self->mPos.x, self->mPos.y);
    self->mVelocity.set(lbl_80542CD8, lbl_80542CD8, lbl_80542CD8);
    if (self->mTimer > 0) {
        self->mTimer--;
    }
    fn_8036CBBC(self);

    s32 player = fn_80239470(&box, self->mLayer, self->mId);

    if (player >= 0) {
        fn_80239914(&box, self->mLayer, self->mId);

        f32 dx = self->mPos.x - fn_8023E724(player)->x;

        if (__fabsf(dx) >= lbl_80542CE8) {
            fn_8023DFF4(player, Vec3f(dx, lbl_80542CD8, lbl_80542CD8));
        }
        if (self->mPressed) {
            self->mHeight = lbl_80542CE0;
            self->mPos.y = self->mHomePos.y + self->mHeight;
        } else if (self->mHeight >= lbl_80542CEC) {
            self->mHeight += lbl_80542CF0;
            if (self->mHeight >= lbl_80542CE0) {
                self->mHeight = lbl_80542CE0;
                if (pressAll(self) == true) {
                    self->mPressed = TRUE;
                    fn_801F0E34(self, 0x3004B, 0);
                    self->mPos.y = self->mHomePos.y + self->mHeight;
                    self->mVelocity.set(lbl_80542CD8, lbl_80542CEC, lbl_80542CD8);
                    if (fn_8023077C()) {
                        self->mTimer = 50;
                        self->mState = 4;
                        self->mFrame = 0;
                        for (s32 i = 0; i < 4; i++) {
                            Vec3f pos(*fn_8023E724(i));

                            fn_80230498(i, pos + Vec3f(lbl_80542CD8, lbl_80542CDC, lbl_80542CD8), 0x2E2, 0xFF, -0x80, -0x80, 1);
                        }
                    } else {
                        self->mState = 0;
                    }
                }
            } else {
                self->mPos.y = lbl_80542CEC + self->mHomePos.y;
            }
        } else {
            if (self->mHeight <= lbl_80542CD8) {
                self->unk_0x240 = self->mPos;
                self->unk_0x240.y += lbl_80542CF4;

                Vec3f playerPos(*fn_8023E724(player));

                fn_8023DFF4(player, self->unk_0x240 - playerPos);
            }
            self->mHeight += lbl_80542CF8;
            self->mVelocity.set(lbl_80542CD8, lbl_80542CF8, lbl_80542CD8);
            self->mPos.y = self->mHomePos.y + self->mHeight;
        }
    } else if (self->mPressed) {
        self->mHeight = lbl_80542CE0;
        self->mPos.y = self->mHomePos.y + self->mHeight;
    } else {
        self->mHeight -= lbl_80542CF8;
        if (self->mHeight < lbl_80542CD8) {
            self->mHeight = lbl_80542CD8;
        }
        self->mVelocity.set(lbl_80542CD8, lbl_80542CFC, lbl_80542CD8);
        self->mPos.y = self->mHomePos.y + self->mHeight;
    }

    if (self->mHeight < lbl_80542CE4) {
        self->unk_0x24C = 0;
    } else if (self->mHeight < lbl_80542D00) {
        self->unk_0x24C = 1;
    } else if (self->mHeight < lbl_80542CE0) {
        self->unk_0x24C = 2;
    } else {
        self->unk_0x24C = 4;
    }
}
#pragma cplusplus reset
