// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct GXRenderModeObj GXRenderModeObj;
typedef struct JUTVideo JUTVideo;

typedef struct THPVideoInfo {
    /* 0x0 */ u32 mXSize;
    /* 0x4 */ u32 mYSize;
    /* 0x8 */ u32 mVideoType;
} THPVideoInfo; // size 0xC

extern u32 lbl_8053AEA4;          // x of the centered movie
extern u32 lbl_8053AEA8;          // y of the centered movie
extern THPVideoInfo lbl_8052BEC0; // info of the open movie

JUTVideo* fn_80428294(void);                         // JUTVideo::getManager
const GXRenderModeObj* fn_8042828C(JUTVideo* video); // JUTVideo::getRenderMode
u8 fn_804286A0(void);                                // is the movie ready to draw?
/* THPPlayerDrawCurrentFrame */
s32 fn_804288A0(const GXRenderModeObj* rmode, u32 x, u32 y, u32 polygonWidth, u32 polygonHeight);
void fn_80428A88(void); // THPPlayerDrawDone

void fn_804281FC(s32 x, s32 y, s32 width, s32 height) {
    if (fn_804286A0()) {
        fn_804288A0(fn_8042828C(fn_80428294()), lbl_8053AEA4 + x, lbl_8053AEA8 + y, lbl_8052BEC0.mXSize + width,
                    lbl_8052BEC0.mYSize + height);
        fn_80428A88();
    }
}
