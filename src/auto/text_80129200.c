// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

/* the tables are filled by fn_801296FC */
typedef struct UnkActor_80129200 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x234 - 0x18];
    /* 0x234 */ s32 unk_0x234; /* what to spawn, 15: random from unk_0x270 */
    /* 0x238 */ s32 mTimer;
    /* 0x23C */ s32 mTargetId; /* id of the spawned actor */
    /* 0x240 */ s32 unk_0x240; /* entries used in unk_0x248 */
    /* 0x244 */ s32 unk_0x244; /* entries used in unk_0x270 */
    /* 0x248 */ s32 unk_0x248[10];
    /* 0x270 */ s32 unk_0x270[4];
    /* 0x280 */ s32 unk_0x280;
} UnkActor_80129200;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053CB20; /* 1.0f */
extern const f32 lbl_8053CB24; /* 10.0f */
extern const f32 lbl_8053CB28; /* 0.8f */

void fn_801F0E34(UnkActor_80129200* actor, u32 soundId, s32 arg2);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
UnkScene* fn_802D6A9C(void);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053CB20;
}

/* random entry of unk_0x248 */
static inline s32 getRandomItem(UnkActor_80129200* self) {
    s32 item = self->unk_0x248[(s32)(self->unk_0x240 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8))];

    if (self->unk_0x240 == 0) {
        item = self->unk_0x248[(s32)(lbl_8053CB24 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8))];
    }
    return item;
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

s32 fn_80129200(UnkActor_80129200* self) {
    Vec3f pos;
    s32 layer;
    s32 kind;
    s32 item;
    s32 params;

    Vec3f_copy(&pos, &self->mPos);
    layer = self->mLayer;
    if (!UnkScene_getUnk131DF(fn_802D6A9C(), layer)) {
        pos.z = lbl_8053CB24;
    }

    kind = self->unk_0x234;
    if (kind == 15) {
        if (self->unk_0x244 <= 0) {
            kind = 1;
        } else {
            kind = self->unk_0x270[(s32)(self->unk_0x244 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8))];
        }
    }

    switch (kind) {
        case 0:
            self->mTargetId = fn_801F9484(fn_801F856C(), 'CRTL', self->mLayer, &pos, self->unk_0x280, -1, -1);
            break;
        case 2:
            item = self->unk_0x248[(s32)(self->unk_0x240 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8))];
            if (self->unk_0x240 == 0) {
                item = self->unk_0x248[(s32)(lbl_8053CB24 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8))];
            }
            if ((UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) >= lbl_8053CB28 && item != 2) || item == 11) {
                params = item | 0x800000 | 0x180;
            } else {
                params = item | 0x400000 | 0x180;
            }
            self->mTargetId = fn_801F9484(fn_801F856C(), 'LSTI', self->mLayer, &pos, params, -1, -1);
            fn_801F0E34(self, 0x3004A, 0);
            break;
        case 3:
            self->mTargetId = fn_801F9484(fn_801F856C(), 'NNJN', self->mLayer, &pos, 1, -1, -1);
            break;
        default:
            self->mTargetId = fn_801F9484(fn_801F856C(), 'CRTL', self->mLayer, &pos, 0, -1, -1);
            break;
    }

    self->mTimer = 0;
    return 1;
}
