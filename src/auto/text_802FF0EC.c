// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct {
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
    /* 0x8 */ s32 width;
    /* 0xC */ s32 height;
} UnkRect;

/* one entry per player in the arrays of 4 */
typedef struct {
    /* 0x0000 */ u8 unk_0x0000[0xFC];
    /* 0x00FC */ void* unk_0x00FC;
    /* 0x0100 */ u8 unk_0x0100[0x11C - 0x100];
    /* 0x011C */ void* unk_0x011C[4];
    /* 0x012C */ u8 unk_0x012C[0x148 - 0x12C];
    /* 0x0148 */ u8 unk_0x0148[4];
    /* 0x014C */ u8 unk_0x014C[0x150 - 0x14C];
    /* 0x0150 */ UnkRect unk_0x0150[4];
    /* 0x0190 */ UnkRect unk_0x0190[4];
    /* 0x01D0 */ u8 unk_0x01D0[0x210 - 0x1D0];
    /* 0x0210 */ u8 unk_0x0210[4];
    /* 0x0214 */ u8 unk_0x0214;
    /* 0x0215 */ u8 unk_0x0215[0x21C - 0x215];
    /* 0x021C */ UnkRect unk_0x021C;
    /* 0x022C */ u8 unk_0x022C[0x230 - 0x22C];
    /* 0x0230 */ s32 unk_0x0230; /* player, or -1 */
    /* 0x0234 */ u8 unk_0x0234[0xBF98 - 0x234];
    /* 0xBF98 */ u8 unk_0xBF98;
} UnkStruct_802FF0EC;

typedef struct {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
} UnkStruct_8053AAF8;

extern s32 lbl_80506D88[4];
extern s32 lbl_80506D98[4];
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern u8 lbl_8053ACF0[4];
extern void* lbl_8053AD30; /* global instance */

#pragma cplusplus on
extern "C" {
void fn_802FB69C(UnkStruct_802FF0EC* self, s32 player, void* arg2, UnkRect* arg3, UnkRect* arg4, u8 arg5, s32 arg6,
                 u8 arg7);
u8 fn_80301D30(s32 index);
u8 fn_8030A364(void* self, s32 port);
s32 fn_8030AAF4(s32 player);
void fn_80432638(void* self);
void fn_80432750(void* self, bool arg1, f32 x, f32 y, f32 width, f32 height);
}

/* draws every player's screen; returns whether fn_80432750 was called */
static inline bool drawPlayerScreens(UnkStruct_802FF0EC* self) {
    bool drawn = false;

    for (s32 i = 0; i < 4; i++) {
        if (self->unk_0x0148[i] != 0 && lbl_8053AAF8->unk_0x4C != 0xC) {
            if (self->unk_0x0214 != 0) {
                s32 player = self->unk_0x0230;

                if (i == player || player == -1) {
                    fn_80432750(self->unk_0x00FC, player == -1, self->unk_0x021C.x, self->unk_0x021C.y,
                                self->unk_0x021C.width, self->unk_0x021C.height);
                    drawn = true;
                }
            }

            s32 size = 0;
            s32 alpha = 0xFF;
            if (fn_80301D30(i) == 1) {
                size = lbl_8053ACF0[i] >> 1;
            } else if (fn_80301D30(i) == 2 &&
                       (fn_8030A364(lbl_8053AD30, fn_8030AAF4(i)) || lbl_80506D88[i] == lbl_80506D98[i])) {
                alpha = (0x10 - lbl_8053ACF0[i]) * 0x10;
                if (alpha > 0xFF) {
                    alpha = 0xFF;
                }
            }

            fn_802FB69C(self, i, self->unk_0x011C[i], &self->unk_0x0150[i], &self->unk_0x0190[i], self->unk_0x0210[i],
                        size, alpha);
        }
    }
    return drawn;
}
#pragma cplusplus reset

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_802FF0EC(UnkStruct_802FF0EC* self) {
    s32 alpha;
    s32 size;
    s32 i;
    bool drawn = false;

    for (i = 0; i < 4; i++) {
        if (self->unk_0x0148[i] != 0 && lbl_8053AAF8->unk_0x4C != 0xC) {
            if (self->unk_0x0214 != 0) {
                s32 player = self->unk_0x0230;

                if (i == player || player == -1) {
                    fn_80432750(self->unk_0x00FC, player == -1, self->unk_0x021C.x, self->unk_0x021C.y,
                                self->unk_0x021C.width, self->unk_0x021C.height);
                    drawn = true;
                }
            }

            size = 0;
            alpha = 0xFF;
            if (fn_80301D30(i) == 1) {
                size = lbl_8053ACF0[i] >> 1;
            } else if (fn_80301D30(i) == 2 &&
                       (fn_8030A364(lbl_8053AD30, fn_8030AAF4(i)) || lbl_80506D88[i] == lbl_80506D98[i])) {
                alpha = (0x10 - lbl_8053ACF0[i]) * 0x10;
                if (alpha > 0xFF) {
                    alpha = 0xFF;
                }
            }

            fn_802FB69C(self, i, self->unk_0x011C[i], &self->unk_0x0150[i], &self->unk_0x0190[i], self->unk_0x0210[i],
                        size, alpha);
        }
    }

    if (drawn) {
        fn_80432638(self->unk_0x00FC);
    }
    self->unk_0xBF98 = 0;
}
#pragma cplusplus reset
