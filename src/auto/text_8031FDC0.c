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

#pragma cplusplus on

/* spawns 'FIRE' actors, set up by fn_80320024 */
struct UnkStruct_80320024 {
    /* 0x08 */ virtual void unk_vf08();
    /* 0x0C */ virtual void unk_vf0C();
    /* 0x10 */ virtual void unk_vf10();
    /* 0x14 */ virtual void unk_vf14();
    /* 0x18 */ virtual void unk_vf18();
    /* 0x1C */ virtual void unk_vf1C();
    /* 0x20 */ virtual void unk_vf20();
    /* 0x24 */ virtual void unk_vf24();
    /* 0x28 */ virtual void unk_vf28();
    /* 0x2C */ virtual void unk_vf2C();
    /* 0x30 */ virtual void unk_vf30();
    /* 0x34 */ virtual u8 unk_vf34();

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
};

extern "C" {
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
void fn_8031FDC0(UnkStruct_80320024* self);
}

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

/* random integer in [0, max) */
static inline s32 UnkStruct_8053AAF8_getRandomInt(UnkStruct_8053AAF8* self, s32 max) {
    return max * UnkStruct_8053AAF8_getRandomF(self);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

void fn_8031FDC0(UnkStruct_80320024* self) {
    Vec3f pos;

    Vec3f_copy(&pos, &self->unk_0x230);
    if (!self->unk_vf34()) {
        if (self->mTimer == 0) {
            switch ((s32)self->mDirection) {
                case 0:
                    pos.x += lbl_80541A98;
                    break;
                case 1:
                    pos.x -= lbl_80541A98;
                    break;
                case 2:
                    pos.y += lbl_80541A9C;
                    break;
                case 3:
                    pos.y -= lbl_80541A9C;
                    break;
            }
            if (self->mDirection >= 2) {
                if (!self->unk_0x254) {
                    if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) <= self->unk_0x23C) {
                        pos.x += lbl_80541AA8;
                        self->unk_0x23C = lbl_80541AB0;
                    } else {
                        pos.x -= lbl_80541AA8;
                        self->unk_0x23C = lbl_80541AB4;
                    }
                } else if (self->mDirection == 2) {
                    pos.y -= lbl_80541AB8;
                } else {
                    pos.y += lbl_80541AB8;
                }
            }
            fn_801F9484(fn_801F856C(), 'FIRE', self->mLayer, &pos, self->unk_0x24C & 0xF80101FF, -1, -1);
        }
        if (self->mTimer <= 0) {
            self->mTimer = self->unk_0x244 + (s32)(self->unk_0x245 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8));
        } else {
            self->mTimer--;
        }
    }
}
