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

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern const f32 lbl_8053F6F4; /* 0.5f */
extern const f32 lbl_8053F710;

BOOL fn_8043CB24(UnkClass_8053AED0* self, s32 value, f32 x, f32 y, f32 scale, u8 arg5, u8 arg6, u8 digits, u8 arg8);

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}
