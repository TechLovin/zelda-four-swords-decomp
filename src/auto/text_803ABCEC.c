// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct ResTIMG;

struct TBox2 {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
};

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
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();

    /* 0x04 */ u8 unk_0x04[0xB0 - 0x4];
    /* 0xB0 */ u8 mVisible;
};

class J2DPicture : public J2DPane {
public:
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
    /* 0x88 */ virtual void unkVirtual_0x88();
    /* 0x8C */ virtual void unkVirtual_0x8C();
    /* 0x90 */ virtual void unkVirtual_0x90();
    /* 0x94 */ virtual void unkVirtual_0x94();
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void unkVirtual_0x9C();
    /* 0xA0 */ virtual void unkVirtual_0xA0();
    /* 0xA4 */ virtual void unkVirtual_0xA4();
    /* 0xA8 */ virtual void unkVirtual_0xA8();
    /* 0xAC */ virtual void unkVirtual_0xAC();
    /* 0xB0 */ virtual void unkVirtual_0xB0();
    /* 0xB4 */ virtual void unkVirtual_0xB4();
    /* 0xB8 */ virtual void unkVirtual_0xB8();
    /* 0xBC */ virtual void unkVirtual_0xBC();
    /* 0xC0 */ virtual void unkVirtual_0xC0();
    /* 0xC4 */ virtual void unkVirtual_0xC4();
    /* 0xC8 */ virtual void unkVirtual_0xC8();
    /* 0xCC */ virtual void unkVirtual_0xCC();
    /* 0xD0 */ virtual void unkVirtual_0xD0();
    /* 0xD4 */ virtual void unkVirtual_0xD4();
    /* 0xD8 */ virtual void unkVirtual_0xD8();
    /* 0xDC */ virtual void unkVirtual_0xDC();
    /* 0xE0 */ virtual void unkVirtual_0xE0();
    /* 0xE4 */ virtual void unkVirtual_0xE4();
    /* 0xE8 */ virtual void unkVirtual_0xE8();
    /* 0xEC */ virtual void unkVirtual_0xEC();
    /* 0xF0 */ virtual void unkVirtual_0xF0();
    /* 0xF4 */ virtual void unkVirtual_0xF4();
    /* 0xF8 */ virtual void unkVirtual_0xF8();
    /* 0xFC */ virtual void unkVirtual_0xFC();
    /* 0x100 */ virtual void unkVirtual_0x100();
    /* 0x104 */ virtual void unkVirtual_0x104();
    /* 0x108 */ virtual void unkVirtual_0x108();
    /* 0x10C */ virtual const ResTIMG* changeTexture(const char* name, u8 index);
    /* 0x110 */ virtual const ResTIMG* changeTexture(const ResTIMG* img, u8 index);
};

/* same object as in text_803AC6FC.c and text_803B0158.c */
struct UnkStruct_8053ADA0 {
    /* 0x000 */ u8 unk_0x000[0x70];
    /* 0x070 */ J2DPane* unk_0x070;
    /* 0x074 */ J2DPane* unk_0x074;    // shown if there are several winners or none
    /* 0x078 */ J2DPane* unk_0x078;    // shown if there is one winner
    /* 0x07C */ J2DPicture* unk_0x07C; // name of the winner
    /* 0x080 */ J2DPicture* unk_0x080; // name of the winner
    /* 0x084 */ u8 unk_0x084[0x3C0 - 0x84];
    /* 0x3C0 */ s32 unk_0x3C0[13]; // sprite ids
    /* 0x3F4 */ f32 unk_0x3F4;     // resting y of unk_0x070
    /* 0x3F8 */ u8 unk_0x3F8[0x414 - 0x3F8];
    /* 0x414 */ f32 unk_0x414; // resting y of unk_0x078
    /* 0x418 */ f32 unk_0x418; // resting y of unk_0x074
    /* 0x41C */ u8 unk_0x41C[0x440 - 0x41C];
    /* 0x440 */ s32 mTimer;
    /* 0x444 */ u8 unk_0x444[0x454 - 0x444];
    /* 0x454 */ s32 mPlayerCount;
    /* 0x458 */ u8 unk_0x458[0x4AC - 0x458];
    /* 0x4AC */ u8 mWinners[4];
    /* 0x4B0 */ u8 unk_0x4B0[0x4C1 - 0x4B0];
    /* 0x4C1 */ u8 mState;
    /* 0x4C2 */ u8 unk_0x4C2;
    /* 0x4C3 */ u8 unk_0x4C3;
    /* 0x4C4 */ u8 unk_0x4C4;
    /* 0x4C5 */ u8 unk_0x4C5;
    /* 0x4C6 */ u8 unk_0x4C6;
    /* 0x4C7 */ u8 unk_0x4C7;
    /* 0x4C8 */ u8 mLastWinner; // last used index of mWinners, 0xFF if there is none
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118; // world
    /* 0x11C */ s32 unk_0x11C; // level
    /* 0x120 */ u8 unk_0x120[0x130 - 0x120];
    /* 0x130 */ s32 unk_0x130[4]; // wins of each player
    /* 0x140 */ u8 unk_0x140[0x1FC - 0x140];
    /* 0x1FC */ u8 unk_0x1FC[8][3]; // winner of each level, 0xFF if there is none
    /* 0x214 */ u8 unk_0x214[0x243 - 0x214];
    /* 0x243 */ u8 unk_0x243; // one bit per player
    /* 0x244 */ u8 unk_0x244[0x354 - 0x244];
}; // size 0x354

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern void* lbl_8053AF80;
extern const char* lbl_804AF980[4]; // texture name of each player
extern const f32 lbl_80543404;      // -150.0f
extern const f32 lbl_80543408;      // 12.0f

TBox2* fn_80095FB4(J2DPane* self);             // J2DPane::getGlbBounds
void* fn_80403104(u32 type, const char* name); // gets a resource from the archive
void fn_80458880(void* self, u32 arg1, s8 arg2);
void fn_803ABCEC(UnkStruct_8053ADA0* self);
}

static inline void setLevelWinner(UnkStruct_80529DEC* self, s32 world, s32 level, u8 winner) {
    if (world >= 0 && world < 8 && level >= 0 && level < 3) {
        self->unk_0x1FC[world][level] = winner;
    }
}

void fn_803ABCEC(UnkStruct_8053ADA0* self) {
    self->mTimer--;

    s32 timer = self->mTimer;
    if (timer == 0) {
        s32 winner = 0;

        self->mTimer = 150;
        self->unk_0x4C3 = 0;
        self->unk_0x4C4 = 0;
        self->unk_0x4C5 = 0;
        self->unk_0x4C6 = 0;
        for (s32 i = 0; i < self->mPlayerCount; i++) {
            if (self->mLastWinner != 0xFF) {
                if (i == self->mWinners[winner]) {
                    self->unk_0x3C0[i] = 0x3E;
                    if (self->mLastWinner > winner) {
                        winner++;
                    }
                } else {
                    self->unk_0x3C0[i] = 0xBD;
                }
            } else {
                self->unk_0x3C0[i] = 0xBD;
            }
        }

        s32 level = lbl_80529DEC.unk_0x11C;
        switch (lbl_80529DEC.unk_0x118) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            if (level == 3) {
                level = 2;
            }
            break;
        case 7:
            if (level == 2) {
                level = 1;
            }
            if (level == 3) {
                level = 2;
            }
            break;
        }

        if (self->mLastWinner == 0) {
            lbl_80529DEC.unk_0x130[self->mWinners[0]]++;
            lbl_80529DEC.unk_0x243 = 0;
            lbl_80529DEC.unk_0x243 = 1 << self->mWinners[0];
            setLevelWinner(&lbl_80529DEC, lbl_80529DEC.unk_0x118, level, self->mWinners[0]);
            if (self->mLastWinner != 0xFF) {
                fn_80458880(lbl_8053AF80, 0x11, -1);
            }
        } else {
            setLevelWinner(&lbl_80529DEC, lbl_80529DEC.unk_0x118, lbl_80529DEC.unk_0x11C, 0xFF);
            fn_80458880(lbl_8053AF80, 0x2B, -1);
        }
        fn_80458880(lbl_8053AF80, 0x2C, -1);
        self->mState = 0x21;
    } else if (timer >= 138) {
        f32 offset = lbl_80543404 * ((f32)(12 - (timer - 138)) / lbl_80543408);
        f32 x = fn_80095FB4(self->unk_0x070)->x0;
        self->unk_0x070->move(x, self->unk_0x3F4 + offset);
        if (self->mTimer == 138) {
            self->unk_0x070->mVisible = FALSE;
            if (self->mLastWinner == 0) {
                const ResTIMG* timg = (const ResTIMG*)fn_80403104('TIMG', lbl_804AF980[self->mWinners[0]]);
                self->unk_0x07C->changeTexture(timg, 0);
                self->unk_0x080->changeTexture(timg, 0);
                self->unk_0x078->mVisible = TRUE;
                x = fn_80095FB4(self->unk_0x078)->x0;
                self->unk_0x078->move(x, self->unk_0x414 + offset);
                self->unk_0x07C->mVisible = TRUE;
                self->unk_0x080->mVisible = TRUE;
            } else {
                self->unk_0x074->mVisible = TRUE;
                x = fn_80095FB4(self->unk_0x074)->x0;
                self->unk_0x074->move(x, self->unk_0x418 + offset);
            }
        }
    } else if (timer >= 128) {
        f32 offset = lbl_80543404 * ((f32)(timer - 128) / lbl_80543408);
        if (self->mLastWinner == 0) {
            f32 x = fn_80095FB4(self->unk_0x078)->x0;
            self->unk_0x078->move(x, self->unk_0x414 + offset);
        } else {
            f32 x = fn_80095FB4(self->unk_0x074)->x0;
            self->unk_0x074->move(x, self->unk_0x418 + offset);
        }
        if (self->mTimer == 128) {
            f32 x = fn_80095FB4(self->unk_0x070)->x0;
            self->unk_0x070->move(x, self->unk_0x3F4);
        }
    }
}
