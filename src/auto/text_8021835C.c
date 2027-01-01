// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    void addX(const f32& offset) { x += offset; }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

#pragma cplusplus reset

typedef struct Vec3f Vec3f;

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x60 - 0x8];
    /* 0x060 */ f32 mLeft;
    /* 0x064 */ f32 mTop;
    /* 0x068 */ f32 mRight;
    /* 0x06C */ f32 mBottom;
    /* 0x070 */ u8 unk_0x070[0x230 - 0x70];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x2BC - 0x24C];
    /* 0x2BC */ s32 unk_0x2BC;
} UnkActor;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053FC40; /* 0.0f */

u8 fn_801CD2F8(s32 index);
void fn_801CE010(UnkActor* self, Vec3f* result);
u8 fn_801E1DE8(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_8022BA58(s32 layer, const Vec3f* pos);
u8 fn_8030C2A8(void* self, const Vec3f* pos);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_addX(Vec3f* self, const f32* x) {
    self->x += *x;
}

#pragma cplusplus on
static inline bool isWiderThan(const UnkActor* self, f32 width) {
    return self->mRight - self->mLeft > width;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8021835C(UnkActor* self) {
    if (self->unk_0x248 == 1) {
        u8 isInside = FALSE;
        Vec3f pos;

        fn_801CE010(self, &pos);

        Vec3f left(pos);
        Vec3f right(pos);

        if (isWiderThan(self, lbl_8053FC40)) {
            left.addX(self->mLeft);
            right.addX(self->mRight);
        }
        if (fn_801CD2F8(self->mLayer)) {
            if (fn_8022BA58(self->mLayer, &left) && fn_8022BA58(self->mLayer, &right)) {
                isInside = TRUE;
            }
        } else {
            if (fn_8030C2A8(lbl_8053AB10->unk_0x24, &left) && fn_8030C2A8(lbl_8053AB10->unk_0x24, &right)) {
                isInside = TRUE;
            }
        }
        if (isInside) {
            if (!(self->mFlags & 0x200000) && !(self->mFlags & 0x4000)) {
                if (!fn_801E1DE8(self)) {
                    if (self->mFlags & 0x20000) {
                        fn_801F0E34(self, 0x5001C, 0);
                    } else {
                        fn_801F0E34(self, 0x50018, 0);
                    }
                }
                self->mFlags |= 0x200000;
            }
        } else {
            if ((self->mFlags & 0x200000) && !(self->mFlags & 0x400000) && (self->mFlags & 0x4000) &&
                !(self->mFlags & 0x80000) && self->unk_0x2BC >= 0) {
                if (!fn_801E1DE8(self)) {
                    fn_801F0E34(self, 0x5001B, 0);
                }
                self->mFlags |= 0x400000;
            }
        }
    }
}
#pragma cplusplus reset
