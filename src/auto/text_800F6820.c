// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x90 - 0x48];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x18C - 0x94];
    /* 0x18C */ s32 unk_0x18C;
    /* 0x190 */ u8 unk_0x190[0x234 - 0x190];
    /* 0x234 */ u8 unk_0x234;
    /* 0x235 */ u8 unk_0x235[0x238 - 0x235];
    /* 0x238 */ s32 unk_0x238; // player index
    /* 0x23C */ u8 unk_0x23C[0x244 - 0x23C];
    /* 0x244 */ s32 mRupees; // rupees left to drop
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern u16 lbl_80539E70[4];    // emitter ids
extern const f32 lbl_8053BF30; // 1.0f
extern const f32 lbl_8053BF34; // 0.5f
extern const f32 lbl_8053BF38; // 3.0f

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801CD150(const Vec3f* src, Vec3f* dst);
void fn_801F4F28(void* self);
void* fn_801F856C(void); // actor manager
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F8544(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params);
u8 fn_8022DCD8(s32 player);
u8 fn_8022DD74(s32 player);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053BF30;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkActor_setRandomVelocity(UnkActor* self) {
    Vec3f velocity;

    velocity.z = lbl_8053BF38 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) + lbl_8053BF38;
    velocity.y = lbl_8053BF34 - UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    velocity.x = lbl_8053BF34 - UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    Vec3f_copy(&self->mVelocity, &velocity);
}

void fn_800F6820(UnkActor* self) {
    u32 layer = self->mLayer;
    s32 type;
    s32 id;
    Vec3f pos;
    BOOL isBig;

    if (fn_8022DCD8(self->unk_0x238)) {
        fn_8022DD74(self->unk_0x238);
    }

    if (self->mParams & 0x1000) {
        isBig = TRUE;
        fn_801CD150(&self->mPos, &pos);
        layer = 8;
    } else {
        isBig = FALSE;
        pos.x = self->mPos.x;
        pos.y = self->mPos.y;
        pos.z = self->mPos.z;
    }

    while (self->mRupees > 0) {
        if (!isBig) {
            if (self->mRupees >= 200) {
                type = 3;
                self->mRupees -= 50;
            } else if (self->mRupees >= 80) {
                type = 2;
                self->mRupees -= 20;
            } else if (self->mRupees >= 20) {
                type = 1;
                self->mRupees -= 5;
            } else {
                type = 0;
                self->mRupees -= 1;
            }
        } else {
            if (self->mRupees >= 200) {
                type = 4;
                self->mRupees -= 100;
            } else if (self->mRupees >= 50) {
                type = 3;
                self->mRupees -= 50;
            } else {
                type = 2;
                self->mRupees -= 20;
            }
        }

        id = fn_801F8544(fn_801F856C(), 'RUPY', layer, &pos, type);
        if (id >= 0) {
            UnkActor* rupee = fn_801F666C(fn_801F856C(), id);
            if (rupee != NULL) {
                UnkActor_setRandomVelocity(rupee);
            }
        }
    }

    fn_8013CC50(self->mLayer, &self->mPos, lbl_80539E70[self->unk_0x234], 0, 0, NULL, NULL, 1, lbl_8053BF30);
    self->unk_0x18C = 0;
    fn_801F4F28(self);
}
