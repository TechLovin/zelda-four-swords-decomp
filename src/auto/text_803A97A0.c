// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class J2DScreen;
class J2DGrafContext;

class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
};

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ J2DGrafContext* unk_0x10;
} UnkStruct_8053AB10;

typedef struct UnkStruct_803A97A0 {
    /* 0x000 */ u8 unk_0x000[0x1C];
    /* 0x01C */ J2DScreen* mScreen;
    /* 0x020 */ u8 unk_0x020[0x16C - 0x20];
    /* 0x16C */ J2DPane* unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x4C0 - 0x170];
    /* 0x4C0 */ u8 unk_0x4C0;
    /* 0x4C1 */ u8 unk_0x4C1;
    /* 0x4C2 */ u8 unk_0x4C2;
} UnkStruct_803A97A0;

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_805433C8; /* 0.0f */

void fn_8013B490(UnkStruct_8053AB10* self);
void fn_8009D340(J2DScreen* self, f32 x, f32 y, const J2DGrafContext* grafContext);
}

extern "C" void fn_803A97A0(UnkStruct_803A97A0* self) {
    fn_8013B490(lbl_8053AB10);
    if (self->unk_0x4C0 >= 2) {
        self->unk_0x16C->setAlpha(255 - self->unk_0x4C2);
    } else {
        self->unk_0x16C->setAlpha(0);
    }
    fn_8009D340(self->mScreen, lbl_805433C8, lbl_805433C8, lbl_8053AB10->unk_0x10);
}
