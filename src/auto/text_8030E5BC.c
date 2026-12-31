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

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

typedef struct UnkViewport {
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
    /* 0x8 */ s32 width;
    /* 0xC */ s32 height;
} UnkViewport;

typedef struct UnkView_8030E5BC {
    /* 0x000 */ u8 unk_0x000[0x144];
    /* 0x144 */ UnkViewport mViewport;
    /* 0x154 */ UnkRect unk_0x154;
    /* 0x164 */ u8 unk_0x164[0x174 - 0x164];
    /* 0x174 */ s32 unk_0x174;
    /* 0x178 */ u8 unk_0x178;
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 unk_0x17A;
    /* 0x17B */ u8 unk_0x17B;
    /* 0x17C */ u8 unk_0x17C;
    /* 0x17D */ u8 unk_0x17D;
    /* 0x17E */ u8 unk_0x17E;
    /* 0x17F */ u8 unk_0x17F[0x1B4 - 0x17F];
    /* 0x1B4 */ f32 unk_0x1B4;
    /* 0x1B8 */ f32 unk_0x1B8;
    /* 0x1BC */ f32 unk_0x1BC;
    /* 0x1C0 */ f32 unk_0x1C0;
    /* 0x1C4 */ s32 unk_0x1C4;
    /* 0x1C8 */ s32 unk_0x1C8;
    /* 0x1CC */ s32 unk_0x1CC;
    /* 0x1D0 */ s32 unk_0x1D0;
    /* 0x1D4 */ f32 unk_0x1D4;
    /* 0x1D8 */ f32 unk_0x1D8;
    /* 0x1DC */ f32 unk_0x1DC;
    /* 0x1E0 */ f32 unk_0x1E0;
    /* 0x1E4 */ f32 unk_0x1E4;
    /* 0x1E8 */ u8 unk_0x1E8;
    /* 0x1E9 */ u8 unk_0x1E9[0x7F0 - 0x1E9];
    /* 0x7F0 */ s32 unk_0x7F0;
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F7 */ u8 unk_0x7F7[0x838 - 0x7F7];
    /* 0x838 */ s32 unk_0x838;
    /* 0x83C */ s32 unk_0x83C;
    /* 0x840 */ u8 unk_0x840;
    /* 0x841 */ u8 unk_0x841[0x858 - 0x841];
    /* 0x858 */ f32 unk_0x858;
} UnkView_8030E5BC;

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern const f32 lbl_805416C8; /* 0.0f */
extern const f32 lbl_805416D8; /* 1.0f */
extern const f32 lbl_805416EC; /* -1.0f */
extern const f32 lbl_80541724; /* 512.0f */
extern const f32 lbl_80541728; /* 384.0f */
extern const f32 lbl_8054172C; /* 256.0f */
extern const f32 lbl_80541730; /* 192.0f */
extern const f32 lbl_80541734; /* 1024.0f */

void fn_8030CB10(UnkView_8030E5BC* self, const UnkRect* rect, f32 distance);

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void UnkViewport_set(UnkViewport* self, s32 x, s32 y, s32 width, s32 height) {
    self->x = x;
    self->y = y;
    self->width = width;
    self->height = height;
}

void fn_8030E5BC(UnkView_8030E5BC* self) {
    UnkRect rect;

    UnkRect_set(&self->unk_0x154, lbl_805416C8, lbl_805416C8, lbl_80541724, lbl_80541728);
    self->unk_0x1E8 = 0;
    self->unk_0x1B4 = self->unk_0x1B8 = lbl_805416C8;
    self->unk_0x1BC = self->unk_0x1C0 = lbl_805416C8;
    self->unk_0x1DC = self->unk_0x1E0 = self->unk_0x1E4 = lbl_805416C8;
    self->unk_0x1C4 = 0;
    self->unk_0x1C8 = 0;
    self->unk_0x1CC = 0;
    self->unk_0x1D0 = 0;
    self->unk_0x1D4 = lbl_805416EC;
    self->unk_0x1D8 = lbl_805416EC;
    UnkRect_set(&rect, lbl_805416C8, lbl_805416C8, lbl_8054172C, lbl_80541730);
    fn_8030CB10(self, &rect, lbl_80541734);
    self->unk_0x7F0 = 0;
    self->unk_0x7F4 = 0;
    self->unk_0x7F5 = 0;
    self->unk_0x838 = -1;
    self->unk_0x7F6 = 0;
    self->unk_0x83C = -1;
    self->unk_0x840 = 0;
    UnkViewport_set(&self->mViewport, 0, 0, getFbWidth(lbl_8053A980), getEfbHeight(lbl_8053A980));
    self->unk_0x858 = lbl_805416D8;
    self->unk_0x174 = 0;
    self->unk_0x178 = 0;
    self->unk_0x179 = 0;
    self->unk_0x17A = 0;
    self->unk_0x17B = 0;
    self->unk_0x17C = 0;
    self->unk_0x17D = 0;
    self->unk_0x17E = 0;
}
