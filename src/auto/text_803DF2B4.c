// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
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

/* A layout pane and its movement (see fn_80402940 and fn_80402B10). */
class UnkPaneMove;

class UnkClass_80440C6C;

struct UnkStruct_803DF2B4 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mScreen;
    /* 0x08 */ u8 unk_0x08[0x30 - 0x8];
    /* 0x30 */ UnkPaneMove* unk_0x30;
    /* 0x34 */ UnkPaneMove* unk_0x34[4];
    /* 0x44 */ UnkPaneMove* unk_0x44[4];
    /* 0x54 */ u8 unk_0x54[0x5C - 0x54];
    /* 0x5C */ UnkPaneMove* unk_0x5C;
    /* 0x60 */ u8 unk_0x60[0x84 - 0x60];
    /* 0x84 */ s32 unk_0x84;
    /* 0x88 */ u8 unk_0x88[0x8C - 0x88];
    /* 0x8C */ s32 unk_0x8C;
    /* 0x90 */ s32 unk_0x90;
    /* 0x94 */ u8 unk_0x94[0x9C - 0x94];
    /* 0x9C */ s16 mTimer;
    /* 0x9E */ u8 unk_0x9E[0xD5 - 0x9E];
    /* 0xD5 */ u8 unk_0xD5[6]; // alpha of the panes
    /* 0xDB */ u8 unk_0xDB[17];
    /* 0xEC */ u8 unk_0xEC[20];
};

extern "C" {
// Pane tags (the borders between the tables this file doesn't use are guesses)
extern const u64 lbl_804774C8[16] = {
    'Pmov01', 'Pexbk02', 'Pexbk01', 'Pexb07', 'Pexb06', 'Pexb05', 'Pexb04', 'Pexb03',
    'Pexb02', 'Pexb01',  'Pmf06',   'Pmf05',  'Pmf04',  'Pmf03',  'Pmf02',  'Pmf01',
};
extern const u64 lbl_80477548[8] = {
    'Wgbco01', 'Pogb02', 'Pogb01', 'Tagb02', 'Tagb01', 'Wnop01', 'Tnop02', 'Tnop01',
};
extern const u64 lbl_80477588[26] = {
    'Pexpb09', 'Pexpb08', 'Pexpb07', 'Pexpb06', 'Pexpb05', 'Pexpb04', 'Pexpb03', 'Pexpb02', 'Pexpb01',
    'Texp01',  'Wnop02',  'Pcon04',  'Pcon03',  'Pgba04',  'Pgba03',  'Psls04',  'Psls03',  'Tnop04',
    'Tnop03',  'Wgbco02', 'Pogb03',  'Pogb04',  'Tagb03',  'Tagb04',  'Tnop05',  'Tnop06',
};
extern const u64 lbl_80477658[6] = {
    'Pmopb04', 'Pmopb03', 'Pmopb02', 'Pmopb01', 'Pmop02', 'Pmop01',
};
extern const u64 lbl_80477688[17] = {
    'Pmadbb07', 'Pmadbb06', 'Pmadbb05', 'Pmadbb04', 'Pmadbb03', 'Pmadbb02', 'Pmadbb01', 'Pmadb05', 'Pmadb04',
    'Pmadb03',  'Pmadb02',  'Pmadb01',  'Pmad02',   'Pmad01',   'Phy03',    'Phy02',    'Phy01',
};
extern const u64 lbl_80477710[20] = {
    'Pmbabb07', 'Pmbabb06', 'Pmbabb05', 'Pmbabb04', 'Pmbabb03', 'Pmbabb02', 'Pmbabb01',
    'Pmbab05',  'Pmbab04',  'Pmbab03',  'Pmbab02',  'Pmbab01',  'Pmbam02',  'Pmbam01',
    'Pmbalk02', 'Pmbal02',  'Pmbalk01', 'Pmbal01',  'Pmba02',   'Pmba01',
};
extern UnkClass_80440C6C* lbl_8053AED8; /* the current instance */
extern const f32 lbl_80543604; /* 0.0f */
extern const f32 lbl_80543614;
extern const f32 lbl_80543618;
extern const f32 lbl_8054361C;
extern const f32 lbl_80543624;
extern const f32 lbl_8054362C;
extern const f32 lbl_80543630;

/* Move the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);
u8 fn_80402B10(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);
void fn_80440E0C(UnkClass_80440C6C* self, f32 rate);
}

/* Scale the alpha of one group of panes (names inferred) */
static inline void fadePanes0(UnkStruct_803DF2B4* self, f32 rate) {
    for (s32 i = 0; i < 17; i++) {
        self->mScreen->search(lbl_80477688[i])->setAlpha(rate * self->unk_0xDB[i]);
    }
}

static inline void fadePanes1(UnkStruct_803DF2B4* self, f32 rate) {
    for (s32 i = 0; i < 20; i++) {
        self->mScreen->search(lbl_80477710[i])->setAlpha(rate * self->unk_0xEC[i]);
    }
}

static inline void fadePanes2(UnkStruct_803DF2B4* self, f32 rate) {
    for (s32 i = 0; i < 6; i++) {
        self->mScreen->search(lbl_80477658[i])->setAlpha(rate * self->unk_0xD5[i]);
    }
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803DF2B4(UnkStruct_803DF2B4* self) {
    u8 arrived0 = FALSE;
    u8 arrived1 = FALSE;
    u8 arrived2 = FALSE;
    s32 i;
    s32 j;

    self->mTimer++;

    for (i = 0; i < 2; i++) {
        if (self->mTimer > i * 3) {
            arrived0 = fn_80402B10(self->unk_0x34[i], 20, 0, lbl_80543614, lbl_80543604);
            fn_80402B10(self->unk_0x44[i], 20, 0, lbl_80543614, lbl_80543604);

            s32 frame = self->mTimer - i * 3;
            if (frame > 20) {
                frame = 20;
            }
            f32 ratio = (f32)(frame * frame) / lbl_80543618;

            switch (i) {
            case 0:
                for (j = 0; j < 17; j++) {
                    self->mScreen->search(lbl_80477688[j])->setAlpha(ratio * self->unk_0xDB[j]);
                }
                break;
            case 1:
                for (j = 0; j < 20; j++) {
                    self->mScreen->search(lbl_80477710[j])->setAlpha(ratio * self->unk_0xEC[j]);
                }
                break;
            }
        }
    }

    if (self->mTimer > 15) {
        arrived1 = fn_80402940(self->unk_0x30, 15, 0, lbl_8054361C, lbl_80543604);

        s32 frame = self->mTimer - 15;
        if (frame > 15) {
            frame = 15;
        }
        f32 ratio = (f32)(frame * frame) / lbl_80543624;

        for (j = 0; j < 6; j++) {
            self->mScreen->search(lbl_80477658[j])->setAlpha(ratio * self->unk_0xD5[j]);
        }
    }

    if (self->mTimer > 20) {
        arrived2 = fn_80402940(self->unk_0x5C, 25, 0, lbl_8054362C, lbl_80543604);

        s32 frame = self->mTimer - 20;
        if (frame > 25) {
            frame = 25;
        }
        fn_80440E0C(lbl_8053AED8, (f32)(frame * frame) / lbl_80543630);
    }

    if (arrived0 && arrived1 && arrived2) {
        self->unk_0x8C = 0;
        self->unk_0x84 = 1;
        self->unk_0x90 = 1;
    }
}
#pragma cplusplus reset
