// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

/* Class, slot and parameter names follow JSystem (inferred) */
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
};

/* A layout pane and its movement (see fn_80402E08). */
class UnkPane;
class UnkSelectWindow;

/* Same object as in text_803E4344.c */
struct UnkStruct_803E4344 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ J2DPane* mScreen;
    /* 0x008 */ u8 unk_0x008[0x78 - 0x8];
    /* 0x078 */ UnkPane* unk_0x078;
    /* 0x07C */ u8 unk_0x07C[0xF0 - 0x7C];
    /* 0x0F0 */ f32 unk_0x0F0; // 'Pmadbb07': x
    /* 0x0F4 */ f32 unk_0x0F4; // y
    /* 0x0F8 */ f32 unk_0x0F8; // y offset
    /* 0x0FC */ f32 unk_0x0FC; // y offset of the pane 0x78
    /* 0x100 */ f32 unk_0x100[4]; // 'Pnopb04', 'Pnopb08', 'Pnopb12', 'Pnopb16': x
    /* 0x110 */ f32 unk_0x110[4]; // y
    /* 0x120 */ f32 unk_0x120[4]; // x offset
    /* 0x130 */ f32 unk_0x130; // 'Ndata02': x
    /* 0x134 */ f32 unk_0x134; // y
    /* 0x138 */ f32 unk_0x138; // x offset
    /* 0x13C */ f32 unk_0x13C; // 'Ndata05': x
    /* 0x140 */ f32 unk_0x140; // y
    /* 0x144 */ f32 unk_0x144; // 'Ndata07': x
    /* 0x148 */ f32 unk_0x148; // y
    /* 0x14C */ f32 unk_0x14C; // x offset of 'Ndata05' and 'Ndata07'
    /* 0x150 */ u8 unk_0x150[0x1BC - 0x150];
    /* 0x1BC */ s32 unk_0x1BC; // how many of the ports 1 to 3 passed fn_8030A308
    /* 0x1C0 */ u8 unk_0x1C0[0x1D4 - 0x1C0];
    /* 0x1D4 */ s32 mState;
    /* 0x1D8 */ s32 mPrevState;
    /* 0x1DC */ u8 unk_0x1DC[0x1E0 - 0x1DC];
    /* 0x1E0 */ s32 unk_0x1E0;
    /* 0x1E4 */ u8 unk_0x1E4[0x220 - 0x1E4];
    /* 0x220 */ s32 unk_0x220;
    /* 0x224 */ u8 unk_0x224[0x254 - 0x224];
    /* 0x254 */ s16 unk_0x254;
    /* 0x256 */ u8 unk_0x256[0x360 - 0x256];
    /* 0x360 */ s32 unk_0x360;
};

extern "C" {
extern void* lbl_8053AD30;
extern UnkSelectWindow* lbl_8053AEC0;
extern const f32 lbl_80543664;
extern const f32 lbl_8054368C;
extern const f32 lbl_805436A8;
extern const f32 lbl_805436AC;
extern const f32 lbl_805436B0;

u8 fn_8030A308(void* arg0, s32 arg1);
u8 fn_8030A388(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);
void fn_803E3564(UnkStruct_803E4344* self);
void fn_80402E08(UnkPane* self, f32 x, f32 y);
void fn_804310CC(UnkSelectWindow* self);
void fn_803EDBF0(UnkStruct_803E4344* self, u8 arg1);
}

/* fn_803E4344, inlined here */
static inline void resetPanes(UnkStruct_803E4344* self) {
    self->unk_0x0F8 = lbl_805436A8;
    self->mScreen->search('Pmadbb07')->move(self->unk_0x0F0, self->unk_0x0F4 + self->unk_0x0F8);

    self->unk_0x0FC = lbl_8054368C;
    fn_80402E08(self->unk_0x078, lbl_80543664, self->unk_0x0FC);

    self->unk_0x120[0] = lbl_805436AC;
    self->mScreen->search('Pnopb04')->move(self->unk_0x100[0] + self->unk_0x120[0], self->unk_0x110[0]);
    self->unk_0x120[1] = lbl_805436AC;
    self->mScreen->search('Pnopb08')->move(self->unk_0x100[1] + self->unk_0x120[1], self->unk_0x110[1]);
    self->unk_0x120[2] = lbl_805436AC;
    self->mScreen->search('Pnopb12')->move(self->unk_0x100[2] + self->unk_0x120[2], self->unk_0x110[2]);
    self->unk_0x120[3] = lbl_805436AC;
    self->mScreen->search('Pnopb16')->move(self->unk_0x100[3] + self->unk_0x120[3], self->unk_0x110[3]);

    self->unk_0x138 = lbl_805436B0;
    self->mScreen->search('Ndata02')->move(self->unk_0x130 + self->unk_0x138, self->unk_0x134);

    self->unk_0x14C = lbl_805436B0;
    self->mScreen->search('Ndata05')->move(self->unk_0x13C + self->unk_0x14C, self->unk_0x140);
    self->mScreen->search('Ndata07')->move(self->unk_0x144 + self->unk_0x14C, self->unk_0x148);

    self->unk_0x220 = 0;
    self->unk_0x1E0 = 0;
    self->unk_0x254 = 0;
    self->mPrevState = self->mState;
    self->mState = 2;
}

void fn_803EDBF0(UnkStruct_803E4344* self, u8 arg1) {
    fn_804310CC(lbl_8053AEC0);

    switch (arg1) {
    case 1:
        self->mState = 10;
        fn_803E3564(self);
        break;
    case 2:
        self->mState = 9;
        fn_803E3564(self);
        break;
    default:
        if (fn_8030A388(lbl_8053AD30, fn_8030AAF4(0))) {
            self->unk_0x1BC = 0;
        } else if (fn_8030A308(lbl_8053AD30, fn_8030AAF4(0))) {
            self->unk_0x1BC = 0;
            for (s32 i = 1; i < 4; i++) {
                if (!fn_8030A308(lbl_8053AD30, fn_8030AAF4(i))) {
                    break;
                }
                self->unk_0x1BC++;
            }
        }
        self->mState = 2;
        resetPanes(self);
        break;
    }

    self->unk_0x360 = 4;
}
