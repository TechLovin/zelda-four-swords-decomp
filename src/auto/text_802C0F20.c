// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x14];
    /* 0x00014 */ s32 unk_0x14;
    /* 0x00018 */ s32 unk_0x18;
    /* 0x0001C */ u8 unk_0x1C[0x131DF - 0x1C];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

/* same actor as in text_802BFF30.c and text_802C0570.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkRect unk_0x80;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x230 - 0xB4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x264 - 0x25C];
    /* 0x264 */ u32 unk_0x264;
    /* 0x268 */ Vec2f unk_0x268;
    /* 0x270 */ u32 unk_0x270;
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80540C40; /* 0.0f */
extern const f32 lbl_80540C48; /* -6.0f */
extern const f32 lbl_80540C4C; /* 6.0f */
extern const f32 lbl_80540C50; /* -8.0f */
extern const f32 lbl_80540C54; /* 8.0f */
extern const f32 lbl_80540C64; /* -1.0f */
extern const f32 lbl_80540C6C; /* 0.5f */

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
UnkScene* fn_802D6A9C(void);
void fn_802D6F38(UnkScene* self, u32 arg1, Vec2f pos, u32 arg3, u8 add);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline s32 randomRange(s32 min, s32 max) {
    s32 value = fn_801CD664(max - min + 1) + min;

    return value;
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void Vec3f_assign(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline u32 makeEntryId(s32 arg0, s32 roomX, s32 roomY, s32 layer) {
    return (arg0 << 24) | ((roomX & 0xFF) << 16) | ((roomY & 0xFF) << 8) | (layer & 0xFF);
}

/* x and y in halves */
static inline void Vec3f_setSideVelocity(Vec3f* self, s32 x, s32 z) {
    self->x = lbl_80540C6C * x;
    self->y = lbl_80540C40;
    self->z = z;
}

static inline void Vec3f_setVelocity(Vec3f* self, s32 x, s32 y, s32 z) {
    self->x = lbl_80540C6C * x;
    self->y = lbl_80540C6C * y;
    self->z = z;
}

void fn_802C0F20(UnkActor* self) {
    Vec3f normal;
    s32 layer;
    s32 roomX;
    s32 roomY;

    self->unk_0x238 = self->mParams & 0x7F;
    if (self->unk_0x238 == 11 || self->unk_0x238 == 22) {
        self->unk_0x23C = (self->mParams >> 22) & 0x1F;
        self->unk_0x234 = (self->mParams >> 7) & 0x1F;
        self->unk_0x240 = (self->mParams >> 12) & 0x1F;
        self->unk_0x244 = (self->mParams >> 17) & 0x1F;
    } else {
        self->unk_0x23C = (self->mParams >> 22) & 0x1F;
        self->unk_0x234 = (self->mParams >> 7) & 0x1F;
        self->unk_0x240 = (self->mParams >> 12) & 0x1F;
        self->unk_0x244 = (self->mParams >> 17) & 0x1F;
        if (self->unk_0x244 >= 4) {
            self->unk_0x244 = -1;
        }
    }

    self->unk_0xB0 = 0x20000;
    self->unk_0x264 = self->mParams;
    Vec2f_set(&self->unk_0x268, self->mPos.x, self->mPos.y);
    roomY = fn_802D6A9C()->unk_0x18;
    roomX = fn_802D6A9C()->unk_0x14;
    self->unk_0x270 = makeEntryId(self->unk_0x244, roomX, roomY, self->mLayer);
    UnkRect_set(&self->mRect, lbl_80540C50, lbl_80540C50, lbl_80540C54, lbl_80540C54);
    UnkRect_set(&self->unk_0x80, lbl_80540C48, lbl_80540C48, lbl_80540C4C, lbl_80540C4C);

    if (self->unk_0x234 == 0 || self->unk_0x234 == 2 || self->unk_0x234 == 3) {
        self->mState = 0;
        if (self->unk_0x234 == 2) {
            self->unk_0x234 = 0;
        }
        if (self->unk_0x234 == 3) {
            layer = self->mLayer;
            if (UnkScene_getUnk131DF(fn_802D6A9C(), layer)) {
                Vec3f velocity;

                Vec3f_set(&velocity, lbl_80540C40, -(f32)randomRange(1, 2), lbl_80540C40);
                Vec3f_assign(&self->mVelocity, &velocity);
            } else {
                Vec3f velocity;

                Vec3f_set(&velocity, lbl_80540C40, lbl_80540C40, randomRange(1, 3));
                Vec3f_assign(&self->mVelocity, &velocity);
            }
        } else {
            s32 x;
            s32 y;
            s32 z;

            layer = self->mLayer;
            if (UnkScene_getUnk131DF(fn_802D6A9C(), layer)) {
                Vec3f velocity;

                z = randomRange(1, 3);
                x = randomRange(-2, 2);
                Vec3f_set(&velocity, lbl_80540C6C * x, lbl_80540C40, z);
                Vec3f_assign(&self->mVelocity, &velocity);
            } else {
                Vec3f velocity;

                z = randomRange(2, 4);
                y = randomRange(-2, 2);
                x = randomRange(-2, 2);
                Vec3f_set(&velocity, lbl_80540C6C * x, lbl_80540C6C * y, z);
                Vec3f_assign(&self->mVelocity, &velocity);
            }
        }
        if (fn_801F2618(self, &normal, 0)) {
            if (normal.x != lbl_80540C40) {
                self->mVelocity.x *= lbl_80540C64;
            }
            if (normal.y != lbl_80540C40) {
                self->mVelocity.y *= lbl_80540C64;
            }
        }
        if (self->unk_0x234 == 0) {
            u32 params;
            u32 id;
            Vec2f pos;

            roomY = fn_802D6A9C()->unk_0x18;
            roomX = fn_802D6A9C()->unk_0x14;
            id = makeEntryId(self->unk_0x244, roomX, roomY, self->mLayer);
            params = self->mParams;
            pos.x = self->mPos.x;
            pos.y = self->mPos.y;
            fn_802D6F38(fn_802D6A9C(), params, pos, id, TRUE);
        }
        self->unk_0x248 = 150;
    } else {
        self->mState = 0;
        self->unk_0x248 = 0;
    }

    self->unk_0x24C = 0xFF;
    self->unk_0x250 = 1;
    self->unk_0x258 = 0;
    self->unk_0x254 = 180;
    if (lbl_8053AAF8->unk_0x7F == 0) {
        if (self->unk_0x234 == 0) {
            self->unk_0x254 = 180;
        } else {
            self->unk_0x254 = 600;
        }
    }

    layer = self->mLayer;
    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) == 1) {
        self->mPos.y -= self->mPos.z;
        self->mPos.z = lbl_80540C40;
        self->mVelocity.y -= self->mVelocity.z;
        self->mVelocity.z = lbl_80540C40;
    }
}
