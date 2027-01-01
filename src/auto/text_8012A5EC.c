// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8012B0D8 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 unk_0x230; // state
    /* 0x234 */ u8 unk_0x234[0x238 - 0x234];
    /* 0x238 */ Vec3f unk_0x238; // center of the camera range
    /* 0x244 */ f32 unk_0x244;   // y step
    /* 0x248 */ f32 unk_0x248;   // half height of the camera range
    /* 0x24C */ f32 unk_0x24C;   // half height step
    /* 0x250 */ u8 unk_0x250[0x3F4 - 0x250];
    /* 0x3F4 */ f32 unk_0x3F4; // base y
    /* 0x3F8 */ u8 unk_0x3F8[0x3FC - 0x3F8];
    /* 0x3FC */ f32 unk_0x3FC; // offset of the camera range
    /* 0x400 */ f32 unk_0x400;
} UnkStruct_8012B0D8;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ f32 unk_0x010;
    /* 0x014 */ u8 unk_0x014[0x20 - 0x14];
    /* 0x020 */ f32 unk_0x020;
    /* 0x024 */ u8 unk_0x024[0x179 - 0x24];
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 unk_0x17A[0x1D4 - 0x17A];
    /* 0x1D4 */ f32 unk_0x1D4;
    /* 0x1D8 */ f32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC[0x7F4 - 0x1DC];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
    /* 0x7FC */ u8 unk_0x7FC[0x808 - 0x7FC];
    /* 0x808 */ f32 unk_0x808;
    /* 0x80C */ f32 unk_0x80C;
    /* 0x810 */ f32 unk_0x810;
    /* 0x814 */ f32 unk_0x814;
    /* 0x818 */ u8 unk_0x818[0x840 - 0x818];
    /* 0x840 */ u8 unk_0x840;
    /* 0x844 */ f32 unk_0x844;
    /* 0x848 */ f32 unk_0x848;
    /* 0x84C */ f32 unk_0x84C;
    /* 0x850 */ f32 unk_0x850;
    /* 0x854 */ f32 unk_0x854;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053CB68; /* 384.0f */
extern const f32 lbl_8053CB6C; /* 102.0f */
extern const f32 lbl_8053CB70;
extern const f32 lbl_8053CB74; /* 260.0f */
extern const f32 lbl_8053CB78; /* 85.0f */
extern const f32 lbl_8053CB7C;
extern const f32 lbl_8053CB80;
extern const f32 lbl_8053CB84; /* 154.0f */
extern const f32 lbl_8053CB88; /* 186.0f */
extern const f32 lbl_8053CB8C; /* 0.0f */
extern const f32 lbl_8053CB90;
extern const f32 lbl_8053CB94;
extern const f32 lbl_8053CB98;

f32 fn_80047204(const Vec3f* a, const Vec3f* b); /* distance */

static inline void requestUnk7F8(UnkStruct_8053AB10_24* camera, s32 value, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = value;
        camera->unk_0x808 = x0;
        camera->unk_0x80C = y0;
        camera->unk_0x810 = x1;
        camera->unk_0x814 = y1;
        camera->unk_0x7F6 = 0;
    }
}

static inline BOOL setCameraRange(f32 x0, f32 y0, f32 x1, f32 y1, f32 arg4) {
    UnkStruct_8053AB10_24* camera = lbl_8053AB10->unk_0x24;
    u8 result = FALSE;

    if (camera->unk_0x840 == 0) {
        camera->unk_0x840 = result = TRUE;
        camera->unk_0x844 = x0;
        camera->unk_0x848 = y0;
        camera->unk_0x84C = x1;
        camera->unk_0x850 = y1;
        camera->unk_0x854 = arg4;
        camera->unk_0x1D8 = camera->unk_0x1D4 = lbl_8053CB94;
    }
    return result;
}

u8 fn_8012A5EC(UnkStruct_8012B0D8* self) {
    f32 y;
    f32 bottom;
    f32 halfHeight;
    f32 x;
    f32 top;
    Vec3f pos;

    switch (self->unk_0x230) {
    case 0:
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
        self->unk_0x238.y = lbl_8053CB68 + self->unk_0x3F4 - lbl_8053CB6C;
        self->unk_0x248 = lbl_8053CB70;
        break;
    case 2:
        if (self->unk_0x238.y > lbl_8053CB74 + self->unk_0x3F4) {
            self->unk_0x238.y -= self->unk_0x244;
        } else {
            self->unk_0x238.y = lbl_8053CB74 + self->unk_0x3F4;
        }
        if (self->unk_0x248 > lbl_8053CB78) {
            self->unk_0x248 -= self->unk_0x24C;
        } else {
            self->unk_0x248 = lbl_8053CB78;
        }
        break;
    case 4:
        if (self->unk_0x238.y < lbl_8053CB7C + self->unk_0x3F4) {
            self->unk_0x238.y -= self->unk_0x244;
        } else {
            self->unk_0x238.y = lbl_8053CB7C + self->unk_0x3F4;
        }
        if (self->unk_0x248 < lbl_8053CB80) {
            self->unk_0x248 -= self->unk_0x24C;
        } else {
            self->unk_0x248 = lbl_8053CB80;
        }
        break;
    case 6:
        if (self->unk_0x238.y > lbl_8053CB74 + self->unk_0x3F4) {
            self->unk_0x238.y -= self->unk_0x244;
        } else {
            self->unk_0x238.y = lbl_8053CB74 + self->unk_0x3F4;
        }
        if (self->unk_0x248 > lbl_8053CB78) {
            self->unk_0x248 -= self->unk_0x24C;
        } else {
            self->unk_0x248 = lbl_8053CB78;
        }
        break;
    case 8:
        if (self->unk_0x238.y > lbl_8053CB84 + self->unk_0x3F4) {
            self->unk_0x238.y -= self->unk_0x244;
        } else {
            self->unk_0x238.y = lbl_8053CB84 + self->unk_0x3F4;
        }
        if (self->unk_0x248 < lbl_8053CB88) {
            self->unk_0x248 -= self->unk_0x24C;
        } else {
            self->unk_0x248 = lbl_8053CB88;
        }
        break;
    }

    x = self->unk_0x238.x + self->unk_0x3FC;
    y = self->unk_0x238.y + self->unk_0x400;
    halfHeight = self->unk_0x248;
    top = y - halfHeight;
    bottom = halfHeight + y;
    lbl_8053AB10->unk_0x24->unk_0x179 = 1;
    if (lbl_8053CB8C != self->unk_0x3FC || lbl_8053CB8C != self->unk_0x400 || self->unk_0x230 == 0 ||
        self->unk_0x230 == 1) {
        setCameraRange(x, top, x, bottom, lbl_8053CB90);
    } else {
        requestUnk7F8(lbl_8053AB10->unk_0x24, 5, x, top, x, bottom);
    }

    pos.x = -lbl_8053AB10->unk_0x24->unk_0x010;
    pos.y = -lbl_8053AB10->unk_0x24->unk_0x020;
    pos.z = lbl_8053CB8C;
    return fn_80047204(&self->unk_0x238, &pos) < lbl_8053CB98;
}
