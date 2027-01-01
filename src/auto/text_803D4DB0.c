// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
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
    /* 0x28 */ virtual void unk_0x28();
    /* 0x2C */ virtual void unk_0x2C();
    /* 0x30 */ virtual void unk_0x30();
    /* 0x34 */ virtual void unk_0x34();
    /* 0x38 */ virtual void unk_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
};

/* A layout pane and its movement (see fn_80402940). */
struct UnkPane {
    /* 0x00 */ u8 unk_0x00[0x22];
    /* 0x22 */ s16 mMoveTimer;
};

struct UnkSelectWindow;

/* same object as in text_803D5554.c */
class UnkClass_803D5090 {
public:
    /* 0x0000 */ u8 unk_0x0000[0x4];
    /* 0x0004 */ J2DPane* mScreen;
    /* 0x0008 */ u8 unk_0x0008[0xC - 0x8];
    /* 0x000C */ J2DPane* unk_0x0C; // text box
    /* 0x0010 */ J2DPane* unk_0x10; // text box
    /* 0x0014 */ u8 unk_0x0014[0x1C - 0x14];
    /* 0x001C */ UnkPane* unk_0x1C[2];
    /* 0x0024 */ u8 unk_0x0024[0x50 - 0x24];
    /* 0x0050 */ u32 mMessageId;
    /* 0x0054 */ u32 mNextMessageId;
    /* 0x0058 */ u8 unk_0x0058[0x84 - 0x58];
    /* 0x0084 */ s16 mTimer;
    /* 0x0086 */ s16 unk_0x86;
    /* 0x0088 */ char mMessage[0x216C - 0x88]; // only the start is known
    /* 0x216C */ u8 mState;
    /* 0x216D */ u8 mNextState;
    /* 0x216E */ u8 unk_0x216E;
    /* 0x216F */ u8 unk_0x216F;
    /* 0x2170 */ u8 mCursor;
    /* 0x2171 */ u8 unk_0x2171;
    /* 0x2172 */ u8 unk_0x2172;
    /* 0x2173 */ u8 mWindowAlpha;
    /* 0x2174 */ u8 mWindowState;
    /* 0x2175 */ u8 unk_0x2175;
    /* 0x2176 */ u8 unk_0x2176;
    /* 0x2177 */ u8 unk_0x2177;
};

extern "C" {
extern UnkSelectWindow* lbl_8053AEC0;
extern const char lbl_805434F8[1]; /* "" */

char* fn_8006D9C0(char* dst, const char* src); /* strcpy */
char* fn_8009F0D0(J2DPane* self);              /* J2DTextBox::getStringPtr */
void fn_8037EB0C(f32* arg0, f32* arg1, f32* arg2, f32* arg3, u8* arg4);
void fn_80382B48(char* dst, u32 messageId, s32 arg2, char* yes, char* no);
BOOL fn_80431A9C(UnkSelectWindow* self, s32 arg1, s32 arg2, u8* arg3);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803D4DB0(UnkClass_803D5090* self) {
    if (self->mNextMessageId != self->mMessageId && self->mNextMessageId != 0) {
        if (self->mWindowState == 0) {
            self->mMessageId = self->mNextMessageId;
            if (self->mMessageId == 0x6B || self->mMessageId == 0x6C || self->mMessageId == 0x6D ||
                self->mMessageId == 0x6E || self->mMessageId == 0x70 || self->mMessageId == 0x71 ||
                self->mMessageId == 0x77 || self->mMessageId == 0x7C) {
                fn_80431A9C(lbl_8053AEC0, self->mMessageId, 0, 0);
                self->mWindowAlpha = 0;
                self->mWindowState = 2;
                if (self->unk_0x216F != 0) {
                    self->unk_0x1C[0]->mMoveTimer = 0;
                    self->unk_0x1C[1]->mMoveTimer = 0;
                    self->unk_0x216F = 2;
                }
                fn_8006D9C0(fn_8009F0D0(self->unk_0x10), lbl_805434F8);
            } else {
                char* yes = fn_8009F0D0(self->mScreen->search('Tyes01'));
                char* no = fn_8009F0D0(self->mScreen->search('Tno01'));

                fn_80382B48(self->mMessage, self->mMessageId, 0, yes, no);
                if (self->mMessageId == 0x6F || self->mMessageId == 0x72 || self->mMessageId == 0x76 ||
                    self->mMessageId == 0x7B || self->mMessageId == 0x7D || self->mMessageId == 0x82 ||
                    self->mMessageId == 0x86 || self->mMessageId == 0x87) {
                    f32 left;
                    f32 top;
                    f32 right;
                    f32 bottom;
                    s32 i;

                    fn_8037EB0C(&left, &right, &top, &bottom, &self->mCursor);
                    if (self->unk_0x216F != 3) {
                        self->unk_0x1C[0]->mMoveTimer = 0;
                        self->unk_0x1C[1]->mMoveTimer = 0;
                        self->unk_0x216F = 1;
                    }
                    /* cut the text at the first full-width space */
                    for (i = 0; yes[i] != '\0'; i++) {
                        if ((u8)yes[i] == 0x81 && (u8)yes[i + 1] == 0x40) {
                            yes[i] = '\0';
                            break;
                        }
                    }
                    fn_8006D9C0(fn_8009F0D0(self->unk_0x10), self->mMessage);
                } else {
                    if (self->unk_0x216F != 0) {
                        self->unk_0x1C[0]->mMoveTimer = 0;
                        self->unk_0x1C[1]->mMoveTimer = 0;
                        self->unk_0x216F = 2;
                    }
                    fn_8006D9C0(fn_8009F0D0(self->unk_0x10), self->mMessage);
                }
            }

            if (self->unk_0x2177 != 0) {
                self->mTimer = 0;
                fn_8006D9C0(fn_8009F0D0(self->unk_0x0C), self->mMessage);
                self->mState = 0;
            } else {
                self->mNextMessageId = self->mMessageId;
                self->unk_0x86 = 0;
                self->mState = 1;
            }
            self->unk_0x0C->setAlpha(255);
            self->unk_0x10->setAlpha(0);
        } else if (self->mWindowState == 1) {
            self->mWindowState = 3;
        }
    }
}
#pragma cplusplus reset
