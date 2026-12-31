// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct GXRenderModeObj {
    /* 0x0 */ s32 viTVmode;
    /* 0x4 */ u16 fbWidth;
    /* 0x6 */ u16 efbHeight;
} GXRenderModeObj; /* only the start is known */

typedef struct JUTVideo {
    /* 0x0 */ void* vtable;
    /* 0x4 */ GXRenderModeObj* mRenderMode;
} JUTVideo; /* only the start is known */

typedef struct UnkStruct_8053AB10_20 {
    /* 0x000 */ u8 unk_0x000[0x22C];
    /* 0x22C */ s32 unk_0x22C; /* player index */
    /* 0x230 */ u8 unk_0x230[0x234 - 0x230];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mX;
    /* 0x23C */ s32 mY;
    /* 0x240 */ s32 mWidth;
    /* 0x244 */ s32 mHeight;
} UnkStruct_8053AB10_20;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_20* unk_0x20;
} UnkStruct_8053AB10;

typedef struct UnkStruct_80441318 {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ s32 unk_0x4; /* player index, negative when there is none */
    /* 0x8 */ s32 unk_0x8; /* frames without a player */
    /* 0xC */ u8 unk_0xC[0xE - 0xC];
    /* 0xE */ u8 unk_0xE; /* state */
} UnkStruct_80441318;

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern UnkStruct_8053AB10* lbl_8053AB10;

s32 fn_80231A50(void);
s32 fn_8022F340(s32 index);

static inline int getFbWidth(const JUTVideo* video) {
    return video->mRenderMode->fbWidth;
}

static inline int getEfbHeight(const JUTVideo* video) {
    return video->mRenderMode->efbHeight;
}

static inline void setWindow(UnkStruct_8053AB10_20* self, s32 player, s32 x, s32 y, s32 width, s32 height) {
    self->unk_0x22C = player;
    self->mX = x;
    self->mY = y;
    self->mWidth = width;
    self->mHeight = height;
    self->unk_0x234 = 0;
}

void fn_80441318(UnkStruct_80441318* self) {
    s32 player = fn_80231A50();

    if (player < 0) {
        if (self->unk_0x8 < 3) {
            self->unk_0x8++;
        } else {
            self->unk_0x4 = player;
        }
    } else {
        self->unk_0x4 = fn_8022F340(player);
        self->unk_0x8 = 0;
    }

    player = self->unk_0x4;
    if (player >= 0) {
        setWindow(lbl_8053AB10->unk_0x20, player, (getFbWidth(lbl_8053A980) - 365) / 2,
                  (getEfbHeight(lbl_8053A980) - 261) / 2, 365, 261);
    } else {
        self->unk_0xE = 1;
    }
}
