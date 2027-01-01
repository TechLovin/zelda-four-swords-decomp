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

/* Same object as in text_803F3324.c */
struct UnkStruct_803F3324 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ J2DPane* mScreen;
    /* 0x008 */ u8 unk_0x008[0x74 - 0x8];
    /* 0x074 */ UnkPane* unk_0x074;
    /* 0x078 */ u8 unk_0x078[0x108 - 0x78];
    /* 0x108 */ f32 unk_0x108; // 'Pmbabb07': x
    /* 0x10C */ f32 unk_0x10C; // y
    /* 0x110 */ f32 unk_0x110; // y offset
    /* 0x114 */ f32 unk_0x114; // y offset of the pane 0x74
    /* 0x118 */ f32 unk_0x118[3]; // 'Pnopb08', 'Pnopb12', 'Pnopb16': x
    /* 0x124 */ f32 unk_0x124[3]; // y
    /* 0x130 */ f32 unk_0x130[3]; // x offset
    /* 0x13C */ f32 unk_0x13C; // 'Ndata02': x
    /* 0x140 */ f32 unk_0x140; // y
    /* 0x144 */ f32 unk_0x144; // x offset
    /* 0x148 */ f32 unk_0x148; // 'Ndata05': x
    /* 0x14C */ f32 unk_0x14C; // y
    /* 0x150 */ f32 unk_0x150; // 'Ndata07': x
    /* 0x154 */ f32 unk_0x154; // y
    /* 0x158 */ f32 unk_0x158; // x offset of 'Ndata05' and 'Ndata07'
    /* 0x15C */ u8 unk_0x15C[0x1AC - 0x15C];
    /* 0x1AC */ s32 unk_0x1AC; // how many of the ports 2 and 3 passed fn_8030A308
    /* 0x1B0 */ u8 unk_0x1B0[0x1C4 - 0x1B0];
    /* 0x1C4 */ s32 mState;
    /* 0x1C8 */ s32 mPrevState;
    /* 0x1CC */ u8 unk_0x1CC[0x1D0 - 0x1CC];
    /* 0x1D0 */ s32 unk_0x1D0;
    /* 0x1D4 */ u8 unk_0x1D4[0x210 - 0x1D4];
    /* 0x210 */ s32 unk_0x210;
    /* 0x214 */ u8 unk_0x214[0x240 - 0x214];
    /* 0x240 */ s16 unk_0x240;
    /* 0x242 */ u8 unk_0x242[0x350 - 0x242];
    /* 0x350 */ s32 unk_0x350;
};

extern "C" {
extern void* lbl_8053AD30;
extern UnkSelectWindow* lbl_8053AEC0;
extern const f32 lbl_8054372C;
extern const f32 lbl_80543768;
extern const f32 lbl_80543770;
extern const f32 lbl_80543774;
extern const f32 lbl_80543778;

u8 fn_8030A308(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);
void fn_803F267C(UnkStruct_803F3324* self);
void fn_80402E08(UnkPane* self, f32 x, f32 y);
void fn_804310CC(UnkSelectWindow* self);
void fn_803FC5E4(UnkStruct_803F3324* self, u8 arg1);
}

/* fn_803F3324, inlined here */
static inline void resetPanes(UnkStruct_803F3324* self) {
    self->unk_0x110 = lbl_80543770;
    self->mScreen->search('Pmbabb07')->move(self->unk_0x108, self->unk_0x10C + self->unk_0x110);

    self->unk_0x114 = lbl_80543768;
    fn_80402E08(self->unk_0x074, lbl_8054372C, self->unk_0x114);

    self->unk_0x130[0] = lbl_80543774;
    self->mScreen->search('Pnopb08')->move(self->unk_0x118[0] + self->unk_0x130[0], self->unk_0x124[0]);
    self->unk_0x130[1] = lbl_80543774;
    self->mScreen->search('Pnopb12')->move(self->unk_0x118[1] + self->unk_0x130[1], self->unk_0x124[1]);
    self->unk_0x130[2] = lbl_80543774;
    self->mScreen->search('Pnopb16')->move(self->unk_0x118[2] + self->unk_0x130[2], self->unk_0x124[2]);

    self->unk_0x144 = lbl_80543778;
    self->mScreen->search('Ndata02')->move(self->unk_0x13C + self->unk_0x144, self->unk_0x140);

    self->unk_0x158 = lbl_80543778;
    self->mScreen->search('Ndata05')->move(self->unk_0x148 + self->unk_0x158, self->unk_0x14C);
    self->mScreen->search('Ndata07')->move(self->unk_0x150 + self->unk_0x158, self->unk_0x154);

    self->unk_0x210 = 0;
    self->unk_0x1D0 = 0;
    self->unk_0x240 = 0;
    self->mPrevState = self->mState;
    self->mState = 0;
}

void fn_803FC5E4(UnkStruct_803F3324* self, u8 arg1) {
    fn_804310CC(lbl_8053AEC0);

    if (arg1) {
        self->mState = 7;
        fn_803F267C(self);
    } else {
        if (fn_8030A308(lbl_8053AD30, fn_8030AAF4(0)) && fn_8030A308(lbl_8053AD30, fn_8030AAF4(1))) {
            self->unk_0x1AC = 0;
            for (s32 i = 2; i < 4; i++) {
                if (!fn_8030A308(lbl_8053AD30, fn_8030AAF4(i))) {
                    break;
                }
                self->unk_0x1AC++;
            }
        }
        self->mState = 0;
        resetPanes(self);
    }

    self->unk_0x350 = 4;
}
