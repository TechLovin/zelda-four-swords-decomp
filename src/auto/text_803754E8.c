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

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor_803754E8 UnkActor_803754E8;

typedef struct UnkActorVtbl_803754E8 {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ void (*unk_0x30)(UnkActor_803754E8* self, s32 arg1, s32 arg2);
} UnkActorVtbl_803754E8;

struct UnkActor_803754E8 {
    /* 0x000 */ UnkActorVtbl_803754E8* mVtbl;
    /* 0x004 */ u8 unk_0x004[0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x024;
    /* 0x030 */ u8 unk_0x030[0x3C - 0x30];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB8 - 0x94];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ u8 unk_0x0BC[0x16C - 0xBC];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x198 - 0x170];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A4 - 0x19C];
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ u8 unk_0x1A8[0x230 - 0x1A8];
    /* 0x230 */ Vec3f unk_0x230; /* start position */
    /* 0x23C */ u8 unk_0x23C[0x240 - 0x23C];
    /* 0x240 */ s32 unk_0x240; /* variant; 0 = none, 1-4 */
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248;
};

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80542ED8;
extern const f32 lbl_80542EDC;
extern const f32 lbl_80542F10;
extern const f32 lbl_80542F14;
extern const f32 lbl_80542F18;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */
u8 fn_8028D4DC(Vec3f* pos, s32 distance, s32 index);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

/* random float in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomFloat(UnkStruct_8053AAF8* self) {
    u32 bits = (UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000;
    return *(f32*)&bits - 1.0f;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

void fn_803754E8(UnkActor_803754E8* self) {
    s32 variant;

    Vec3f_set(&self->mVelocity, lbl_80542EDC, lbl_80542EDC, lbl_80542EDC);
    variant = (self->mParams >> 2) & 7;
    if (variant == 5) {
        s32 usedVariants = 0;
        s32 id = -1;

        while (TRUE) {
            id = fn_801F78F4(fn_801F856C(), 'BCK2', id);
            if (id < 0) {
                break;
            }
            if (id != self->mId) {
                UnkActor_803754E8* other = fn_801F666C(fn_801F856C(), id);

                if (other != NULL && other->unk_0x240 != 0) {
                    usedVariants |= 1 << other->unk_0x240;
                }
            }
        }
        while (TRUE) {
            self->unk_0x240 = 4.0f * UnkStruct_8053AAF8_getRandomFloat(lbl_8053AAF8) + 1.0f;
            if ((usedVariants & 0x1E) == 0x1E) {
                break;
            }
            if (!((1 << self->unk_0x240) & usedVariants)) {
                break;
            }
        }
    } else {
        self->unk_0x240 = variant;
    }

    self->mPos.x = self->unk_0x024.x = (s32)self->mPos.x / 16 * 16 + 8;
    self->mPos.y = self->unk_0x024.y = (s32)self->mPos.y / 16 * 16 + 8;
    Vec3f_copy(&self->unk_0x230, &self->mPos);
    UnkBox_set(&self->unk_0x060, lbl_80542F14, lbl_80542F14, lbl_80542F18, lbl_80542F18);
    UnkBox_set(&self->unk_0x080, lbl_80542F14, lbl_80542F14, lbl_80542F18, lbl_80542F18);
    self->unk_0x1A4 = 1;
    self->unk_0x0B8 = 2;
    self->unk_0x244 = 0;
    self->unk_0x248 = (self->mParams >> 5) & 1;
    if (self->unk_0x248 == 0 && fn_8028D4DC(&self->mPos, 0, self->unk_0x16C)) {
        self->unk_0x244 = 1;
        self->mVtbl->unk_0x30(self, 0xFF, 1);
        self->unk_0x240 = 0;
    }
    if ((self->mParams >> 8) & 0xF) {
        self->unk_0x244 = 1;
    }
}
