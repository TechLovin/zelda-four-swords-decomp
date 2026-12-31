// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JUTVideo JUTVideo;

typedef struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
    /* 0x08 */ u16 xfbHeight;
    /* 0x0A */ u16 viXOrigin;
    /* 0x0C */ u16 viYOrigin;
    /* 0x0E */ u16 viWidth;
    /* 0x10 */ u16 viHeight;
    /* 0x14 */ s32 xFBmode;
    /* 0x18 */ u8 field_rendering;
    /* 0x19 */ u8 aa;
    /* 0x1A */ u8 sample_pattern[12][2];
    /* 0x32 */ u8 vfilter[7];
} GXRenderModeObj;

extern void fn_80092FD0(JUTVideo* self, const GXRenderModeObj* mode); /* JUTVideo::setRenderMode */
extern JUTVideo* lbl_8053A980;                                        /* JUTVideo::sManager */
extern GXRenderModeObj lbl_8049F090;

void fn_8013AAD4(void) {
    fn_80092FD0(lbl_8053A980, &lbl_8049F090);
}
