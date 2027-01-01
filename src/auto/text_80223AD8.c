// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

#pragma cplusplus on
extern "C" {
extern f32 lbl_80539D44[]; /* __float_epsilon */
extern const f32 lbl_8053FF08; /* 1.0f */
extern const f32 lbl_8053FF10; /* -8.0f */
extern const f32 lbl_8053FF1C; /* 0.0f */
extern const f32 lbl_8053FF24;
extern const f32 lbl_8053FF28; /* 32.0f */
extern const f32 lbl_8053FF2C; /* 0.5f */
extern const f32 lbl_8053FF30; /* 3.0f */
extern const f32 lbl_8053FF34;
extern const f32 lbl_8053FF38;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= 0.0f) {
        return x;
    }
    guess = __frsqrte(x);
    return 0.5f * guess * (3.0f - x * (guess * guess));
}

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) { copy(other); }
    Vec3f(f32 x_, f32 y_, f32 z_) { set(x_, y_, z_); }

    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void copy(const Vec3f& other) {
        __vec2x32float__ otherXY = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = otherXY;
        z = otherZ;
    }
    void add(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
    }
    void scale(f32 factor) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x * factor;
        z *= factor;
    }
    f32 squared() const { return x * x + y * y + z * z; }
    void normalize() {
        f32 lengthSq = squared();

        if (!(lengthSq <= 32.0f * lbl_80539D44[0])) {
            scale(invSqrt(lengthSq));
        }
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

static inline void Vec3f_setSum(Vec3f* self, const Vec3f& a, const Vec3f& b) {
    Vec3f sum(a);

    sum.add(b);
    self->copy(sum);
}

static inline Vec3f operator+(const Vec3f& a, const Vec3f& b) {
    Vec3f result(a);

    result.add(b);
    return result;
}

struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x38];
}; // size 0x38

struct JPABaseEmitter;

/* same actor as in text_80223664.c */
struct UnkActor {
    Vec3f getPos() const { return mPos; }

    /* 0x000 */ void* mVtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x248 - 0x9C];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ u8 unk_0x250[0x254 - 0x250];
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ u8 unk_0x2A8[0x2B8 - 0x2A8];
    /* 0x2B8 */ JPABaseEmitter* unk_0x2B8;
    /* 0x2BC */ JPABaseEmitter* unk_0x2BC;
    /* 0x2C0 */ JPABaseEmitter* unk_0x2C0;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

extern "C" {
extern void* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f& pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7,
                            f32 scale);
void fn_80134DE4(void* self, s32 arg1, s32 arg2);
u8 fn_801CD2F8(s32 layer);
BOOL fn_801D22A0(AnimPlayer* anim, s32 index, s32 mode);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801F0E34(UnkActor* self, u32 soundId, s32 arg2);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F7884(void* manager, u32 name, s32 layer); /* first actor id with that name, -1 if none */
void* fn_801F856C(void);                             /* actor manager */
void* fn_802D6A9C(void);                             /* scene */
void fn_802D79E8(void* scene, s32 layer, s32 arg2, f32 arg3, f32 arg4);
void fn_802F601C(void* self, const Vec3f* pos, s32 type, const Vec3f* direction, f32 arg4, f32 arg5);
void fn_8036D858(void* self, const Vec3f& pos);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80223AD8(UnkActor* self, s32 state) {
    switch (state) {
        case 5:
            self->unk_0x258 = lbl_8053FF24;
            fn_801D22A0(&self->mAnim, self->mDirection + 0x14, 2);
            self->unk_0x2BC = fn_8013CC50(self->mLayer, self->mPos, 0x116, 0, 0, 0, 0, 1, lbl_8053FF08);
            self->unk_0x2C0 = fn_8013CC50(self->mLayer, self->mPos, 0x115, 0, 0, 0, 0, 1, lbl_8053FF08);
            break;
        case 6: {
            self->unk_0x258 = lbl_8053FF1C;
            self->mVelocity.set(-self->mVelocity.x, -self->mVelocity.y, lbl_8053FF1C);
            self->mVelocity.z = lbl_8053FF38;
            fn_801D22DC(&self->mAnim, self->mDirection + 0xC, 0, 0);

            if (!fn_801CD2F8(self->mLayer)) {
                s32 id = fn_801F7884(fn_801F856C(), 'LFGN', self->mLayer);

                if (id >= 0) {
                    void* actor = fn_801F666C(fn_801F856C(), id);

                    if (actor != 0) {
                        fn_8036D858(actor, self->getPos());
                    }
                }
            }
            fn_801F0E34(self, 0x400EB, 0);

            Vec3f offset(lbl_8053FF1C, lbl_8053FF1C, lbl_8053FF1C);
            switch (self->mDirection) {
                case 0:
                case 1:
                    offset.set(lbl_8053FF1C, lbl_8053FF10, lbl_8053FF1C);
                    fn_802D79E8(fn_802D6A9C(), self->mLayer, 0, lbl_8053FF1C, lbl_8053FF38);
                    break;
                default:
                    fn_802D79E8(fn_802D6A9C(), self->mLayer, 0, lbl_8053FF38, lbl_8053FF1C);
                    break;
            }
            fn_80134DE4(lbl_8053AAF8, 1, 0);

            Vec3f direction(-self->mVelocity.x, -self->mVelocity.y, lbl_8053FF1C);
            Vec3f pos(self->mPos + offset);
            if (self->mLayer < 8) {
                fn_802F601C(lbl_8053AB10->unk_0x20, &pos, 3, &direction, lbl_8053FF08, lbl_8053FF08);
            }
            break;
        }
        case 7:
        case 8:
            self->unk_0x254 = lbl_8053FF1C;
            self->unk_0x258 = lbl_8053FF1C;
            self->mVelocity.x = lbl_8053FF1C;
            self->mVelocity.y = lbl_8053FF1C;
            fn_801D22A0(&self->mAnim, self->mDirection, 0);
            if (state == 7) {
                self->unk_0x2B8 = fn_8013CC50(self->mLayer, self->getPos(), 0x565, 0, 1, 0, 0, 1, lbl_8053FF2C);
                fn_801F0E34(self, 0x4000E, 0);
            }
            break;
    }
    self->mTimer = 0;
    self->mState = state;
}
#pragma cplusplus reset
