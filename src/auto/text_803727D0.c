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
    Vec3f(const Vec3f& other) { copy(other); }

    Vec3f& operator=(const Vec3f& other) {
        copy(other);
        return *this;
    }

    void copy(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    void add(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
    }

    void zero();

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

static inline Vec3f operator+(const Vec3f& a, const Vec3f& b) {
    Vec3f sum(a);
    sum.add(b);
    return sum;
}

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

/* Same object as in text_8036FDAC.c. */
class UnkActor_8036FDAC {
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
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual bool unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0x230 - 0x70];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x244 - 0x23C];
    /* 0x244 */ Vec3f unk_0x244;
    /* 0x250 */ Vec3f unk_0x250;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ u8 unk_0x264[0x294 - 0x264];
    /* 0x294 */ Vec3f mPartPos[4];
    /* 0x2C4 */ Vec3f mPartHome[4];
    /* 0x2F4 */ Vec3f mPartVelocity[4];
    /* 0x324 */ Vec3f unk_0x324;
    /* 0x330 */ s32 unk_0x330[4];
    /* 0x340 */ s32 unk_0x340[4];
    /* 0x350 */ s32 unk_0x350[4];
    /* 0x360 */ s32 unk_0x360;
    /* 0x364 */ s32 unk_0x364;
    /* 0x368 */ s32 unk_0x368;
    /* 0x36C */ s32 unk_0x36C;
    /* 0x370 */ s32 unk_0x370;
    /* 0x374 */ s32 unk_0x374[4];
    /* 0x384 */ s32 unk_0x384[4];
    /* 0x394 */ s32 unk_0x394;
    /* 0x398 */ u8 unk_0x398;
    /* 0x399 */ u8 unk_0x399;
    /* 0x39A */ u8 unk_0x39A[0x3A0 - 0x39A];
    /* 0x3A0 */ s32 unk_0x3A0;
    /* 0x3A4 */ s32 unk_0x3A4;
    /* 0x3A8 */ u8 unk_0x3A8;
    /* 0x3A9 */ u8 unk_0x3A9[0x3AC - 0x3A9];
    /* 0x3AC */ s32 unk_0x3AC;
    /* 0x3B0 */ void* mParts[4];
};

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern s8 lbl_8053AD60;            /* lbl_8050C840 is initialised */
extern Vec3f lbl_8050C840[4];      /* offsets of the parts */
extern const f32 lbl_80542DC0;     /* 48.0f */
extern const f32 lbl_80542DC4;     /* 0.0f */
extern const f32 lbl_80542DC8;     /* 16.0f */
extern const f32 lbl_80542DCC;     /* 32.0f */
extern const f32 lbl_80542DD0;     /* -8.0f */
extern const f32 lbl_80542DD4;     /* 8.0f */

void fn_8036FDAC(UnkActor_8036FDAC* self);
void fn_803727D0(UnkActor_8036FDAC* self);
}

inline void Vec3f::zero() {
    x = y = z = lbl_80542DC4;
}

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}
