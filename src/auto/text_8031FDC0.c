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

struct UnkStruct_80320024;

typedef struct UnkStruct_80320024_VTable {
    /* 0x00 */ void* unk_0x00[0xD];
    /* 0x34 */ u8 (*unk_0x34)(struct UnkStruct_80320024* self);
} UnkStruct_80320024_VTable;

/* spawns 'FIRE' actors, set up by fn_80320024 */
typedef struct UnkStruct_80320024 {
    /* 0x000 */ UnkStruct_80320024_VTable* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x230 - 0x8];
    /* 0x230 */ Vec3f unk_0x230;
    /* 0x23C */ f32 unk_0x23C; /* chance of the next fire going to the right */
    /* 0x240 */ s32 mTimer;
    /* 0x244 */ u8 unk_0x244; /* shortest delay */
    /* 0x245 */ u8 unk_0x245; /* random part of the delay */
    /* 0x246 */ u8 unk_0x246[0x2];
    /* 0x248 */ u32 mDirection;
    /* 0x24C */ u32 unk_0x24C;
    /* 0x250 */ u32 unk_0x250;
    /* 0x254 */ u8 unk_0x254;
    /* 0x255 */ u8 unk_0x255;
} UnkStruct_80320024;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541A98; /* 24.0f */
extern const f32 lbl_80541A9C; /* 16.0f */
extern const f32 lbl_80541AA0; /* 1.0f */
extern const f64 lbl_80541AA8; /* 8.0 */
extern const f32 lbl_80541AB0; /* 0.2f */
extern const f32 lbl_80541AB4; /* 0.8f */
extern const f32 lbl_80541AB8; /* 8.0f */

void* fn_801F856C(void);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80541AA0;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
