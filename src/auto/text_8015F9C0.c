// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    Vec3f& operator-=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x - *(const __vec2x32float__*)&other.x;
        z -= other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

/* JGeometry::TBox2<f32> */
struct TBox2 {
    TBox2(f32 left, f32 top, f32 right, f32 bottom) {
        x0 = left;
        y0 = top;
        x1 = right;
        y1 = bottom;
    }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

/* JUtility::TColor */
struct TColor {
    TColor(u32 color) { set(color); }
    TColor(u8 red, u8 green, u8 blue, u8 alpha) { set(red, green, blue, alpha); }

    void set(u32 color) { *(u32*)&r = color; }
    void set(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }

    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

struct GXRenderModeObj {
    /* 0x00 */ u32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
};

struct JUTVideo {
    int getFbWidth() const { return mRenderObj->fbWidth; }
    int getEfbHeight() const { return mRenderObj->efbHeight; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
};

struct JUTTexture;
struct UnkCamera;

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x34 - 0x28];
    /* 0x34 */ JUTTexture* unk_0x34;
};

// Darkens the screen and draws up to 32 lights into it (constructor: fn_801602E8, update: fn_8016005C).
struct UnkStruct_80160278 {
    bool isActive() const {
        bool active = false;

        for (int i = 0; i < 32; i++) {
            if (mTimers[i] > 0) {
                active = true;
            }
        }
        return active;
    }

    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mTypes[32];
    /* 0x084 */ Vec3f mPositions[32];
    /* 0x204 */ s32 mTimers[32];
    /* 0x284 */ u8 unk_0x284;
    /* 0x288 */ f32 unk_0x288; // size of the bars at the top and bottom, 0 to 1
    /* 0x28C */ f32 unk_0x28C;
    /* 0x290 */ JUTTexture* unk_0x290; // circle.bti
    /* 0x294 */ JUTTexture* unk_0x294; // circle2.bti
};

extern "C" {
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053D628; /* 0.0f */
extern const f32 lbl_8053D63C; /* 1.0f */
extern const f32 lbl_8053D640; /* 1.0f / 30.0f */
extern const f32 lbl_8053D644; /* 2.0f */
extern const f32 lbl_8053D648; /* 159.0f */
extern const f32 lbl_8053D64C; /* 20.0f */
extern const f32 lbl_8053D650; /* 15.0f */
extern const f32 lbl_8053D654; /* 6.0f */
extern const f32 lbl_8053D658; /* -256.0f */
extern const f32 lbl_8053D65C; /* 256.0f */
extern const f32 lbl_8053D660; /* 80.0f */
extern const f32 lbl_8053D664; /* 4.0f */
extern const f32 lbl_8053D668; /* 255.0f */
extern const f32 lbl_8053D66C; /* 48.0f */

void fn_80093BD0(f32 x, f32 y, f32 width, f32 height, TColor color); /* J2DFillBox */
void fn_8013B460(UnkStruct_8053AB10* self);
void fn_8015F454(JUTTexture* texture, const TBox2& dst, const TBox2& src, TColor color, const void* arg4,
                 JUTTexture* mask, u8 arg6, u8 arg7);
void fn_8030C5F0(UnkCamera* self, const Vec3f& pos, u8 useScissor, u8 normalized, Vec3f* out);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8015F9C0(UnkStruct_80160278* self) {
    bool active = false;

    for (int i = 0; i < 32; i++) {
        if (self->mTimers[i] > 0) {
            active = true;
        }
    }

    if (active) {
        f32 width = lbl_8053A980->getFbWidth();
        f32 height = lbl_8053A980->getEfbHeight();

        for (int i = 0; i < 32; i++) {
            if (self->mTimers[i] > 0) {
                switch (self->mTypes[i]) {
                case 0: {
                    Vec3f screenPos;
                    f32 ratio = lbl_8053D640 * self->mTimers[i];
                    f32 alpha;

                    ratio *= ratio;
                    alpha = lbl_8053D644 * ratio;
                    if (alpha > lbl_8053D63C) {
                        alpha = lbl_8053D644 - alpha;
                    }
                    alpha *= lbl_8053D648;
                    fn_8030C5F0(lbl_8053AB10->unk_0x24, self->mPositions[i], 0, 0, &screenPos);
                    fn_8015F454(lbl_8053AB10->unk_0x34, TBox2(lbl_8053D628, lbl_8053D628, width, height),
                                TBox2(ratio * (screenPos.x - lbl_8053D64C), ratio * (screenPos.y - lbl_8053D650),
                                      ratio * (lbl_8053D64C + screenPos.x) + (lbl_8053D63C - ratio) * width,
                                      ratio * (lbl_8053D650 + screenPos.y) + (lbl_8053D63C - ratio) * height),
                                TColor(255, 255, 255, alpha), 0, 0, 0, 0);
                    break;
                }
                case 1: {
                    Vec3f screenPos;
                    f32 ratio = lbl_8053D63C - lbl_8053D640 * self->mTimers[i];
                    f32 alpha;

                    ratio *= ratio;
                    alpha = lbl_8053D644 * ratio;
                    if (alpha > lbl_8053D63C) {
                        alpha = lbl_8053D644 - alpha;
                    }
                    alpha *= lbl_8053D648;
                    fn_8030C5F0(lbl_8053AB10->unk_0x24, self->mPositions[i], 0, 0, &screenPos);
                    fn_8015F454(lbl_8053AB10->unk_0x34, TBox2(lbl_8053D628, lbl_8053D628, width, height),
                                TBox2(ratio * (screenPos.x - lbl_8053D64C), ratio * (screenPos.y - lbl_8053D650),
                                      ratio * (lbl_8053D64C + screenPos.x) + (lbl_8053D63C - ratio) * width,
                                      ratio * (lbl_8053D650 + screenPos.y) + (lbl_8053D63C - ratio) * height),
                                TColor(255, 255, 255, alpha), 0, 0, 0, 0);
                    break;
                }
                case 5: {
                    Vec3f center;
                    Vec3f size;

                    fn_8030C5F0(lbl_8053AB10->unk_0x24,
                                Vec3f(self->mPositions[i].x, self->mPositions[i].y,
                                      lbl_8053D654 + self->mPositions[i].z),
                                1, 0, &center);
                    fn_8030C5F0(lbl_8053AB10->unk_0x24,
                                Vec3f(lbl_8053D64C + self->mPositions[i].x, lbl_8053D64C + self->mPositions[i].y,
                                      lbl_8053D654 + self->mPositions[i].z),
                                1, 0, &size);
                    size -= center;
                    fn_8015F454(self->unk_0x294,
                                TBox2(center.x - lbl_8053D660 - lbl_8053D664, center.y - lbl_8053D660 - lbl_8053D664,
                                      lbl_8053D664 + (lbl_8053D660 + center.x),
                                      lbl_8053D664 + (lbl_8053D660 + center.y)),
                                TBox2(lbl_8053D658, lbl_8053D658, lbl_8053D65C, lbl_8053D65C), TColor(0xFFFFFFFF),
                                0, 0, 0, 0);
                    fn_8015F454(lbl_8053AB10->unk_0x34,
                                TBox2(center.x - lbl_8053D660, center.y - lbl_8053D660, lbl_8053D660 + center.x,
                                      lbl_8053D660 + center.y),
                                TBox2(center.x - size.x, center.y - size.y, center.x + size.x, center.y + size.y),
                                TColor(0xFFFFFFFF), 0, self->unk_0x294, 1, 0);
                    break;
                }
                }
            }
        }
    }

    if (self->unk_0x288 > lbl_8053D628) {
        f32 ratio = self->unk_0x288 * self->unk_0x288;
        TColor color(0, 0, 0, lbl_8053D668 * ratio);
        f32 barHeight;

        fn_8013B460(lbl_8053AB10);
        barHeight = lbl_8053D66C * ratio;
        fn_80093BD0(lbl_8053D628, lbl_8053D628, lbl_8053A980->getFbWidth(), barHeight, color);
        fn_80093BD0(lbl_8053D628, lbl_8053A980->getEfbHeight() - barHeight, lbl_8053A980->getFbWidth(),
                    lbl_8053A980->getEfbHeight(), color);
    }
}
#pragma cplusplus reset
