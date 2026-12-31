// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct J2DPane J2DPane;

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPane {
    /* 0x00 */ u8 unk_0x00[0x04];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x18 - 0x08];
    /* 0x18 */ f32 mWidth;
    /* 0x1C */ u8 unk_0x1C[0x22 - 0x1C];
    /* 0x22 */ s16 unk_0x22;
} UnkPane;

typedef struct UnkStruct_80403F50 {
    /* 0x000 */ u8 unk_0x000[0x240];
    /* 0x240 */ UnkPane* mPanes[12];
    /* 0x270 */ UnkPane* mTextPanes[2];
    /* 0x278 */ u8 unk_0x278[0x390 - 0x278];
    /* 0x390 */ s32 mMessageId;
    /* 0x394 */ u8 unk_0x394[0x5DC - 0x394];
    /* 0x5DC */ char mText[0x659 - 0x5DC];
    /* 0x659 */ u8 unk_0x659; /* state */
    /* 0x65A */ u8 unk_0x65A;
} UnkStruct_80403F50;

extern const f32 lbl_80543898; /* 0.0f */
extern const f32 lbl_805438B8;
extern const f32 lbl_805438BC;

char* fn_8006D9C0(char* dst, const char* src); /* strcpy */
char* fn_8009F0D0(J2DPane* textBox);
/* Writes the message to dst, padding its lines to width; returns the line count. */
s32 fn_803837A4(char* dst, s32 messageId, s32 player, s32 number, f32 width, f32 charWidth);
void fn_80402E08(UnkPane* self, f32 x, f32 y);

static inline void setPanesText(UnkStruct_80403F50* self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        fn_8006D9C0(fn_8009F0D0(self->mTextPanes[i]->mPane), self->mText);
    }
}

static inline void movePanes(UnkStruct_80403F50* self, f32 x, f32 y) {
    s32 i;

    for (i = 0; i < 12; i++) {
        fn_80402E08(self->mPanes[i], x, y);
    }
}

void fn_80403F50(UnkStruct_80403F50* self) {
    s32 i;

    if (self->unk_0x65A) {
        self->mPanes[0]->unk_0x22 = 0;
        self->mPanes[1]->unk_0x22 = 0;
        self->mPanes[2]->unk_0x22 = 0;
        self->mPanes[3]->unk_0x22 = 0;
        self->mPanes[4]->unk_0x22 = 0;
        self->mPanes[5]->unk_0x22 = 0;
        self->mPanes[6]->unk_0x22 = 0;
        self->mPanes[7]->unk_0x22 = 0;
        self->mPanes[8]->unk_0x22 = 0;
        self->mPanes[9]->unk_0x22 = 0;
        self->mPanes[10]->unk_0x22 = 0;
        self->mPanes[11]->unk_0x22 = 0;

        fn_803837A4(self->mText, self->mMessageId, 0, 0, self->mTextPanes[0]->mWidth, lbl_805438BC);

        for (i = 0; i < 2; i++) {
            fn_8006D9C0(fn_8009F0D0(self->mTextPanes[i]->mPane), self->mText);
        }

        for (i = 0; i < 12; i++) {
            fn_80402E08(self->mPanes[i], lbl_80543898, lbl_805438B8);
        }

        self->unk_0x659 = 1;
    }
}
