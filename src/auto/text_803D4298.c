// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct J2DPane {
    /* 0x00 */ u8 unk_0x00[0xB0];
    /* 0xB0 */ u8 mVisible;
} J2DPane;

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPane {
    /* 0x00 */ u8 unk_0x00[0x04];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x22 - 0x08];
    /* 0x22 */ s16 mMoveTimer;
} UnkPane;

typedef struct UnkStruct_803D4298 {
    /* 0x0000 */ u8 unk_0x0000[0x18];
    /* 0x0018 */ UnkPane* unk_0x18;
    /* 0x001C */ UnkPane* unk_0x1C[2];
    /* 0x0024 */ UnkPane* unk_0x24;
    /* 0x0028 */ UnkPane* unk_0x28;
    /* 0x002C */ UnkPane* unk_0x2C[8];
    /* 0x004C */ UnkPane* unk_0x4C;
    /* 0x0050 */ s32 unk_0x50;
    /* 0x0054 */ s32 unk_0x54;
    /* 0x0058 */ u8 unk_0x0058[0x82 - 0x58];
    /* 0x0082 */ s16 unk_0x82;
    /* 0x0084 */ s16 mTimer;
    /* 0x0086 */ u8 unk_0x0086[0x1B4 - 0x86];
    /* 0x01B4 */ u8 unk_0x01B4;
    /* 0x01B5 */ u8 unk_0x01B5[0x216C - 0x1B5];
    /* 0x216C */ u8 mState;
    /* 0x216D */ u8 mNextState;
    /* 0x216E */ u8 unk_0x216E;
    /* 0x216F */ u8 unk_0x216F;
    /* 0x2170 */ u8 mCursor;
    /* 0x2171 */ u8 unk_0x2171; // copy of mCursor
    /* 0x2172 */ u8 unk_0x2172;
    /* 0x2173 */ u8 mWindowAlpha;
    /* 0x2174 */ u8 mWindowState;
    /* 0x2175 */ u8 unk_0x2175;
    /* 0x2176 */ u8 unk_0x2176;
    /* 0x2177 */ u8 unk_0x2177;
} UnkStruct_803D4298;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x24D];
    /* 0x24D */ u8 unk_0x24D;
    /* 0x24E */ u8 unk_0x24E[0x106];
} UnkStruct_80529DEC; // size 0x354

typedef struct UnkSelectWindow UnkSelectWindow;

extern UnkStruct_80529DEC lbl_80529DEC;
extern void* lbl_8053AD30;
extern UnkSelectWindow* lbl_8053AEC0;
extern void* lbl_8053AF80;

u32 fn_80309C4C(void* self, u32 mask, s32 count);
void fn_804310BC(UnkSelectWindow* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);

void fn_803D4298(UnkStruct_803D4298* self) {
    if (fn_80309C4C(lbl_8053AD30, 1, -1)) {
        if (self->mCursor != 0) {
            self->mCursor--;
            self->unk_0x2171 = self->mCursor;
            self->unk_0x82 = 1;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else if (fn_80309C4C(lbl_8053AD30, 2, -1)) {
        if (self->mCursor < 1) {
            self->mCursor++;
            self->unk_0x2171 = self->mCursor;
            self->unk_0x82 = 1;
            fn_80458880(lbl_8053AF80, 0x26, -1);
        }
    } else if (fn_80309C4C(lbl_8053AD30, 0x100, -1)) {
        self->unk_0x2175 = 0;
        self->unk_0x2171 = self->mCursor;
        if (self->mCursor == 0) {
            self->mState = 5;
            fn_80458880(lbl_8053AF80, 0xB, -1);
        } else {
            self->unk_0x01B4 = 1;
            if (lbl_80529DEC.unk_0x24D != 0) {
                self->unk_0x18->mMoveTimer = 0;
                self->unk_0x1C[0]->mMoveTimer = 0;
                self->unk_0x1C[1]->mMoveTimer = 0;
                self->unk_0x24->mMoveTimer = 0;
                if (self->unk_0x2176 != 0) {
                    self->unk_0x4C->mMoveTimer = 0;
                }
                self->unk_0x28->mPane->mVisible = FALSE;
                self->mTimer = 0;
                self->unk_0x216F = 2;
                self->unk_0x2171 = self->mCursor;
                if (self->mWindowState != 0) {
                    fn_804310BC(lbl_8053AEC0);
                    self->mWindowAlpha = 0;
                }
                self->mNextState = 25;
                self->mState = 4;
            } else {
                self->mCursor = 0;
                self->unk_0x54 = 130;
                self->unk_0x2177 = 0;
                self->mNextState = 3;
            }
            fn_80458880(lbl_8053AF80, 0xC, -1);
        }
        self->unk_0x82 = 1;
    }
}
