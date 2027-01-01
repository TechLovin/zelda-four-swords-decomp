// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(f32 newX, f32 newY, f32 newZ) {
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

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

/* An actor a player has on the map, found by the id from fn_8023EF50 */
struct UnkTarget {
    virtual void func_0x08();
    virtual void func_0x0C();
    virtual void func_0x10();
    virtual void func_0x14();
    virtual void func_0x18();
    virtual void func_0x1C();
    virtual void func_0x20();
    virtual void func_0x24();
    virtual void func_0x28();
    virtual void func_0x2C();
    virtual void func_0x30();
    virtual void func_0x34();
    virtual void func_0x38();
    virtual void func_0x3C();
    virtual void func_0x40();
    virtual void func_0x44();
    virtual void func_0x48();

    /* 0x004 */ u8 unk_0x004[0xC - 0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x11C - 0x48];
    /* 0x11C */ u8 unk_0x11C; // active
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x255 - 0x18];
    /* 0x255 */ u8 unk_0x255; // set once a target has come close
    /* 0x256 */ u8 unk_0x256[0x27C - 0x256];
    /* 0x27C */ UnkTarget* mTargets[4]; // by player
};

extern "C" {
extern f32 lbl_80539D44[]; /* __float_epsilon */
extern void* lbl_8053AC98;

extern const f32 lbl_8053FF60; /* 32.0f */
extern const f32 lbl_8053FF64; /* 4.0f */
extern const f32 lbl_8053FF68; /* -20.0f */
extern const f32 lbl_8053FF6C; /* 20.0f */
extern const f32 lbl_8053FF70; /* 8.0f */
extern const f32 lbl_8053FF74; /* 0.0f */
extern const f32 lbl_8053FF78; /* 1.0f */

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_801F856C(void); /* actor manager */
UnkTarget* fn_801F666C(void* manager, s32 id);
u32 fn_8023EEB4(s32 index);
s32 fn_8023EF50(s32 index);
u8 fn_8023EFEC(s32 index);
void fn_802A3948(void* self, const Vec3f& pos, s32 arg2, s32 layer, s32 tile);
}

static inline f32 Vec3f_lengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline Vec3f operator-(const Vec3f& a, const Vec3f& b) {
    Vec3f result(a);

    Vec3f_subFrom(&result, &b);
    return result;
}

static inline u8 isInRange(const Vec3f& offset) {
    u8 result = FALSE;

    if (offset.x >= lbl_8053FF68 && offset.y >= lbl_8053FF68 && offset.x < lbl_8053FF6C && offset.y < lbl_8053FF6C) {
        result = TRUE;
    }
    return result;
}
#pragma cplusplus reset
