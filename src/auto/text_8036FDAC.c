// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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

typedef struct UnkActor_8036FDAC {
    /* 0x000 */ void* vtable;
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
    /* 0x3B0 */ void* mParts[4]; // the 'JIJI' actors
} UnkActor_8036FDAC;

extern "C" {
extern const s32 lbl_80474F5C[4];  /* params of the 'JIJI' actors */
extern s8 lbl_8053AD63;            /* lbl_8050C8D0 is initialised */
extern Vec3f lbl_8050C8D0[4];      /* offsets of the parts */
extern const f32 lbl_80542DC0;     /* 48.0f */
extern const f32 lbl_80542DC4;     /* 0.0f */
extern const f32 lbl_80542DC8;
extern const f32 lbl_80542DCC;
extern const f32 lbl_80542DD0;
extern const f32 lbl_80542DD4;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_8036FDAC(UnkActor_8036FDAC* self);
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

static inline void* getActor(s32 id) {
    return fn_801F666C(fn_801F856C(), id);
}

void fn_8036FDAC(UnkActor_8036FDAC* self) {
    s32 i;

    self->unk_0x238 = 0x50;
    if (!lbl_8053AD63) {
        lbl_8050C8D0[0] = Vec3f(lbl_80542DC4, lbl_80542DC4, lbl_80542DC4);
        lbl_8050C8D0[1] = Vec3f(lbl_80542DC8, lbl_80542DC4, lbl_80542DC4);
        lbl_8050C8D0[2] = Vec3f(lbl_80542DCC, lbl_80542DC4, lbl_80542DC4);
        lbl_8050C8D0[3] = Vec3f(lbl_80542DC0, lbl_80542DC4, lbl_80542DC4);
        lbl_8053AD63 = 1;
    }
    self->mState = 11;
    self->unk_0x234 = 1;
    for (i = 0; i < 4; i++) {
        self->mPartHome[i] = self->mPos + lbl_8050C8D0[i];
        self->mPartPos[i] = self->mPartHome[i];
        self->mPartVelocity[i].zero();
        self->mParts[i] = getActor(fn_801F9484(fn_801F856C(), 'JIJI', self->mLayer, &self->mPartPos[i],
                                               lbl_80474F5C[i], -1, -1));
        self->unk_0x340[i] = 1;
    }
    self->mVelocity = self->mPartVelocity[0];
    self->unk_0x360 = 8;
    self->unk_0x364 = 0;
    self->unk_0x324 = self->mPartPos[0];
    self->unk_0x368 = 0x386;
    self->unk_0x36C = 0x10;
    self->unk_0x370 = 0;
    self->unk_0x394 = 0;
    self->unk_0x398 = 1;
    self->unk_0x399 = 0;
    UnkRect_set(&self->mRect, lbl_80542DD0, lbl_80542DD0, lbl_80542DD4, lbl_80542DD4);
    self->unk_0x3A0 = -1;
    self->unk_0x3A4 = 0;
    self->unk_0x3A8 = 0;
    self->unk_0x3AC = 0;
    self->unk_0x244.zero();
    self->unk_0x250.zero();
    self->unk_0x25C = lbl_80542DC4;
    self->unk_0x260 = lbl_80542DC4;
    for (i = 0; i < 4; i++) {
        self->unk_0x374[i] = 0;
        self->unk_0x384[i] = 0;
    }
}
