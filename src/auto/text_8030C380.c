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

typedef struct UnkRect_8030C380 {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect_8030C380;

/* the view lbl_8053AB10->0x24 points to (see text_8030C7C4.c) */
typedef struct UnkView_8030C380 {
    /* 0x000 */ u8 unk_0x000[0x164];
    /* 0x164 */ UnkRect_8030C380 unk_0x164;
} UnkView_8030C380;

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern const f32 lbl_805416C8; /* 0.0f */

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

/* screen position -> position in the view's rectangle */
static inline void screenToView(UnkView_8030C380* self, f32 x, f32 y, Vec3f* out) {
    UnkRect_8030C380* rect = &self->unk_0x164;

    Vec3f_set(out, rect->left + x * (rect->right - rect->left) / getFbWidth(lbl_8053A980),
              rect->top + y * (rect->bottom - rect->top) / getEfbHeight(lbl_8053A980), 0.0f);
}

void fn_8030C380(UnkView_8030C380* self, Vec3f* corners) {
    screenToView(self, lbl_805416C8, lbl_805416C8, &corners[0]);
    screenToView(self, getFbWidth(lbl_8053A980), getEfbHeight(lbl_8053A980), &corners[1]);
}
