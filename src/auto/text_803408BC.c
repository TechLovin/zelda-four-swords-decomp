// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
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

    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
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

struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
};

/* Same object as in text_80340668.c and text_80340734.c */
struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ Vec3f mPrevPos;
    /* 0x024 */ f32 unk_0x024;
    /* 0x028 */ f32 unk_0x028; // y that the bobbing is relative to
    /* 0x02C */ u8 unk_0x02C[0x60 - 0x2C];
    /* 0x060 */ Rect mRect; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x2AC - 0x94];
    /* 0x2AC */ u8 unk_0x2AC[4]; // is the player on it? one flag per player
    /* 0x2B0 */ u8 mIsBobbing;
    /* 0x2B1 */ u8 unk_0x2B1;
    /* 0x2B2 */ u16 mBobAngle;
};

extern "C" {
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern const f32 lbl_80542268;     /* 0.0f */
extern const f32 lbl_8054228C;     /* 32768.0f / 3.1415927f */
extern const f32 lbl_80542290;     /* 0.5f */
extern const f32 lbl_80542294;     /* 3.0f */
extern const f32 lbl_8054229C;

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_801F2740(UnkActor* self, s32 player); /* mask of the players touching the actor */
s32 fn_8022DC3C(s32 player);
void fn_8022DF48(s32 player);
void fn_8022E088(s32 player, s32 index, Vec3f* pos);
u8 fn_80233E40(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */
void fn_8023DF68(s32 player, const Vec3f& offset);
Vec3f* fn_8023E724(s32 player); /* the player's position */
}

static inline s16 atan2s(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);

    return radians * lbl_8054228C;
}

static inline f32 sins(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 coss(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline f32 fastSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_80542268) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_80542290 * guess * (lbl_80542294 - x * (guess * guess)));
}

static inline bool isPlayerLayer(s32 layer, s32 player) {
    s32 playerLayer = fn_8023DE58(player);

    return playerLayer == layer;
}

static inline bool isInside(const Vec3f* pos, f32 left, f32 top, f32 right, f32 bottom) {
    return pos->x >= left && pos->y >= top && pos->x < right && pos->y < bottom;
}

/* Is any of the player's 8 points inside the actor's rect? */
static inline bool isPlayerOn(const UnkActor* self, s32 player) {
    if (!isPlayerLayer(self->mLayer, player)) {
        return false;
    }
    for (s32 i = 0; i < 8; i++) {
        Vec3f pos;

        fn_8022E088(player, i, &pos);
        pos -= self->mPos;
        pos.z = lbl_80542268;
        s16 angle = atan2s(pos.y, pos.x);
        f32 length = fastSqrt(pos.x * pos.x + pos.y * pos.y);
        pos.set(length * coss(angle), length * sins(angle), lbl_80542268);

        f32 bottom, top, right, left;
        left = self->mRect.left;
        top = self->mRect.top;
        right = self->mRect.right;
        bottom = self->mRect.bottom;
        if (isInside(&pos, left, top, right, bottom)) {
            fn_8022DF48(player);
            return true;
        }
    }
    return false;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803408BC(UnkActor* self) {
    if (self->mIsBobbing) {
        self->mBobAngle += 0x800;
        self->mPos.y = self->unk_0x028 + sins(self->mBobAngle);
        if (self->mBobAngle == 0) {
            self->mIsBobbing = FALSE;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        bool isOn = isPlayerOn(self, i);

        if (fn_80233E40(i)) {
            if (((1 << i) & fn_801F2740(self, -1)) && (self->unk_0x090 & 1)) {
                fn_8022DC3C(i);
            }
        } else {
            if (isOn && self->mPos.z <= lbl_80542268) {
                fn_8023DF68(i, self->mPos - self->mPrevPos);
            }
            if (fn_8023E724(i)->z > self->mPos.z) {
                isOn = false;
            }
            if (isOn != self->unk_0x2AC[i]) {
                fn_8013CC50(self->mLayer, &self->mPos, 0x54E, -1, -2, 0, 0, 1, lbl_8054229C);
                self->mIsBobbing = TRUE;
            }
            self->unk_0x2AC[i] = isOn;
        }
    }
}
#pragma cplusplus reset
