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

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkRect_8030C4A0 {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect_8030C4A0;

typedef struct UnkScissor_8030C4A0 {
    /* 0x0 */ u32 left;
    /* 0x4 */ u32 top;
    /* 0x8 */ u32 right;
    /* 0xC */ u32 bottom;
} UnkScissor_8030C4A0;

/* same view as in text_8030C380.c */
typedef struct UnkView_8030C4A0 {
    /* 0x000 */ u8 unk_0x000[0x144];
    /* 0x144 */ UnkScissor_8030C4A0 unk_0x144;
    /* 0x154 */ u8 unk_0x154[0x164 - 0x154];
    /* 0x164 */ UnkRect_8030C4A0 unk_0x164;
} UnkView_8030C4A0;

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */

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

void fn_8030C4A0(UnkView_8030C4A0* self, const Vec2f* pos, u8 useScissor, Vec3f* out) {
    UnkRect_8030C4A0* rect = &self->unk_0x164;

    if (useScissor) {
        UnkScissor_8030C4A0* scissor = &self->unk_0x144;

        Vec3f_set(out, rect->left + (pos->x - scissor->left) * (rect->right - rect->left) / (scissor->right - scissor->left),
                  rect->top + (pos->y - scissor->top) * (rect->bottom - rect->top) / (scissor->bottom - scissor->top), 0.0f);
    } else {
        Vec3f_set(out, rect->left + pos->x * (rect->right - rect->left) / getFbWidth(lbl_8053A980),
                  rect->top + pos->y * (rect->bottom - rect->top) / getEfbHeight(lbl_8053A980), 0.0f);
    }
}
