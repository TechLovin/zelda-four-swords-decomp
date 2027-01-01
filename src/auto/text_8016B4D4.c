// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    f32 f32;
} PPCWGPipe;

#define GXWGFifo (*(volatile PPCWGPipe*)0xCC008000)

typedef struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
} GXRenderModeObj;

typedef struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
} JUTVideo;

typedef struct JUTTexture JUTTexture;

typedef struct UnkStruct_8053AB10_20 {
    /* 0x0000 */ u8 unk_0x0000[0x2380];
    /* 0x2380 */ s32 unk_0x2380; /* cells in x */
    /* 0x2384 */ s32 unk_0x2384; /* cells in y */
} UnkStruct_8053AB10_20;

typedef struct UnkCamera {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ Mtx mViewMtx;
    /* 0x034 */ u8 unk_0x034[0x858 - 0x34];
    /* 0x858 */ f32 unk_0x858;
} UnkCamera;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_20* unk_0x20;
    /* 0x24 */ UnkCamera* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkStruct_8016B4D4 {
    /* 0x000 */ u8 unk_0x000[0x110];
    /* 0x110 */ JUTTexture* unk_0x110;
    /* 0x114 */ JUTTexture* unk_0x114;
    /* 0x118 */ JUTTexture* unk_0x118;
    /* 0x11C */ JUTTexture* unk_0x11C;
    /* 0x120 */ u8 unk_0x120[0x1C0 - 0x120];
    /* 0x1C0 */ s32 unk_0x1C0;
    /* 0x1C4 */ u8 unk_0x1C4[0x1CC - 0x1C4];
    /* 0x1CC */ u8 unk_0x1CC; /* draw textures 0x114 and 0x110 */
    /* 0x1CD */ u8 unk_0x1CD; /* draw textures 0x11C and 0x118 */
} UnkStruct_8016B4D4;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern const f32 lbl_8053D93C; /* 1.0f */
extern const f32 lbl_8053D944; /* 0.0f */
extern const f32 lbl_8053D950; /* 1.5f */
extern const f32 lbl_8053D97C; /* 0.75f */
extern const f32 lbl_8053D980; /* 1.0f / 4096.0f */
extern const f32 lbl_8053D984; /* 3.0f */

void fn_8013B460(UnkStruct_8053AB10* self);
void fn_8013B1E8(UnkStruct_8053AB10* self);
void fn_80092984(JUTTexture* self, s32 mapID);                   /* JUTTexture::load */
void fn_8005F538(u32 compareEnable, s32 func, u32 updateEnable); /* GXSetZMode */
void fn_8005C24C(s32 type, s32 fmt, u16 count);                  /* GXBegin */

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

#pragma cplusplus on

class TVec2f {
public:
    void mul(const TVec2f& other) {
        *(__vec2x32float__*)this = *(__vec2x32float__*)this * *(const __vec2x32float__*)&other;
    }

    f32 x;
    f32 y;
};

class TVec3f : public TVec2f {
public:
    TVec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    TVec3f() {}
    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void mul(const TVec3f& other) {
        __vec2x32float__ xy = *(__vec2x32float__*)&x * *(const __vec2x32float__*)&other.x;
        f32 newZ = z * other.z;
        *(__vec2x32float__*)&x = xy;
        z = newZ;
    }

    f32 x;
    f32 y;
    f32 z;
};

#pragma cplusplus reset

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

#pragma cplusplus on
extern "C" void fn_8016B4D4(UnkStruct_8016B4D4* self) {
    struct Pair {
        f32 x;
        f32 y;
    };
    struct Nested {
        Pair xy;
        f32 z;
    };
    f32 s = -lbl_8053AB10->unk_0x24->mViewMtx[0][3];
    f32 t = -lbl_8053AB10->unk_0x24->mViewMtx[1][3];
    Vec3f a;
    Vec3f b;
    Nested c;
    Nested d;

    a.x = s;
    a.y = t;
    a.z = lbl_8053D944;
    b.x = lbl_8053D93C;
    b.y = lbl_8053D984;
    b.z = lbl_8053D93C;
    *(__vec2x32float__*)&a = *(__vec2x32float__*)&a * *(__vec2x32float__*)&b;
    a.z *= b.z;

    c.xy.x = s;
    c.xy.y = t;
    c.z = lbl_8053D944;
    d.xy.x = lbl_8053D93C;
    d.xy.y = lbl_8053D97C;
    d.z = lbl_8053D93C;
    *(__vec2x32float__*)&c.xy = *(__vec2x32float__*)&c.xy * *(__vec2x32float__*)&d.xy;
    c.z *= d.z;

    fn_8013B460(lbl_8053AB10);
    GXPosition3f32(a.x, a.y, a.z);
    GXPosition3f32(c.xy.x, c.xy.y, c.z);
}
#pragma cplusplus reset
