// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Vec3f {
    Vec3f() {}
    Vec3f(f32 newX, f32 newY, f32 newZ) {
        set(newX, newY, newZ);
    }
    Vec3f(const Vec& other) {
        set(other.x, other.y, other.z);
    }
    Vec3f(const Vec3f& other) {
        copy(other);
    }

    Vec3f& operator=(const Vec3f& other) {
        copy(other);
        return *this;
    }

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }

    Vec3f operator+(const Vec3f& other) const {
        Vec3f sum(*this);
        sum += other;
        return sum;
    }

    void copy(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    void setAll(f32 value) {
        x = y = z = value;
    }

    f32 squared() const {
        return x * x + y * y + z * z;
    }

    bool isZero() const;

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
};

/* Partial actor layout: only the fields used here */
struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x248 - 0x94];
    /* 0x248 */ s32 unk_0x248; // frames moved
    /* 0x24C */ u8 unk_0x24C[0x250 - 0x24C];
    /* 0x250 */ Vec3f mRemaining; // distance left to move
    /* 0x25C */ u8 unk_0x25C[0x28C - 0x25C];
    /* 0x28C */ s32 mRiderIds[6]; // actors moved along
    /* 0x2A4 */ s32 unk_0x2A4;
    /* 0x2A8 */ s32 mRiderCount;
    /* 0x2AC */ u8 unk_0x2AC[0x2B8 - 0x2AC];
    /* 0x2B8 */ u8 unk_0x2B8;
    /* 0x2B9 */ u8 unk_0x2B9[0x2C0 - 0x2B9];
    /* 0x2C0 */ u8 unk_0x2C0;
    /* 0x2C1 */ u8 unk_0x2C1[0x2CC - 0x2C1];
    /* 0x2CC */ s32 unk_0x2CC;
};

extern "C" {
extern f32 lbl_80539D44[]; // __float_epsilon
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AC98;
extern const Vec lbl_8046C238[4];  // (128, 0, 0), (-128, 0, 0), (0, 128, 0), (0, -128, 0)
extern const f32 lbl_80540674;     // 0.0f
extern const f32 lbl_80540678;
extern const f32 lbl_8054067C;
extern const f32 lbl_80540688;
extern const f32 lbl_8054068C;
extern const f32 lbl_805406A8;     // 32.0f
extern const f32 lbl_805406F0;

void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); // actor manager
void fn_802A1050(void* self, Vec3f* pos);
void fn_802A20F0(void* self, Vec3f* pos, s32 arg2, s32 layer, s32 arg4, s32 arg5);
void fn_802C59B0(UnkActor* actor, const Vec3f* offset);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 layer, s32 arg2, f32 arg3, f32 arg4);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);
u8 fn_8030C210(void* self, Vec3f* pos);
void fn_80298C18(UnkActor* self);
}

inline bool Vec3f::isZero() const {
    return squared() <= lbl_805406A8 * lbl_80539D44[0];
}

/* six points along the leading edge, 16 apart */
static inline void UnkActor_touchEdge(UnkActor* self, Vec3f* point) {
    for (s32 i = 0; i < 6; i++) {
        fn_802A20F0(lbl_8053AC98, point, -1, self->mLayer, 0, 1);
        fn_802A1050(lbl_8053AC98, point);
        point->y += lbl_8054067C;
    }
}

/* direction: index into lbl_8046C238, reversed while the actor is pulled */
static inline void UnkActor_scrollCamera(UnkActor* self, s32 direction) {
    Vec3f offset;
    Vec3f pos(self->mPos);

    if (self->unk_0x2A4 > 0 && self->unk_0x2CC == -1) {
        direction ^= 1;
    }
    const Vec& step = lbl_8046C238[direction];
    offset.set(step.x, step.y, step.z);
    pos += offset;
    fn_8030C210(lbl_8053AB10->unk_0x24, &pos);
}

static inline void UnkActor_setSwitch(s32 flag, u8 set) {
    if (flag > 0) {
        fn_802D8050(fn_802D6A9C(), flag, set, 0xFF);
    }
}

/* direction: index into lbl_8046C238, reversed while the actor is pulled */
static inline void UnkActor_scrollTowards(UnkActor* self, Vec3f pos, s32 direction) {
    if (self->unk_0x2A4 > 0 && self->unk_0x2CC == -1) {
        direction ^= 1;
    }
    pos += Vec3f(lbl_8046C238[direction]);
    fn_8030C210(lbl_8053AB10->unk_0x24, &pos);
}

#pragma cplusplus reset

#pragma cplusplus on
void fn_80298C18(UnkActor* self) {
    if (self->mRemaining.x > 0.0f) {
        self->unk_0x248++;

        s32 player = (self->mParams >> 7) & 0x1F;
        s32 layer = player == 0 ? 0 : player + 7;
        fn_802D79E8(fn_802D6A9C(), layer, 1, 1.0f, 0.0f);

        if (self->mRemaining.x > 0.32f) {
            self->mPos.x += 0.32f;
            self->mRemaining.x -= 0.32f;
        } else {
            self->mPos.x += self->mRemaining.x;
            self->mRemaining.setAll(0.0f);
        }

        Vec3f edge(self->mPos);
        edge.x += self->unk_0x060.right;
        edge.x -= 2.0f;
        edge.y += self->unk_0x060.top;
        edge.z = 0.0f;
        edge.y += 8.0f;
        for (s32 i = 0; i < 6; i++) {
            fn_802A20F0(lbl_8053AC98, &edge, -1, self->mLayer, 0, 1);
            fn_802A1050(lbl_8053AC98, &edge);
            edge.y += 16.0f;
        }

        UnkActor_scrollTowards(self, self->mPos, 0);

        if (self->mRemaining.isZero()) {
            Vec3f offset(16.0f, 0.0f, 0.0f);
            for (s32 i = 0; i < self->mRiderCount; i++) {
                UnkActor* rider = (UnkActor*)fn_801F666C(fn_801F856C(), self->mRiderIds[i]);
                if (rider != NULL) {
                    rider->mPos = rider->mPos + offset;
                    fn_802C59B0(rider, &offset);
                }
            }

            self->unk_0x248 = 0;
            self->unk_0x2B8 = 0;
            self->mVelocity.setAll(0.0f);
            self->mRemaining.setAll(0.0f);
            if (self->unk_0x2CC == 1) {
                s32 flag = (self->mParams >> 12) & 0x1F;
                if (flag > 0) {
                    fn_802D8050(fn_802D6A9C(), flag, FALSE, 0xFF);
                }
            } else {
                s32 flag = (self->mParams >> 17) & 0x1F;
                if (flag > 0) {
                    fn_802D8050(fn_802D6A9C(), flag, FALSE, 0xFF);
                }
            }
            self->unk_0x2CC = 0;
            self->unk_0x2C0 = 1;
        } else if (self->unk_0x2CC == 1) {
            s32 flag = (self->mParams >> 12) & 0x1F;
            if (flag > 0) {
                fn_802D8050(fn_802D6A9C(), flag, TRUE, 0xFF);
            }
        } else {
            s32 flag = (self->mParams >> 17) & 0x1F;
            if (flag > 0) {
                fn_802D8050(fn_802D6A9C(), flag, TRUE, 0xFF);
            }
        }
    }
}
#pragma cplusplus reset
