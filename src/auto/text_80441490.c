// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct GXRenderModeObj {
    /* 0x0 */ s32 viTVmode;
    /* 0x4 */ u16 fbWidth;
    /* 0x6 */ u16 efbHeight;
}; /* only the start is known */

struct JUTVideo {
    /* 0x0 */ void* vtable;
    /* 0x4 */ GXRenderModeObj* mRenderMode;
}; /* only the start is known */

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0x82 - 0x80];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
};

struct UnkStruct_8053AB10_20 {
    /* 0x000 */ u8 unk_0x000[0x22C];
    /* 0x22C */ s32 unk_0x22C; /* player index */
    /* 0x230 */ u8 unk_0x230[0x234 - 0x230];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mX;
    /* 0x23C */ s32 mY;
    /* 0x240 */ s32 mWidth;
    /* 0x244 */ s32 mHeight;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_20* unk_0x20;
};

struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0xED];
    /* 0x0ED */ u8 unk_0xED;
    /* 0x0EE */ u8 unk_0xEE;
    /* 0x0EF */ u8 unk_0xEF[0x110 - 0xEF];
    /* 0x110 */ s32 unk_0x110; /* player index */
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ u8 unk_0x120[0x1A8 - 0x120];
    /* 0x1A8 */ s32 unk_0x1A8; /* player index, 4 for all of them */
};

/* Same object as in text_80441318.c */
class UnkStruct_80441318 {
public:
    typedef void (UnkStruct_80441318::*StateFunc)();

    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ s32 unk_0x4; /* player index, negative when there is none */
    /* 0x8 */ s32 unk_0x8; /* frames without a player */
    /* 0xC */ u8 unk_0xC[0xE - 0xC];
    /* 0xE */ u8 unk_0xE; /* state */
};

extern "C" {
extern UnkStruct_80441318::StateFunc lbl_804B19BC[3];
extern UnkStruct_80529DEC lbl_80529DEC;
extern s32 lbl_8053A160;
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_8053AD78* lbl_8053AD78;

s32 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */
s32 fn_8023DE58(s32 player);               /* the player's layer */
void* fn_802D6A9C(void);
u8 fn_802DCD0C(void* scene);
}

static inline int getFbWidth(const JUTVideo* video) {
    return video->mRenderMode->fbWidth;
}

static inline int getEfbHeight(const JUTVideo* video) {
    return video->mRenderMode->efbHeight;
}

static inline void setWindow(UnkStruct_8053AB10_20* self, s32 player, s32 x, s32 y, s32 width, s32 height, s32 arg6) {
    self->unk_0x22C = player;
    self->mX = x;
    self->mY = y;
    self->mWidth = width;
    self->mHeight = height;
    self->unk_0x234 = arg6;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80441490(UnkStruct_80441318* self) {
    if (!lbl_8053AAF8->unk_0x7F) {
        self->unk_0x4 = -1;

        s32 x = (getFbWidth(lbl_8053A980) - 365) / 2;
        s32 y = (getEfbHeight(lbl_8053A980) - 261) / 2;
        s32 count = 0;
        s32 player;

        if (lbl_80529DEC.unk_0x1A8 >= 0 && lbl_80529DEC.unk_0x1A8 < 4) {
            if (fn_8023DE58(lbl_80529DEC.unk_0x1A8) >= 8) {
                self->unk_0x4 = lbl_80529DEC.unk_0x1A8;
            }
        } else if (lbl_80529DEC.unk_0x1A8 == 4) {
            for (s32 i = 0; i < 4; i++) {
                if ((lbl_8053AAF8->unk_0x82 & (u8)(1 << i)) && fn_8023DE58(i) >= 8) {
                    count++;
                }
            }
            if (count == fn_80138A30(lbl_8053AAF8)) {
                self->unk_0x4 = 0;
            }
        }

        player = self->unk_0x4;
        if (player >= 0) {
            setWindow(lbl_8053AB10->unk_0x20, player, x, y, 365, 261, 0);
        }
    } else if (lbl_8053AD78->unk_0xED) {
        s32 x = (getFbWidth(lbl_8053A980) - 365) / 2;
        s32 y = (getEfbHeight(lbl_8053A980) - 261) / 2;
        s32 player;

        self->unk_0x4 = lbl_8053AD78->unk_0x110;
        player = self->unk_0x4;
        if (player >= 0) {
            setWindow(lbl_8053AB10->unk_0x20, player, x, y, 365, 261, lbl_8053AD78->unk_0xEE);
        }
    } else if (lbl_80529DEC.unk_0x118 == 0 && lbl_80529DEC.unk_0x11C == 2) {
        s32 player;

        self->unk_0x4 = lbl_8053A160;
        player = self->unk_0x4;
        if (player >= 0) {
            setWindow(lbl_8053AB10->unk_0x20, player, (getFbWidth(lbl_8053A980) - 365) / 2,
                      (getEfbHeight(lbl_8053A980) - 261) / 2, 365, 261, 0);
        }
    } else {
        if (fn_802DCD0C(fn_802D6A9C()) == TRUE) {
            self->unk_0xE = 0;
        }
        (self->*lbl_804B19BC[self->unk_0xE])();
    }
}
#pragma cplusplus reset
