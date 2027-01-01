// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

#pragma exceptions on

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC;
    /* 0xDC */ UnkBox unk_0xDC;
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f unk_0x00C;
    /* 0x018 */ u8 unk_0x018[0x78];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x288 - 0x94];
    /* 0x288 */ Vec3f mHomePos;
    /* 0x294 */ Vec3f mPlayerPos[4];       /* where each player's sprite is drawn */
    /* 0x2C4 */ Vec3f mPlayerTargetPos[4]; /* where it moves to */
    /* 0x2F4 */ s32 mPlayerTimer[4];
    /* 0x304 */ u8 mPlayerMoving[4];
    /* 0x308 */ u8 unk_0x308[0x318 - 0x308];
    /* 0x318 */ void* unk_0x318[2];
} UnkActor;

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

extern f32 lbl_80539D38[]; // __float_nan
extern s32 lbl_804A1440[]; /* first sprite: facing left / right, same while moving at + 4 */
extern u8 lbl_804A1630[];  /* vtable */

void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);
void fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 fn_8023DE58(s32 player); /* layer */
Vec3f* fn_8023E724(s32 player); /* position */
u8 fn_8023F264(s32 player);

static inline int fpclassifyf(f32 x) {
    switch (*(s32*)&x & 0x7F800000) {
    case 0x7F800000:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_NAN;
        } else {
            return FP_INFINITE;
        }
        break;
    case 0:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_SUBNORMAL;
        } else {
            return FP_ZERO;
        }
        break;
    }
    return FP_NORMAL;
}

static inline f32 sqrtf(f32 x) {
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x < 0.0) {
        return lbl_80539D38[0];
    } else if (fpclassifyf(x) == FP_NAN) {
        return lbl_80539D38[0];
    }
    return x;
}

static inline BOOL isPlayerInLayer(s32 player, s32 layer) {
    return layer == fn_8023DE58(player);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
void fn_8022ADCC(void);
UnkScene* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);


#pragma use_lmw_stmw on
void fn_80181BC8(UnkActor* self, s32 direction, s32 step) {
    s32 sprite = direction;
    s32 frame = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (fn_8023F264(i) && isPlayerInLayer(i, self->mLayer)) {
            switch (step) {
            case 0:
                if (fn_8023E724(i)->x < self->unk_0x00C.x) {
                    sprite = 0;
                } else {
                    sprite = 1;
                }
                self->mPlayerTimer[i] = 0;
                Vec3f_copy(&self->mPlayerPos[i], fn_8023E724(i));
                Vec3f_copy(&self->mPlayerTargetPos[i], fn_8023E724(i));
                self->mPlayerPos[i].z = 0.0f;
                self->mPlayerTargetPos[i].z = 0.0f;
                self->mPlayerMoving[i] = 0;
                break;
            case 1:
                if (self->mPlayerMoving[i] == 1) {
                    sprite = direction + 4;
                }
                if (self->mPlayerTimer[i] < 4) {
                    frame = 0;
                } else if (self->mPlayerTimer[i] < 8) {
                    frame = 1;
                } else if (self->mPlayerTimer[i] < 11) {
                    frame = 2;
                } else if (self->mPlayerTimer[i] < 14) {
                    frame = 3;
                } else if (self->mPlayerTimer[i] < 17) {
                    frame = 4;
                } else if (self->mPlayerTimer[i] < 20) {
                    frame = 5;
                } else {
                    frame = 0;
                    self->mPlayerTimer[i] = 20;
                    sprite = 3;
                }
                fn_801F71A4(&self->mPlayerPos[i].y, self->mPlayerTargetPos[i].y, 0.3f, 1.0f);
                if (self->mPlayerMoving[i] == 0) {
                    f32 dx = fn_8023E724(i)->x - self->unk_0x00C.x;

                    if (sqrtf(dx * dx) < 128.0f) {
                        f32 dy = fn_8023E724(i)->y - self->mHomePos.y;

                        if (sqrtf(dy * dy) < 80.0f) {
                            self->mPlayerTargetPos[i].y = 30.0f + fn_8023E724(i)->y;
                            self->mPlayerMoving[i] = 1;
                        }
                    }
                } else {
                    self->mPlayerTimer[i]++;
                }
                break;
            }
            if (step == 0 || self->mPlayerMoving[i] == 1) {
                fn_80230498(i, &self->mPlayerPos[i], frame + lbl_804A1440[sprite], 0xFF, -0x80, -0x80, 1);
            }
        }
    }
}
#pragma use_lmw_stmw reset

UnkActor* fn_80181FFC(UnkActor* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A1630;
        if (self->unk_0x090 == 0) {
            fn_802D7440(fn_802D6A9C(), 1);
            fn_8022ADCC();
        }
        for (i = 0; i < 2; i++) {
            if (self->unk_0x318[i] != NULL) {
                fn_801EE434(self->unk_0x318[i]);
            }
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_80182640(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_80182650(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_80182660(UnkActor* self, const Vec3f* pos) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&pos->x;
    f32 z = pos->z;

    *(__vec2x32float__*)&self->unk_0x00C.x = xy;
    self->unk_0x00C.z = z;
}

void fn_80182674(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_80182690(Vec2f* __restrict dst, const Vec2f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
}

UnkBox* fn_801826A4(s32 arg0) {
    UnkScene* scene = fn_802D6A9C();

    if (arg0 < 8) {
        return &scene->unk_0xCC;
    }
    return &scene->unk_0xDC;
}

