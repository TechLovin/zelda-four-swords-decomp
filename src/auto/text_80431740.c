// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPaneMove {
    /* 0x00 */ u8 unk_0x00[0x22];
    /* 0x22 */ s16 mFrame;
} UnkPaneMove;

/* See fn_80431900, which opens it. */
typedef struct UnkSelectWindow {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ UnkPaneMove* unk_0x0C;
    /* 0x10 */ u8 unk_0x10[0xD8];
    /* 0xE8 */ s16 unk_0xE8;
    /* 0xEA */ u8 unk_0xEA;
    /* 0xEB */ u8 unk_0xEB;
    /* 0xEC */ u8 unk_0xEC;
} UnkSelectWindow;

extern const f32 lbl_80543AF8; /* 0.0f */
extern const f32 lbl_80543B98; /* 480.0f */

/* Moves the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);

BOOL fn_80431740(UnkSelectWindow* self) {
    if (self->unk_0xEC != 0) {
        if (!fn_80402940(self->unk_0x0C, 10, 0, lbl_80543AF8, lbl_80543B98)) {
            return FALSE;
        }
        self->unk_0xE8 = 0;
        self->unk_0xEC = 0;
    }
    return TRUE;
}
