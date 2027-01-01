// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

#pragma cplusplus on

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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, bool arg1);
    /* 0x34 */ virtual bool unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect mRect; /* relative to mPos */
};

/* the 'MRTA' actor */
class UnkActorMRTA : public UnkActor {
public:
    /* 0x070 */ u8 unk_0x070[0x230 - 0x70];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x2D4 - 0x234];
    /* 0x2D4 */ Vec3f unk_0x2D4;
};

extern "C" {
extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_80542820; /* 32.0f */
extern const f32 lbl_80542824;
extern const f32 lbl_80542828;
extern const f32 lbl_8054282C;
extern const f32 lbl_80542830;

s32 fn_801F2718(UnkActor* self, u32 type);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void);
void fn_8035793C(UnkActor* self);
}

static inline f32 Vec3f_lengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline bool Vec3f_isZero(const Vec3f* v) {
    return Vec3f_lengthSq(v) <= lbl_80542820 * lbl_80539D44[0];
}

static inline bool isStill(const UnkActorMRTA* actor) {
    if (actor->unk_0x230 == 0 && Vec3f_isZero(&actor->unk_0x2D4) == true) {
        return true;
    }
    return false;
}

static inline f32 sqrtFast(f32 x) {
    f32 guess;

    if (x <= lbl_80542828) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_80542824 * guess * (lbl_8054282C - x * (guess * guess)));
}

static inline f32 lengthSqXY(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 distanceToCenter(const Vec3f* pos, const UnkActor* actor) {
    UnkRect rect;
    Vec3f center;

    rect.left = actor->mRect.left;
    rect.top = actor->mRect.top;
    rect.right = actor->mRect.right;
    rect.bottom = actor->mRect.bottom;
    rect.left += actor->mPos.x;
    rect.top += actor->mPos.y;
    rect.right += actor->mPos.x;
    rect.bottom += actor->mPos.y;
    center.x = lbl_80542824 * (rect.left - rect.right) + rect.right;
    center.y = lbl_80542824 * (rect.top - rect.bottom) + rect.bottom;
    center.x = pos->x - center.x;
    center.y = pos->y - center.y;
    return sqrtFast(center.x * center.x + center.y * center.y);
}

void fn_8035793C(UnkActor* self) {
    UnkActorMRTA* actor;
    s32 id = fn_801F2718(self, 'MRTA');

    if (id >= 0 && (actor = (UnkActorMRTA*)fn_801F666C(fn_801F856C(), id)) != NULL && isStill(actor) == true &&
        distanceToCenter(&self->mPos, actor) < lbl_80542830) {
        if (!self->unkVirtual_0x34()) {
            self->unkVirtual_0x30(0xFF, true);
        }
    } else if (self->unkVirtual_0x34() == true) {
        self->unkVirtual_0x30(0xFF, false);
    }
}
