// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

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

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkRupeeDrop {
    /* 0x0 */ s32 mType;
    /* 0x4 */ s32 mCount;
} UnkRupeeDrop; // size 0x8

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ s32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x16C - 0x11D];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x230 - 0x170];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x2B4 - 0x250];
    /* 0x2B4 */ s32 unk_0x2B4; /* game flag set when done, 0 = none */
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const UnkRupeeDrop lbl_80469C40[4];
extern const f32 lbl_8053F5C4; /* 0.0f */
extern const f32 lbl_8053F5CC; /* 1.5f */
extern const f32 lbl_8053F5D0; /* 16.0f */
extern const f32 lbl_8053F5D4; /* 8.0f */
extern const f32 lbl_8053F5D8; /* 2.0f */
extern const f32 lbl_8053F5DC; /* 1.0f */
extern const f32 lbl_8053F5E0; /* 0.6f */
extern const f32 lbl_8053F5E4; /* 6.0f */

void fn_80134DE4(void* self, s32 arg1, s32 arg2);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
BOOL fn_801EE3C0(u16 id);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);
void fn_801F3128(UnkActor* actor, Vec2f* center);
void fn_801F3668(UnkActor* self);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F8544(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_80210A30(UnkActor* self, UnkRect* rect);
u16 fn_80226998(const Vec2f* pos, s32 layer); /* tile at pos */
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 layer, s32 arg2, f32 arg3, f32 arg4);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053F5DC;
}

/* random number in [-1, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomSignedF(UnkStruct_8053AAF8* self) {
    return lbl_8053F5D8 * UnkStruct_8053AAF8_getRandomF(self) - lbl_8053F5DC;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkActor_setRandomVelocity(UnkActor* self) {
    Vec3f velocity;

    velocity.z = lbl_8053F5E4 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) + lbl_8053F5E4;
    velocity.y = lbl_8053F5E0 * UnkStruct_8053AAF8_getRandomSignedF(lbl_8053AAF8);
    velocity.x = lbl_8053F5E0 * UnkStruct_8053AAF8_getRandomSignedF(lbl_8053AAF8);
    Vec3f_copy(&self->mVelocity, &velocity);
}

/* spawns a 'BLZE' actor on each burnable tile around the actor */
static inline void UnkActor_burnTiles(UnkActor* self) {
    Vec2f center;
    Vec2f tilePos;
    s32 i;
    s32 j;

    fn_801F3128(self, &center);
    tilePos.y = center.y - lbl_8053F5D0;
    for (i = 0; i < 3; i++) {
        tilePos.x = center.x - lbl_8053F5D0;
        for (j = 0; j < 3; j++) {
            if ((u8)fn_801EE3C0(fn_80226998(&tilePos, self->mLayer))) {
                Vec3f pos;

                pos.x = tilePos.x;
                pos.y = tilePos.y;
                pos.z = lbl_8053F5C4;
                fn_801F9484(fn_801F856C(), 'BLZE', self->mLayer, &pos, 0xF, -1, -1);
            }
            tilePos.x += lbl_8053F5D0;
        }
        tilePos.y += lbl_8053F5D0;
    }
}

static inline void UnkActor_dropRupees(UnkActor* self) {
    s32 j;
    s32 i;
    s32 count;

    for (i = 0; i < 4; i++) {
        count = lbl_80469C40[i].mCount;
        for (j = 0; j < count; j++) {
            s32 id = fn_801F8544(fn_801F856C(), 'RUPY', self->mLayer, &self->mPos, lbl_80469C40[i].mType);

            if (id >= 0) {
                UnkActor* rupee = fn_801F666C(fn_801F856C(), id);

                if (rupee != NULL) {
                    UnkActor_setRandomVelocity(rupee);
                }
            }
        }
    }
}

void fn_801E728C(UnkActor* self, s32 state) {
    switch (state) {
    case 1:
        if ((self->unk_0x230 & 0x4000) && !(self->unk_0x230 & 0x10000)) {
            fn_801F9484(fn_801F856C(), 'IBBM', self->mLayer, &self->mPos, self->mParams, self->unk_0x16C, -1);
            self->unk_0x11C = 0;
        } else {
            f32 left = self->unk_0x060.left;
            f32 top = self->unk_0x060.top;
            f32 right = self->unk_0x060.right;
            f32 bottom = self->unk_0x060.bottom;
            Vec2f tilePos;
            Vec2f center;
            s32 i;
            s32 j;
            s32 flag;

            fn_80210A30(self, &self->unk_0x060);
            self->unk_0x060.left *= lbl_8053F5CC;
            self->unk_0x060.top *= lbl_8053F5CC;
            self->unk_0x060.right *= lbl_8053F5CC;
            self->unk_0x060.bottom *= lbl_8053F5CC;
            fn_801F2B7C(self, 4, -1, 0x16);

            /* burn the tiles around */
            fn_801F3128(self, &center);
            tilePos.y = center.y - lbl_8053F5D0;
            for (i = 0; i < 3; i++) {
                tilePos.x = center.x - lbl_8053F5D0;
                for (j = 0; j < 3; j++) {
                    if ((u8)fn_801EE3C0(fn_80226998(&tilePos, self->mLayer))) {
                        Vec3f pos;

                        pos.x = tilePos.x;
                        pos.y = tilePos.y;
                        pos.z = lbl_8053F5C4;
                        fn_801F9484(fn_801F856C(), 'BLZE', self->mLayer, &pos, 0xF, -1, -1);
                    }
                    tilePos.x += lbl_8053F5D0;
                }
                tilePos.y += lbl_8053F5D0;
            }

            self->unk_0x060.left = left;
            self->unk_0x060.top = top;
            self->unk_0x060.right = right;
            self->unk_0x060.bottom = bottom;

            fn_802D79E8(fn_802D6A9C(), self->mLayer, 0, lbl_8053F5D4, lbl_8053F5C4);
            fn_80134DE4(lbl_8053AAF8, 2, 0);
            fn_8013CC50(self->mLayer, &self->mPos, 0x59, 0, 0, NULL, NULL, 1, lbl_8053F5D8);
            fn_8013CC50(self->mLayer, &self->mPos, 0x5A, 0, 0, NULL, NULL, 1, lbl_8053F5D8);
            fn_8013CC50(self->mLayer, &self->mPos, 0x5B, 0, 0, NULL, NULL, 1, lbl_8053F5D8);
            fn_8013CC50(self->mLayer, &self->mPos, 0x5C, 0, 0, NULL, NULL, 1, lbl_8053F5DC);

            if (self->unk_0x230 & 0x2000) {
                fn_8013CC50(self->mLayer, &self->mPos, 0x262, 0, 0, NULL, NULL, 1, lbl_8053F5DC);
                UnkActor_dropRupees(self);
            } else {
                fn_8013CC50(self->mLayer, &self->mPos, 0x261, 0, 0, NULL, NULL, 1, lbl_8053F5DC);
            }

            flag = self->unk_0x2B4;
            if (flag != 0) {
                fn_802D8050(fn_802D6A9C(), flag, 1, 0xFF);
            }
            fn_801F0E34(self, 0x30001, 0);
            fn_801F3668(self);
        }
        break;
    case 2:
        break;
    }
    self->unk_0x24C = 0;
    self->mState = state;
}
