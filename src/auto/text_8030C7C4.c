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

typedef struct UnkRect_8030C7C4 {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect_8030C7C4;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x17E];
    /* 0x17E */ u8 unk_0x17E;
    /* 0x180 */ UnkRect_8030C7C4 unk_0x180;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_805416E8; /* 0.5f */

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

static inline UnkStruct_8053AB10_24* getView(void) {
    return lbl_8053AB10->unk_0x24;
}

static inline void setViewRect(UnkStruct_8053AB10_24* view, f32 left, f32 top, f32 right, f32 bottom) {
    view->unk_0x180.left = left;
    view->unk_0x180.top = top;
    view->unk_0x180.right = right;
    view->unk_0x180.bottom = bottom;
    view->unk_0x17E = 1;
}

static inline void copyViewRect(UnkStruct_8053AB10_24* view, const UnkRect_8030C7C4* rect) {
    view->unk_0x180.left = rect->left;
    view->unk_0x180.top = rect->top;
    view->unk_0x180.right = rect->right;
    view->unk_0x180.bottom = rect->bottom;
    view->unk_0x17E = 1;
}

static inline void setViewCenter(UnkStruct_8053AB10_24* view, const Vec2f* center, f32 width, f32 height) {
    view->unk_0x180.left = center->x - 0.5f * width;
    view->unk_0x180.top = center->y - 0.5f * height;
    view->unk_0x180.right = center->x + 0.5f * width;
    view->unk_0x180.bottom = center->y + 0.5f * height;
    view->unk_0x17E = 1;
}

static inline void setRect(UnkRect_8030C7C4* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

void fn_8030C7C4(void* arg0, const Vec2f* center, f32 width) {
    f32 height = width * getEfbHeight(lbl_8053A980) / getFbWidth(lbl_8053A980);
    UnkRect_8030C7C4 rect;

    rect.left = center->x - 0.5f * width;
    rect.right = center->x + 0.5f * width;
    rect.top = center->y - 0.5f * height;
    rect.bottom = center->y + 0.5f * height;
    getView()->unk_0x180 = rect;
    getView()->unk_0x17E = 1;
}
