/* Functions from 0x80142224 to 0x80142400, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_80142224 {
    /* 0x000 */ u8 unk_0x0[0x60];
    /* 0x060 */ f32 unk_0x60[4];
    /* 0x070 */ f32 unk_0x70[4];
    /* 0x080 */ f32 unk_0x80[4];
    /* 0x090 */ u32 mParam;
    /* 0x094 */ u16 mType;
    /* 0x096 */ u8 unk_0x96[0xB0 - 0x96];
    /* 0x0B0 */ u32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0xB8 - 0xB4];
    /* 0x0B8 */ s32 unk_0xB8;
    /* 0x0BC */ s32 unk_0xBC;
    /* 0x0C0 */ s32 unk_0xC0;
    /* 0x0C4 */ u8 unk_0xC4[0x196 - 0xC4];
    /* 0x196 */ u8 unk_0x196;
    /* 0x197 */ u8 unk_0x197[0x1A8 - 0x197];
    /* 0x1A8 */ u8 unk_0x1A8;
    /* 0x1A9 */ u8 unk_0x1A9[0x2F8 - 0x1A9];
    /* 0x2F8 */ s32 unk_0x2F8;
    /* 0x2FC */ u8 unk_0x2FC[0x300 - 0x2FC];
    /* 0x300 */ s32 unk_0x300;
    /* 0x304 */ s32 unk_0x304;
    /* 0x308 */ s32 unk_0x308;
    /* 0x30C */ s32 unk_0x30C;
    /* 0x310 */ s32 unk_0x310;
    /* 0x314 */ s32 unk_0x314;
    /* 0x318 */ s32 unk_0x318;
    /* 0x31C */ s32 unk_0x31C;
} UnkActor_80142224;

extern const f32 lbl_8053CEB8;
extern const f32 lbl_8053CEF8;
extern const f32 lbl_8053CEFC;
extern const f32 lbl_8053CF00;
extern const f32 lbl_8053CF04;
extern const f32 lbl_8053CF08;
extern const f32 lbl_8053CF0C;
extern const f32 lbl_8053CF10;
extern const f32 lbl_8053CF14;
extern const f32 lbl_8053CF18;
extern const f32 lbl_8053CF1C;
extern const f32 lbl_8053CF20;

void fn_80142224(UnkActor_80142224* self) {
    self->unk_0x60[0] = lbl_8053CEF8;
    self->unk_0x60[1] = lbl_8053CEF8;
    self->unk_0x60[2] = lbl_8053CEFC;
    self->unk_0x60[3] = lbl_8053CEFC;
    self->unk_0x70[0] = lbl_8053CF00;
    self->unk_0x70[1] = lbl_8053CF04;
    self->unk_0x70[2] = lbl_8053CF08;
    self->unk_0x70[3] = lbl_8053CF08;
    self->unk_0x80[0] = lbl_8053CEF8;
    self->unk_0x80[1] = lbl_8053CEF8;
    self->unk_0x80[2] = lbl_8053CEFC;
    self->unk_0x80[3] = lbl_8053CEFC;
    self->unk_0x300 = 0;
    self->unk_0x30C = 0;
    self->unk_0xB0 = 0x0A040004;
    self->unk_0x310 = -1;
    self->unk_0x314 = -1;
    self->unk_0x31C = (self->mParam >> 4) & 1;
    if (self->unk_0x31C != 0) {
        self->unk_0x60[0] = lbl_8053CF00;
        self->unk_0x60[1] = lbl_8053CF00;
        self->unk_0x60[2] = lbl_8053CF08;
        self->unk_0x60[3] = lbl_8053CF08;
        self->unk_0xC0 = 3;
    }
    self->mType = self->mParam & 0xF;
    self->unk_0x308 = (self->mParam >> 8) & 0xFF;
    self->unk_0x318 = 1;
    self->unk_0x304 = 0;
    self->unk_0xBC = 3;
    if (self->mType == 3 || self->mType == 4 || self->mType == 5 || self->mType == 7) {
        self->unk_0xC0 = 3;
        self->unk_0x60[0] = lbl_8053CF0C;
        self->unk_0x60[1] = lbl_8053CF10;
        self->unk_0x60[2] = lbl_8053CF14;
        self->unk_0x60[3] = lbl_8053CF18;
        self->unk_0x80[0] = lbl_8053CF0C;
        self->unk_0x80[1] = lbl_8053CF10;
        self->unk_0x80[2] = lbl_8053CF14;
        self->unk_0x80[3] = lbl_8053CF18;
        self->unk_0x70[0] = lbl_8053CF04;
        self->unk_0x70[1] = lbl_8053CF1C;
        self->unk_0x70[2] = lbl_8053CF20;
        self->unk_0x70[3] = lbl_8053CEB8;
    }
    self->unk_0x2F8 = 3;
    switch (self->mType) {
    case 1:
    case 4:
    case 6:
    case 7:
        self->unk_0x196 = 1;
        self->unk_0x1A8 = 0;
        break;
    case 5:
        self->unk_0x196 = 1;
        self->unk_0x1A8 = 0;
        self->unk_0xB8 = 1;
        self->unk_0x318 = 0;
        self->unk_0x2F8 = 4;
        break;
    case 3:
        self->unk_0x196 = 1;
    case 2:
    default:
        self->unk_0xB8 = 1;
        self->unk_0x2F8 = 0;
        break;
    }
}
