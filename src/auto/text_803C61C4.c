// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void unk_0x14();
    /* 0x18 */ virtual void unk_0x18();
    /* 0x1C */ virtual void unk_0x1C();
    /* 0x20 */ virtual void unk_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
    /* 0x28 */ virtual void unk_0x28();
    /* 0x2C */ virtual void unk_0x2C();
    /* 0x30 */ virtual void unk_0x30();
    /* 0x34 */ virtual void unk_0x34();
    /* 0x38 */ virtual void unk_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);
};

/* A layout pane and its movement (see fn_80402E08). */
struct UnkPaneAnm {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ J2DPane* mPane;
    /* 0x08 */ u8 unk_0x08[0x20 - 0x8];
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ s16 unk_0x22;
    /* 0x24 */ u8 unk_0x24[0x26 - 0x24];
    /* 0x26 */ s16 unk_0x26;
    /* 0x28 */ u8 mInitAlpha;
};

/* table of s16 settings (delays, durations, offsets) read by many menu files */
struct UnkStruct_8050DB0C {
    /* 0x000 */ u8 unk_0x000[0x1E0];
    /* 0x1E0 */ s16 unk_0x1E0; /* buttons sliding out: delay, duration, interval */
    /* 0x1E2 */ s16 unk_0x1E2;
    /* 0x1E4 */ s16 unk_0x1E4;
    /* 0x1E6 */ s16 unk_0x1E6; /* buttons sliding in: delay, duration, interval */
    /* 0x1E8 */ s16 unk_0x1E8;
    /* 0x1EA */ s16 unk_0x1EA;
    /* 0x1EC */ u8 unk_0x1EC[0x310 - 0x1EC];
}; // size 0x310

/* same object as in text_803CE370.c */
struct UnkStruct_803CE370 {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ J2DPane* mScreen;
    /* 0x00C */ u8 unk_0x00C[0x24 - 0xC];
    /* 0x024 */ UnkPaneAnm* unk_0x024[4]; /* start / copy / delete / back buttons */
    /* 0x034 */ u8 unk_0x034[0xD8 - 0x34];
    /* 0x0D8 */ s16 unk_0x0D8; /* frame counter */
    /* 0x0DA */ s16 unk_0x0DA;
    /* 0x0DC */ u8 unk_0x0DC[0x110 - 0xDC];
    /* 0x110 */ u8 mState;
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 mPrevState;
    /* 0x113 */ u8 unk_0x113[0x19F - 0x113];
    /* 0x19F */ u8 mButtonPaneAlpha[4];
};

extern "C" {
/* Pane tags of the save menu (borders between the tables not used here are guesses) */
extern const u64 lbl_804765D0[3] = { 'Tf1lv', 'Tf2lv', 'Tf3lv' };
extern const u64 lbl_804765E8[3] = { 'Tf1fir', 'Tf2fir', 'Tf3fir' };
extern const u64 lbl_80476600[3] = { 'Tf1date', 'Tf2date', 'Tf3date' };
extern const u64 lbl_80476618[10] = {
    'Pabb10', 'Pabb09', 'Pabb08', 'Pabb07', 'Pabb06', 'Pabb05', 'Pabb04', 'Pabb03', 'Pabb02', 'Pabb01',
};
extern const u64 lbl_80476668[31] = {
    'Wbat01',
    'Pbatc10', 'Pbatc09', 'Pbatc08', 'Pbatc07', 'Pbatc06', 'Pbatc05', 'Pbatc04', 'Pbatc03', 'Pbatc02', 'Pbatc01',
    'Pqb10', 'Pqb09', 'Pqb08', 'Pqb07', 'Pqb06', 'Pqb05', 'Pqb04', 'Pqb03', 'Pqb02', 'Pqb01',
    'Pbatb09', 'Pbatb08', 'Pbatb07', 'Pbatb06', 'Pbatb05', 'Pbatb04', 'Pbatb03', 'Pbatb02', 'Pbatb01',
    'Tbat01',
};
extern const u64 lbl_80476760[51] = {
    'Wadv01',
    'Padhu03', 'Padhu02', 'Padvl02', 'Padvl01',
    'Padvw72', 'Padvw71', 'Padvw70', 'Padvw62', 'Padvw61', 'Padvw60', 'Padvw52', 'Padvw51', 'Padvw50',
    'Padvw42', 'Padvw41', 'Padvw40', 'Padvw32', 'Padvw31', 'Padvw30', 'Padvw22', 'Padvw21', 'Padvw20',
    'Padvw12', 'Padvw11', 'Padvw10',
    'Padvw74', 'Padvw73', 'Padvw64', 'Padvw63', 'Padvw54', 'Padvw53', 'Padvw44', 'Padvw43',
    'Padvw34', 'Padvw33', 'Padvw24', 'Padvw23', 'Padvw14', 'Padvw13',
    'Padhu01',
    'Padvb09', 'Padvb08', 'Padvb07', 'Padvb06', 'Padvb05', 'Padvb04', 'Padvb03', 'Padvb02', 'Padvb01',
    'Tadv01',
};
extern const u64 lbl_804768F8[8] = {
    'Pbli01', 'Pbli02', 'Pbli03', 'Pbli04', 'Pbli11', 'Pbli12', 'Pbli13', 'Pbli14',
};
extern const u64 lbl_80476938[9] = {
    'Pdb08', 'Pdb07', 'Pdb06', 'Pdb05', 'Pdb04', 'Pdb03', 'Pdb02', 'Pdb01', 'Tdb01',
};
extern const u64 lbl_80476980[10] = {
    'Pqb01', 'Pqb02', 'Pqb03', 'Pqb04', 'Pqb05', 'Pqb06', 'Pqb07', 'Pqb08', 'Pqb09', 'Pqb10',
};
extern const u64 lbl_804769D0[23] = {
    'Padvw10', 'Padvw20', 'Padvw30', 'Padvw40', 'Padvw50', 'Padvw60', 'Padvw70',
    'Padvw11', 'Padvw21', 'Padvw31', 'Padvw41', 'Padvw51', 'Padvw61', 'Padvw71', 'Padvl01',
    'Padvw12', 'Padvw22', 'Padvw32', 'Padvw42', 'Padvw52', 'Padvw62', 'Padvw72', 'Padvl02',
};
/* one tag per save file */
extern const u64 lbl_80476A88[3] = { 'Pf1tbb07', 'Pf2tbb07', 'Pf3tbb07' };
extern const u64 lbl_80476AA0[3] = { 'Pf1tbb06', 'Pf2tbb06', 'Pf3tbb06' };
extern const u64 lbl_80476AB8[3] = { 'Pf1tbb05', 'Pf2tbb05', 'Pf3tbb05' };
extern const u64 lbl_80476AD0[3] = { 'Pf1tbb04', 'Pf2tbb04', 'Pf3tbb04' };
extern const u64 lbl_80476AE8[3] = { 'Pf1tbb03', 'Pf2tbb03', 'Pf3tbb03' };
extern const u64 lbl_80476B00[3] = { 'Pf1tbb02', 'Pf2tbb02', 'Pf3tbb02' };
extern const u64 lbl_80476B18[3] = { 'Pf1tbb01', 'Pf2tbb01', 'Pf3tbb01' };
extern const u64 lbl_80476B30[3] = { 'Pf1tb05', 'Pf2tb05', 'Pf3tb05' };
extern const u64 lbl_80476B48[3] = { 'Pf1tb04', 'Pf2tb04', 'Pf3tb04' };
extern const u64 lbl_80476B60[3] = { 'Pf1tb03', 'Pf2tb03', 'Pf3tb03' };
extern const u64 lbl_80476B78[3] = { 'Pf1tb02', 'Pf2tb02', 'Pf3tb02' };
extern const u64 lbl_80476B90[3] = { 'Pf1tb01', 'Pf2tb01', 'Pf3tb01' };
extern const u64 lbl_80476BA8[3] = { 'Pf1t01', 'Pf2t01', 'Pf3t01' };
extern const u64 lbl_80476BC0[3] = { 'Pf1bb05', 'Pf2bb05', 'Pf3bb05' };
extern const u64 lbl_80476BD8[3] = { 'Pf1bb04', 'Pf2bb04', 'Pf3bb04' };
extern const u64 lbl_80476BF0[3] = { 'Pf1bb03', 'Pf2bb03', 'Pf3bb03' };
extern const u64 lbl_80476C08[3] = { 'Pf1bb02', 'Pf2bb02', 'Pf3bb02' };
extern const u64 lbl_80476C20[3] = { 'Pf1bb01', 'Pf2bb01', 'Pf3bb01' };
extern const u64 lbl_80476C38[3] = { 'Pf1b05', 'Pf2b05', 'Pf3b05' };
extern const u64 lbl_80476C50[3] = { 'Pf1b04', 'Pf2b04', 'Pf3b04' };
extern const u64 lbl_80476C68[3] = { 'Pf1b03', 'Pf2b03', 'Pf3b03' };
extern const u64 lbl_80476C80[3] = { 'Pf1b02', 'Pf2b02', 'Pf3b02' };
extern const u64 lbl_80476C98[3] = { 'Pf1b01', 'Pf2b01', 'Pf3b01' };
extern const u64 lbl_80476CB0[4] = { 'Pstrb04', 'Pcopb04', 'Pdelb04', 'Pbacb04' };
extern const u64 lbl_80476CD0[3] = { 'Pf1bb06', 'Pf2bb06', 'Pf3bb06' };
extern const u64 lbl_80476CE8[3] = { 'Pf1tbb08', 'Pf2tbb08', 'Pf3tbb08' };
extern const s32 lbl_80476D00[8] = { 44, 45, 46, 47, 48, 49, 50, 51 };
extern const u64 lbl_80476D20[3] = { 'Tf1date', 'Tf2date', 'Tf3date' };
extern const u64 lbl_80476D38[3] = { 'Tf1lv', 'Tf2lv', 'Tf3lv' };
extern const u64 lbl_80476D50[3] = { 'Tf1fir', 'Tf2fir', 'Tf3fir' };
/* parts of the four buttons */
extern const u64 lbl_80476D68[4] = { 'Pbacb01', 'Pbacb02', 'Pbacb03', 'Pbacb04' };
extern const u64 lbl_80476D88[4] = { 'Pdelb01', 'Pdelb02', 'Pdelb03', 'Pdelb04' };
extern const u64 lbl_80476DA8[4] = { 'Pcopb01', 'Pcopb02', 'Pcopb03', 'Pcopb04' };
extern const u64 lbl_80476DC8[4] = { 'Pstrb01', 'Pstrb02', 'Pstrb03', 'Pstrb04' };

extern UnkStruct_8050DB0C lbl_8050DB0C;
extern const f32 lbl_80543458; /* 0.0f */
extern const f32 lbl_8054349C; /* 100.0f */

char* fn_8009F0D0(J2DPane* self); /* J2DTextBox::getStringPtr */
f32 fn_803832BC(char* dst, u32 messageId, s32 arg2, char* dst2, char* dst3);
void fn_804023D0(UnkPaneAnm* self, J2DPane* pane, u8 alpha);
BOOL fn_80402628(UnkPaneAnm* self, s16 duration, u8 startAlpha, u8 endAlpha);
u8 fn_80402940(UnkPaneAnm* self, s16 duration, u8 easing, f32 start, f32 end);
}

static inline void UnkStruct_803CE370_resetButtonAlphas(UnkStruct_803CE370* self, s32 button) {
    s32 i;

    switch (button) {
        case 0:
            for (i = 0; i < 4; i++) {
                fn_804023D0(self->unk_0x024[button], self->mScreen->search(lbl_80476DC8[i]), self->mButtonPaneAlpha[i]);
            }
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                fn_804023D0(self->unk_0x024[button], self->mScreen->search(lbl_80476DA8[i]), self->mButtonPaneAlpha[i]);
            }
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                fn_804023D0(self->unk_0x024[button], self->mScreen->search(lbl_80476D88[i]), self->mButtonPaneAlpha[i]);
            }
            break;
        case 3:
            for (i = 0; i < 4; i++) {
                fn_804023D0(self->unk_0x024[button], self->mScreen->search(lbl_80476D68[i]), self->mButtonPaneAlpha[i]);
            }
            break;
    }
}

/* last frame of a movement: two panes, the second one starts an interval later */
static inline s32 getMoveEnd(s32 delay, s32 duration, s32 interval) {
    return delay + duration + interval;
}
#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_803C61C4(UnkStruct_803CE370* self) {
    s16 outDelay = lbl_8050DB0C.unk_0x1E0;
    s16 outDuration = lbl_8050DB0C.unk_0x1E2;
    s16 outInterval = lbl_8050DB0C.unk_0x1E4;
    s16 inDelay = lbl_8050DB0C.unk_0x1E6;
    s16 inDuration = lbl_8050DB0C.unk_0x1E8;
    s16 inInterval = lbl_8050DB0C.unk_0x1EA;
    s32 end = 0;

    if (inDelay < outDelay + outInterval + outDuration + 1) {
        inDelay = outDelay + outInterval + outDuration + 1;
    }
    end = getMoveEnd(inDelay, inDuration, inInterval);

    self->unk_0x0D8++;
    if (self->mPrevState != 5) {
        for (s32 i = 0; i < 4; i++) {
            if (self->unk_0x0D8 > outDelay + i * outInterval &&
                self->unk_0x0D8 <= outDelay + i * outInterval + outDuration) {
                fn_80402940(self->unk_0x024[i], outDuration, 0, lbl_80543458, lbl_8054349C);
                fn_80402628(self->unk_0x024[i], outDuration, self->unk_0x024[i]->mInitAlpha, 0);
                UnkStruct_803CE370_resetButtonAlphas(self, i);
                if (self->unk_0x0D8 == outDelay + i * outInterval + outDuration) {
                    if (i == 0) {
                        fn_803832BC(fn_8009F0D0(self->mScreen->search('Tstr01')), 0x11E, 0, 0, 0);
                        self->unk_0x024[i]->unk_0x22 = 0;
                        self->unk_0x024[i]->unk_0x26 = 0;
                    } else if (i == 1) {
                        fn_803832BC(fn_8009F0D0(self->mScreen->search('Tcop01')), 0x11F, 0, 0, 0);
                        self->unk_0x024[i]->unk_0x22 = 0;
                        self->unk_0x024[i]->unk_0x26 = 0;
                    }
                }
            }
        }
    }

    for (s32 i = 0; i < 2; i++) {
        if (self->unk_0x0D8 > inDelay + i * inInterval) {
            fn_80402940(self->unk_0x024[i], inDuration, 0, lbl_8054349C, lbl_80543458);
            fn_80402628(self->unk_0x024[i], inDuration, 0, self->unk_0x024[i]->mInitAlpha);
            UnkStruct_803CE370_resetButtonAlphas(self, i);
        }
    }

    if (self->unk_0x0D8 > end) {
        self->mPrevState = self->mState;
        self->mState = 37;
    }
}
#pragma cplusplus reset
