// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void add(f32 x, f32 y);
    /* 0x18 */ virtual void resize(f32 width, f32 height);
    /* 0x1C */ virtual void unk_0x1C();
    /* 0x20 */ virtual void unk_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x4];
    /* 0xB0 */ u8 mVisible;
};

/* A layout pane and its movement (see fn_80402940). */
struct UnkPane {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
};

/* same object as in text_803D5554.c */
class UnkClass_803D5090 {
public:
    /* 0x0000 */ u8 unk_0x0000[0xC];
    /* 0x000C */ J2DPane* unk_0x0C; // text box
    /* 0x0010 */ J2DPane* unk_0x10; // text box
    /* 0x0014 */ u8 unk_0x0014[0x1C - 0x14];
    /* 0x001C */ UnkPane* unk_0x1C[2];
    /* 0x0024 */ u8 unk_0x0024[0x28 - 0x24];
    /* 0x0028 */ UnkPane* unk_0x28;
    /* 0x002C */ u8 unk_0x002C[0x50 - 0x2C];
    /* 0x0050 */ u32 mMessageId;
    /* 0x0054 */ u32 mNextMessageId;
    /* 0x0058 */ u8 unk_0x0058[0x80 - 0x58];
    /* 0x0080 */ s16 unk_0x80;
    /* 0x0082 */ u8 unk_0x0082[0x86 - 0x82];
    /* 0x0086 */ s16 mMessageTimer;
    /* 0x0088 */ char mMessage[0x216C - 0x88]; // only the start is known
    /* 0x216C */ u8 mState;
    /* 0x216D */ u8 mNextState;
    /* 0x216E */ u8 unk_0x216E;
    /* 0x216F */ u8 unk_0x216F;
};

struct UnkStruct_8050DB0C {
    /* 0x00 */ u8 unk_0x00[0xE4];
    /* 0xE4 */ s16 unk_0xE4; /* frames before the text fades over */
    /* 0xE6 */ s16 unk_0xE6; /* frames the fade takes */
    /* 0xE8 */ s16 unk_0xE8; /* frames before the panes at 0x1C move */
    /* 0xEA */ s16 unk_0xEA; /* frames their movement takes */
    /* 0xEC */ s16 unk_0xEC; /* frames between the panes at 0x1C */
};

extern "C" {
extern UnkStruct_8050DB0C lbl_8050DB0C;
extern void* lbl_8053AF80;
extern const f32 lbl_805434C0;
extern const f32 lbl_805434CC; /* 1.0f */
extern const f32 lbl_805434D4;
extern const f32 lbl_805434D8; /* 255.0f */

char* fn_8006D9C0(char* dst, const char* src); /* strcpy */
char* fn_8009F0D0(J2DPane* self);              /* J2DTextBox::getStringPtr */
/* Moves the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402940(UnkPane* self, s16 duration, u8 easing, f32 start, f32 end);
void fn_80458880(void* self, u32 arg1, s8 arg2);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803D4484(UnkClass_803D5090* self) {
    s16 fadeDelay = lbl_8050DB0C.unk_0xE4;
    s16 fadeDuration = lbl_8050DB0C.unk_0xE6;
    s16 moveDelay = lbl_8050DB0C.unk_0xE8;
    s16 moveDuration = lbl_8050DB0C.unk_0xEA;
    s16 interval = lbl_8050DB0C.unk_0xEC;
    u8 finished[3]; // the two panes at 0x1C, the text

    finished[0] = finished[1] = finished[2] = FALSE;
    self->mMessageTimer++;

    if (self->unk_0x216F == 1) {
        for (s32 i = 0; i < 2; i++) {
            if (self->mMessageTimer > moveDelay + i * interval) {
                finished[i] = fn_80402940(self->unk_0x1C[i], moveDuration, 0, lbl_805434D4, lbl_805434C0);
            }
        }
        if (finished[0] && finished[1]) {
            self->unk_0x216F = 3;
            self->unk_0x80 = 30;
            self->unk_0x28->mPane->mVisible = TRUE;
        }
    } else if (self->unk_0x216F == 2) {
        for (s32 i = 0; i < 2; i++) {
            if (self->mMessageTimer > moveDelay + i * interval) {
                finished[i] = fn_80402940(self->unk_0x1C[i], moveDuration, 0, lbl_805434C0, lbl_805434D4);
            }
        }
        if (self->mMessageTimer > moveDelay + 1) {
            self->unk_0x28->mPane->mVisible = FALSE;
        }
        if (finished[0] && finished[1]) {
            self->unk_0x216F = 0;
        }
    } else {
        finished[0] = finished[1] = TRUE;
    }

    if (self->mMessageTimer > fadeDelay) {
        f32 ratio = (f32)(self->mMessageTimer - fadeDelay) / (f32)fadeDuration;

        self->unk_0x0C->setAlpha(lbl_805434D8 * (lbl_805434CC - ratio));
        self->unk_0x10->setAlpha(lbl_805434D8 * ratio);
        if (self->mMessageTimer >= fadeDuration + fadeDelay) {
            finished[2] = TRUE;
        }
    }

    if (finished[0] && finished[1] && finished[2]) {
        if (self->mNextMessageId == 0x80) {
            fn_80458880(lbl_8053AF80, 0x5B, -1);
        }
        fn_8006D9C0(fn_8009F0D0(self->unk_0x0C), self->mMessage);
        self->unk_0x0C->setAlpha(255);
        self->unk_0x10->setAlpha(0);
        self->mState = self->mNextState;
    }
}
#pragma cplusplus reset
