// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ void* unk_0x2C;
} UnkStruct_8053AB10;

typedef struct UnkActor_802BB1F8 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x98 - 0x18];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x198 - 0x9C];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x260 - 0x19C];
    /* 0x260 */ s32 mPlayer;
    /* 0x264 */ s32 mState;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
} UnkActor_802BB1F8;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80540B50; /* 8.0f */
extern const f32 lbl_80540B64;
extern const f32 lbl_80540B78;
extern const f32 lbl_80540B7C;

void fn_80158B5C(void* arg0, s32 arg1, Vec3f* arg2, GXColor arg3, f32 arg4);
u8 fn_8022CCAC(s32 index);
u8 fn_80230188(s32 index);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);

static inline void drawShadow(s32 layer, Vec3f* pos, GXColor color, f32 size) {
    fn_80158B5C(lbl_8053AB10->unk_0x2C, layer, pos, color, size);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

void fn_802BB1F8(UnkActor_802BB1F8* self) {
    Vec3f pos;
    GXColor color;
    s32 state = self->mState;

    if (state != 5 && state != 6) {
        s32 flip;
        s32 layer;

        Vec3f_copy(&pos, &self->mPos);
        flip = self->unk_0x268 == 2;
        layer = self->mLayer;
        if (layer >= 8) {
            if (state == 0 || (state == 3 || state == 4) || state == 5) {
                fn_803075AC(self->unk_0x198, layer, &self->mPos, self->unk_0x26C + 0x109 + self->unk_0x270, flip != 0, 2, -1, 1, 0, 0);
            } else if (state != 1 || (!fn_8022CCAC(self->mPlayer) && !fn_80230188(self->mPlayer))) {
                switch (self->mDirection) {
                    case 0:
                        pos.x -= lbl_80540B64;
                        break;
                    case 1:
                        pos.x += lbl_80540B64;
                        break;
                    case 2:
                        pos.y -= lbl_80540B64;
                        break;
                    case 3:
                        pos.y += lbl_80540B64;
                        break;
                }
                fn_803075AC(self->unk_0x198, self->mLayer, &pos, self->unk_0x26C + 0xF1 + self->unk_0x270, flip != 0, 2, -1, 1, 0, 0);
            }
        } else {
            switch (self->mDirection) {
                case 3:
                    break;
                case 0:
                    pos.x -= lbl_80540B78;
                    pos.y -= lbl_80540B50;
                    break;
                case 1:
                    pos.x += lbl_80540B78;
                    pos.y -= lbl_80540B50;
                    break;
                case 2:
                    pos.y -= lbl_80540B50;
                    break;
            }
            color.r = 0;
            color.g = 0;
            color.b = 0;
            color.a = 0x80;
            drawShadow(self->mLayer, &pos, color, lbl_80540B7C);
        }
    }
}
