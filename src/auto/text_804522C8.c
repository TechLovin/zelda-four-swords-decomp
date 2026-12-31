// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_804316EC UnkStruct_804316EC;

/* JUtility::TColor */
typedef struct JUTColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} JUTColor;

typedef struct J2DWindow J2DWindow;

typedef struct UnkStruct_804522C8 {
    /* 0x00 */ u8 unk_0x00[0xFA];
    /* 0xFA */ s16 unk_0xFA;
} UnkStruct_804522C8;

typedef struct UnkStruct_80453848 {
    /* 0x00 */ u8 unk_0x00[0xD0];
    /* 0xD0 */ s32 unk_0xD0;
    /* 0xD4 */ u8 unk_0xD4[0xDC - 0xD4];
    /* 0xDC */ s32 unk_0xDC;
    /* 0xE0 */ u8 unk_0xE0[0xF4 - 0xE0];
    /* 0xF4 */ u32 unk_0xF4;
} UnkStruct_80453848;

extern UnkStruct_804316EC* lbl_8053AEC0;

void fn_804316EC(UnkStruct_804316EC*);
/* J2DWindow::setContentsColor */
void fn_800A0CE4(J2DWindow* self, JUTColor color0, JUTColor color1, JUTColor color2, JUTColor color3);

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 unk_0x10;
} UnkStruct_8053AB10;
typedef struct UnkStruct_80440EE8 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
} UnkStruct_80440EE8;

typedef struct UnkStruct_803B7B90 {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
    /* 0xC */ s32 unk_0xC;
} UnkStruct_803B7B90;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;


extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543DFC;
void fn_8013B490(UnkStruct_8053AB10*);
void fn_8009D340(s32, s32, f32, f32);
void fn_804522C8(UnkStruct_804522C8* self) {
    if (self->unk_0xFA == 7 || self->unk_0xFA == 8 || self->unk_0xFA == 9) {
        fn_804316EC(lbl_8053AEC0);
    }
}

void fn_80452308(UnkStruct_80440EE8* arg0) {
    fn_8013B490(lbl_8053AB10);
    fn_8009D340(arg0->unk_0x04, lbl_8053AB10->unk_0x10, lbl_80543DFC, lbl_80543DFC);
}

void fn_80453830(UnkStruct_803B7B90* self) {
    self->unk_0x0 = -1;
    self->unk_0x4 = -1;
    self->unk_0x8 = -1;
    self->unk_0xC = -1;
}

BOOL fn_80453848(UnkStruct_80453848* self) {
    BOOL result = FALSE;

    if ((self->unk_0xF4 & 8) && self->unk_0xD0 + self->unk_0xDC == 0) {
        result = TRUE;
    }
    return result;
}

void fn_80453874(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_80453884(J2DWindow* window, JUTColor* colors) {
    fn_800A0CE4(window, colors[0], colors[1], colors[2], colors[3]);
}

