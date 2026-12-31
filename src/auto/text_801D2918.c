/* Functions from 0x801D2918 to 0x801D2A3C, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
} Vec2f;

/* a push that fades out over mTimer frames */
typedef struct {
    /* 0x0 */ s32 mTimer;
    /* 0x4 */ Vec2f mVelocity;
} UnkKnockback;

extern s32 lbl_80539D44[]; // __float_epsilon
#define FLT_EPSILON (*(f32*)lbl_80539D44)

extern const f32 lbl_8053F050;
extern const f32 lbl_8053F054;
extern const f32 lbl_8053F058;
extern const f32 lbl_8053F05C;
extern const f32 lbl_8053F060;
extern const f32 lbl_8053F064;

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053F054) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053F05C * guess * (lbl_8053F060 - x * (guess * guess));
}

static inline void Vec2f_Set(Vec2f* v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}

static inline void Vec2f_Scale(Vec2f* v, f32 scale) {
    v->x *= scale;
    v->y *= scale;
}

static inline void Vec2f_Sub(Vec2f* dst, const Vec2f* a, const Vec2f* b) {
    f32 x = a->x;
    f32 y = a->y;

    x -= b->x;
    y -= b->y;
    dst->x = x;
    dst->y = y;
}

static inline f32 Vec2f_LengthSq(const Vec2f* v) {
    return v->x * v->x + v->y * v->y;
}

static inline void Vec2f_Normalize(Vec2f* v) {
    f32 lengthSq = Vec2f_LengthSq(v);

    if (!(lengthSq <= lbl_8053F058 * lbl_80539D44[0])) {
        Vec2f_Scale(v, invSqrt(lengthSq));
    }
}

BOOL fn_801D2918(UnkKnockback* self) {
    BOOL finished = FALSE;

    if (self->mTimer > 0) {
        self->mTimer--;
        Vec2f_Scale(&self->mVelocity, lbl_8053F050);
    }
    if (self->mTimer <= 0) {
        self->mTimer = 0;
        finished = TRUE;
        Vec2f_Set(&self->mVelocity, lbl_8053F054, lbl_8053F054);
    }
    return finished;
}

void fn_801D2978(UnkKnockback* self, const Vec2f* to, const Vec2f* from, s32 timer, f32 speed) {
    Vec2f* velocity = &self->mVelocity;
    f32 x = to->x - from->x;
    f32 y = to->y - from->y;

    velocity->x = x;
    velocity->y = y;
    Vec2f_Normalize(velocity);
    Vec2f_Scale(velocity, lbl_8053F064 * speed);
    self->mTimer = timer;
}

