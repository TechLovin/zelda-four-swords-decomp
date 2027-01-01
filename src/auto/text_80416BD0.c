// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);

    void hide() { mVisible = FALSE; }

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x04];
    /* 0xB0 */ u8 mVisible;
};

/* A layout pane and its movement (see fn_80402E08). */
struct UnkPaneAnm {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x22 - 0x8];
    /* 0x22 */ s16 unk_0x22;
};

class UnkStruct_8042EB24;

struct UnkStruct_80416BD0 {
    /* 0x000 */ u8 unk_0x000[0x1C];
    /* 0x01C */ s32 unk_0x01C;
    /* 0x020 */ s32 unk_0x020;
    /* 0x024 */ J2DPane* mScreen;
    /* 0x028 */ UnkPaneAnm* unk_0x028[3];
    /* 0x034 */ UnkPaneAnm* unk_0x034;
    /* 0x038 */ UnkPaneAnm* unk_0x038;
    /* 0x03C */ UnkPaneAnm* unk_0x03C[10];
    /* 0x064 */ u8 unk_0x064[0x6C - 0x64];
    /* 0x06C */ UnkPaneAnm* unk_0x06C[10];
    /* 0x094 */ u8 unk_0x094[0x9C - 0x94];
    /* 0x09C */ UnkPaneAnm* unk_0x09C;
    /* 0x0A0 */ UnkPaneAnm* unk_0x0A0;
    /* 0x0A4 */ u8 unk_0x0A4[0xE0 - 0xA4];
    /* 0x0E0 */ s32 unk_0x0E0;
    /* 0x0E4 */ u8 unk_0x0E4[0x102 - 0xE4];
    /* 0x102 */ s16 unk_0x102;
    /* 0x104 */ u8 unk_0x104[0x109 - 0x104];
    /* 0x109 */ u8 unk_0x109;
    /* 0x10A */ u8 unk_0x10A;
    /* 0x10B */ u8 unk_0x10B[0x123 - 0x10B];
    /* 0x123 */ u8 unk_0x123[11]; // alpha of the panes
    /* 0x12E */ u8 unk_0x12E[11];
    /* 0x139 */ u8 unk_0x139[9];
    /* 0x142 */ u8 unk_0x142[6];
    /* 0x148 */ u8 unk_0x148[10];
};

extern "C" {
// Pane tags
extern const u64 lbl_8048CD50[11] = {
    'Pbsb01', 'Pbsb02', 'Pbsb03', 'Pbsb04', 'Pbsb05', 'Pbsb06',
    'Pbsb07', 'Pbsb08', 'Pbsb09', 'Pbsbk01', 'Pbsbk02',
};
extern const u64 lbl_8048CDA8[11] = {
    'Tsn01', 'Tsn02', 'Psnb01', 'Psnbk01', 'Psnb02', 'Psnbk02',
    'Psnb03', 'Psnb04', 'Psnb05', 'Psnbk03', 'Psnbk04',
};
extern const u64 lbl_8048CE00[9] = {
    'Pss01', 'Pss02', 'Pssb01', 'Pssb02', 'Pssb03', 'Pssb04', 'Pssbk01', 'Pssbk02', 'Pssbk03',
};
extern const u64 lbl_8048CE48[6] = {
    'Tom01', 'Tom02', 'Pomb01', 'Pomb02', 'Pomb03', 'Pomb04',
};
extern const u64 lbl_8048CE78[10][10] = {
    { 'Pbsq01', 'Pbsqb01', 'Pbs01', 'Pbs01b01', 'Pbs01b02', 'Pbs01b03', 'Pbs01b04', 'Pbs01b05', 'Pbs01b06', 'Pbs01b07' },
    { 'Pbsq02', 'Pbsqb02', 'Pbs02', 'Pbs02b01', 'Pbs02b02', 'Pbs02b03', 'Pbs02b04', 'Pbs02b05', 'Pbs02b06', 'Pbs02b07' },
    { 'Pbsq03', 'Pbsqb03', 'Pbs03', 'Pbs03b01', 'Pbs03b02', 'Pbs03b03', 'Pbs03b04', 'Pbs03b05', 'Pbs03b06', 'Pbs03b07' },
    { 'Pbsq04', 'Pbsqb04', 'Pbs04', 'Pbs04b01', 'Pbs04b02', 'Pbs04b03', 'Pbs04b04', 'Pbs04b05', 'Pbs04b06', 'Pbs04b07' },
    { 'Pbsq05', 'Pbsqb05', 'Pbs05', 'Pbs05b01', 'Pbs05b02', 'Pbs05b03', 'Pbs05b04', 'Pbs05b05', 'Pbs05b06', 'Pbs05b07' },
    { 'Pbsq06', 'Pbsqb06', 'Pbs06', 'Pbs06b01', 'Pbs06b02', 'Pbs06b03', 'Pbs06b04', 'Pbs06b05', 'Pbs06b06', 'Pbs06b07' },
    { 'Pbsq07', 'Pbsqb07', 'Pbs07', 'Pbs07b01', 'Pbs07b02', 'Pbs07b03', 'Pbs07b04', 'Pbs07b05', 'Pbs07b06', 'Pbs07b07' },
    { 'Pbsq08', 'Pbsqb08', 'Pbs08', 'Pbs08b01', 'Pbs08b02', 'Pbs08b03', 'Pbs08b04', 'Pbs08b05', 'Pbs08b06', 'Pbs08b07' },
    { 'Pbsq09', 'Pbsqb09', 'Pbs09', 'Pbs09b01', 'Pbs09b02', 'Pbs09b03', 'Pbs09b04', 'Pbs09b05', 'Pbs09b06', 'Pbs09b07' },
    { 'Pbsq10', 'Pbsqb10', 'Pbs10', 'Pbs10b01', 'Pbs10b02', 'Pbs10b03', 'Pbs10b04', 'Pbs10b05', 'Pbs10b06', 'Pbs10b07' },
};

extern UnkStruct_8042EB24* lbl_8053AEC4;
extern const f32 lbl_805439C8; /* 300.0f */
extern const f32 lbl_805439CC; /* 0.0f */
extern const f32 lbl_805439D4; /* -100.0f */
extern const f32 lbl_805439DC; /* -200.0f */

void fn_80402E08(UnkPaneAnm* self, f32 x, f32 y);
void fn_8042EB24(UnkStruct_8042EB24* self);
}

/* Scale the alpha of one group of panes (names inferred) */
static inline void fadePanes0(UnkStruct_80416BD0* self, f32 rate) {
    for (s32 i = 0; i < 11; i++) {
        self->mScreen->search(lbl_8048CD50[i])->setAlpha(self->unk_0x123[i] * rate);
    }
}

static inline void fadePanes1(UnkStruct_80416BD0* self, f32 rate) {
    for (s32 i = 0; i < 11; i++) {
        self->mScreen->search(lbl_8048CDA8[i])->setAlpha(self->unk_0x12E[i] * rate);
    }
}

static inline void fadePanes2(UnkStruct_80416BD0* self, f32 rate) {
    for (s32 i = 0; i < 9; i++) {
        self->mScreen->search(lbl_8048CE00[i])->setAlpha(self->unk_0x139[i] * rate);
    }
}

static inline void fadePanes3(UnkStruct_80416BD0* self, f32 rate) {
    for (s32 i = 0; i < 6; i++) {
        self->mScreen->search(lbl_8048CE48[i])->setAlpha(self->unk_0x142[i] * rate);
    }
}

static inline void fadePanes4(UnkStruct_80416BD0* self, s32 group, f32 rate) {
    for (s32 i = 0; i < 10; i++) {
        if (lbl_8048CE78[group][i] != 0) {
            self->mScreen->search(lbl_8048CE78[group][i])->setAlpha(self->unk_0x148[i] * rate);
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80416BD0(UnkStruct_80416BD0* self) {
    fn_8042EB24(lbl_8053AEC4);

    self->unk_0x01C = -1;
    self->unk_0x020 = 5;
    self->unk_0x109 = 0;
    self->unk_0x10A = 0;
    self->unk_0x102 = 0;

    fadePanes0(self, lbl_805439CC);
    fadePanes1(self, lbl_805439CC);
    fadePanes2(self, lbl_805439CC);
    fadePanes3(self, lbl_805439CC);
    for (s32 i = 0; i < 10; i++) {
        fadePanes4(self, i, lbl_805439CC);
    }

    for (s32 i = 0; i < 3; i++) {
        fn_80402E08(self->unk_0x028[i], lbl_805439CC, lbl_805439C8);
        self->unk_0x028[i]->unk_0x22 = 0;
    }
    fn_80402E08(self->unk_0x034, lbl_805439CC, lbl_805439D4);
    self->unk_0x034->unk_0x22 = 0;
    fn_80402E08(self->unk_0x038, lbl_805439CC, lbl_805439DC);
    self->unk_0x038->unk_0x22 = 0;
    for (s32 i = 0; i < 10; i++) {
        fn_80402E08(self->unk_0x03C[i], lbl_805439CC, lbl_805439C8);
        self->unk_0x03C[i]->unk_0x22 = 0;
        fn_80402E08(self->unk_0x06C[i], lbl_805439CC, lbl_805439C8);
        self->unk_0x06C[i]->unk_0x22 = 0;
    }
    fn_80402E08(self->unk_0x09C, lbl_805439CC, lbl_805439C8);
    self->unk_0x09C->unk_0x22 = 0;
    fn_80402E08(self->unk_0x0A0, lbl_805439CC, lbl_805439DC);
    self->unk_0x0A0->unk_0x22 = 0;

    self->mScreen->search('Pscur01')->hide();
    self->mScreen->search('Pscur02')->hide();
    self->mScreen->search('Pscur03')->hide();
    self->mScreen->search('Pocur01')->setAlpha(0);
    self->mScreen->search('Pocur02')->setAlpha(0);
    self->unk_0x0E0 = 6;
}
#pragma cplusplus reset
