// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkBox2f {
    /* 0x00 */ f32 x1;
    /* 0x04 */ f32 y1;
    /* 0x08 */ f32 x2;
    /* 0x0C */ f32 y2;
} UnkBox2f;

typedef struct J2DPane J2DPane;
typedef struct J2DScreen J2DScreen;
typedef struct J2DGrafContext J2DGrafContext;

/* Same object as in text_80402E08.c and text_80402E70.c */
typedef struct UnkPane {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ f32 mX;
    /* 0x0C */ f32 mY;
} UnkPane; /* only the start is known */

typedef struct UnkStruct_80432638 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ J2DScreen* mScreen;
    /* 0x10 */ u8 unk_0x10[0x18 - 0x10];
    /* 0x18 */ UnkPane* unk_0x18;
    /* 0x1C */ u8 unk_0x1C[0x3C - 0x1C];
    /* 0x3C */ UnkPane* unk_0x3C;
    /* 0x40 */ u8 unk_0x40[0xAC - 0x40];
    /* 0xAC */ u8 unk_0xAC;
} UnkStruct_80432638;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ J2DGrafContext* mGrafContext;
} UnkStruct_8053AB10;

typedef struct UnkStruct_8050DB0C {
    /* 0x000 */ u8 unk_0x000[0x23E];
    /* 0x23E */ s16 unk_0x23E;
    /* 0x240 */ s16 unk_0x240;
} UnkStruct_8050DB0C; /* only the start is known */

extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_8050DB0C lbl_8050DB0C;
extern const f32 lbl_80543BA8; /* 0.0f */

UnkBox2f* fn_80095FB4(J2DPane* pane);
void fn_8009D340(J2DScreen* screen, f32 x, f32 y, const J2DGrafContext* grafContext); /* J2DScreen::draw (inferred) */
void fn_8013B490(UnkStruct_8053AB10*);
void fn_80402E08(UnkPane* self, f32 x, f32 y);

void fn_80432638(UnkStruct_80432638* self) {
    if (self->unk_0xAC) {
        f32 x1 = fn_80095FB4(self->unk_0x18->mPane)->x1;
        f32 x = self->unk_0x18->mX;
        f32 y1 = fn_80095FB4(self->unk_0x18->mPane)->y1;
        f32 y = self->unk_0x18->mY;
        f32 dx;
        f32 dy;

        fn_8013B490(lbl_8053AB10);
        dx = x1 - x;
        dy = y1 - y;
        fn_80402E08(self->unk_0x3C, dx + lbl_8050DB0C.unk_0x23E, dy + lbl_8050DB0C.unk_0x240);
        fn_8009D340(self->mScreen, lbl_80543BA8, lbl_80543BA8, lbl_8053AB10->mGrafContext);
    }
}
