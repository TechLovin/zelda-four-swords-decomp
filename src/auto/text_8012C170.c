// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
} GXRenderModeObj;

typedef struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
} JUTVideo;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_8012B0D8 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x198 - 0x8];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x250 - 0x234];
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x3B8 - 0x258];
    /* 0x3B8 */ Vec3f unk_0x3B8[4];
    /* 0x3E8 */ s32 unk_0x3E8;
    /* 0x3EC */ s32 unk_0x3EC;
    /* 0x3F0 */ s32 unk_0x3F0;
    /* 0x3F4 */ f32 unk_0x3F4;
} UnkStruct_8012B0D8;

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern const s32 lbl_804650C8[3];
extern const f32 lbl_8053CB8C; /* 0.0f */
extern const f32 lbl_8053CBB0; /* 0.5f */
extern const f32 lbl_8053CBB4; /* -16.0f */
extern const f32 lbl_8053CBEC;

u8 fn_8012A5EC(UnkStruct_8012B0D8* self);
void fn_8022FE80(s32 index, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_80118454(void* self);
void* fn_80119DD0(void);
void fn_80119468(void* self, s32 arg1, s32 arg2);

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

#pragma cplusplus on
struct TVec3f {
    TVec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    TVec3f(const TVec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other;
        z = other.z;
        *(__vec2x32float__*)this = xy;
    }

    f32 x;
    f32 y;
    f32 z;
};

extern "C" u8 fn_8038BD08(s32 arg0, s32 arg1, s32 arg2, TVec3f pos, s32 arg4);
#pragma cplusplus reset

