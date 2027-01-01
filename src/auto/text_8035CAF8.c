// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* Vec3f as the paired-single copies see it */
typedef struct Vec3fPair {
    /* 0x0 */ __vec2x32float__ xy;
    /* 0x8 */ f32 z;
} Vec3fPair;

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkClass_8035E394 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x254 - 0x238];
    /* 0x254 */ f32 mSpeed;
    /* 0x258 */ f32 mRadiusX;
    /* 0x25C */ f32 mRadiusY;
    /* 0x260 */ s16 mAngle;
    /* 0x264 */ f32 mCenterX;
    /* 0x268 */ f32 mCenterY;
    /* 0x26C */ u8 unk_0x26C[0x274 - 0x26C];
    /* 0x274 */ JPABaseEmitter* mEmitter1;
    /* 0x278 */ JPABaseEmitter* mEmitter2;
} UnkClass_8035E394;

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern const s32 lbl_80472730[6];
extern const s32 lbl_804727A4[];
extern const f32 lbl_80542930;
extern const f32 lbl_80542934;

u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
u8 fn_8035C15C(UnkClass_8035E394* self, s32 sequence);
void fn_8035C1C4(UnkClass_8035E394* self, s32 sequence, s32 arg2);
f32 fn_80093280(const Vec3f* vec); // length

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

static inline f32 absf(f32 x) {
    return __fabsf(x);
}

/* a - b in the xy plane */
static inline void Vec3f_subXY(Vec3f* out, const Vec3f* a, const Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = lbl_80542930;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

#pragma cplusplus on
struct TVec3f {
    f32 x;
    f32 y;
    f32 z;

    inline TVec3f() {}
    inline TVec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    inline TVec3f(const TVec3f& other) {
        *(__vec2x32float__*)&x = *(const __vec2x32float__*)&other.x;
        z = other.z;
    }
};

static inline TVec3f getEllipsePos(const UnkClass_8035E394* self) {
    return TVec3f(self->mCenterX + self->mRadiusX * cosShort(self->mAngle),
                  self->mCenterY + self->mRadiusY * sinShort(self->mAngle), self->mPos.z);
}

static inline void approach(UnkClass_8035E394* self, TVec3f dest) {
    Vec3f delta;
    f32 length;

    delta.x = dest.x - self->mPos.x;
    delta.y = dest.y - self->mPos.y;
    delta.z = lbl_80542930;
    length = fn_80093280(&delta);
    self->mPos.x += delta.x * self->mSpeed / length;
    self->mPos.y += delta.y * self->mSpeed / length;
}
#pragma cplusplus reset

void fn_8035CAF8(UnkClass_8035E394* self) {
    Vec3f target;
    Vec3f temp;
    Vec3f dest;
    Vec3f delta;
    f32 length;

    if (self->mEmitter1 != NULL) {
        fn_8013CB44(self->mEmitter1, &self->mPos, -1, -1, 1);
    }
    if (self->mEmitter2 != NULL) {
        fn_8013CB44(self->mEmitter2, &self->mPos, -1, -1, 1);
    }
    if (fn_8035C15C(self, 10) == TRUE) {
        fn_8035C1C4(self, 10, lbl_80472730[self->mParams & 7]);
    }

    Vec3f_set(&temp, self->mCenterX + self->mRadiusX * cosShort(self->mAngle),
              self->mCenterY + self->mRadiusY * sinShort(self->mAngle), self->mPos.z);
    Vec3f_copy(&target, &temp);
    Vec3f_copy(&dest, &target);
    delta.x = dest.x - self->mPos.x;
    delta.y = dest.y - self->mPos.y;
    delta.z = 0.0f;
    length = fn_80093280(&delta);
    self->mPos.x += delta.x * self->mSpeed / length;
    self->mPos.y += delta.y * self->mSpeed / length;

    if (absf(self->mPos.x - target.x) + absf(self->mPos.y - target.y) < lbl_80542934) {
        self->mSpeed = 0.0f;
        self->mPos.x = self->mCenterX + self->mRadiusX * cosShort(self->mAngle);
        self->mPos.y = self->mCenterY + self->mRadiusY * sinShort(self->mAngle);
        self->unk_0x234 = lbl_804727A4[self->mParams & 7] + 0x50;
        self->mState = 5;
    }
}
