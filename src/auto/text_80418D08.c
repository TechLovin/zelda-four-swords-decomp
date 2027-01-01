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
    /* 0x10 */ virtual void unkVirtual_0x10();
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

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0xD8];
    /* 0xD8 */ s32 unk_0xD8[4]; // per player
};

struct UnkStruct_8053AB10_0x20 {
    /* 0x000 */ u8 unk_0x000[0x217];
    /* 0x217 */ u8 unk_0x217[4]; // per player
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_0x20* unk_0x20;
};

struct UnkStruct_8053AEC8 {
    /* 0x00 */ u8 unk_0x00[0x5E];
    /* 0x5E */ u8 unk_0x5E;
};

// Same object as UnkScreen_8041918C (text_8041918C.c) and UnkStruct_8041E3B4 (text_8041E3B4.c), inferred
struct UnkScreen_80418D08 {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ J2DPane* unk_0x008[4]; // screen per player
    /* 0x018 */ u8 unk_0x018[0x2C - 0x18];
    /* 0x02C */ J2DPane* unk_0x02C[4]; // screen per player
    /* 0x03C */ u8 unk_0x03C[0x128 - 0x3C];
    /* 0x128 */ f32 mFade[4]; // per player, 0 - 1
    /* 0x138 */ u8 unk_0x138[0x168 - 0x138];
    /* 0x168 */ f32 mTimerFade[4]; // per player, 0 - 1, for the panes of unk_0x02C
    /* 0x178 */ u8 unk_0x178[0x250 - 0x178];
    /* 0x250 */ u8 unk_0x250[4]; // full alpha of the panes of unk_0x008
    /* 0x254 */ u8 unk_0x254[0x27B - 0x254];
    /* 0x27B */ u8 unk_0x27B[6]; // full alpha of the panes of unk_0x02C
    /* 0x281 */ u8 unk_0x281[0x28F - 0x281];
    /* 0x28F */ u8 unk_0x28F; // one bit per player: shown

    bool isShown(s32 player) { return (unk_0x28F & (u8)(1 << player)) ? true : false; }
};

extern "C" {
// Constants of the original file up to the last table used here; the borders between the unused tables are guesses.
extern const char lbl_8048D320[] = "kk_heart_01.bti";
extern const char lbl_8048D330[] = "kk_heart_02.bti";
extern const char lbl_8048D340[] = "kk_heart_03.bti";
extern const char lbl_8048D350[] = "kk_rupyNum_00.bti";
extern const char lbl_8048D364[] = "kk_rupyNum_01.bti";
extern const char lbl_8048D378[] = "kk_rupyNum_02.bti";
extern const char lbl_8048D38C[] = "kk_rupyNum_03.bti";
extern const char lbl_8048D3A0[] = "kk_rupyNum_04.bti";
extern const char lbl_8048D3B4[] = "kk_rupyNum_05.bti";
extern const char lbl_8048D3C8[] = "kk_rupyNum_06.bti";
extern const char lbl_8048D3DC[] = "kk_rupyNum_07.bti";
extern const char lbl_8048D3F0[] = "kk_rupyNum_08.bti";
extern const char lbl_8048D404[] = "kk_rupyNum_09.bti";
extern const char lbl_8048D418[] = "kk_mainRank_01.bti";
extern const char lbl_8048D42C[] = "kk_mainRank_02.bti";
extern const char lbl_8048D440[] = "kk_mainRank_03.bti";
extern const char lbl_8048D454[] = "kk_mainRank_04.bti";

// Pane tags
extern const u64 lbl_8048D468[8] = {
    'Php1lf01', 'Php1lf02', 'Php1lf03', 'Php1lf04', 'Php1lf05', 'Php1lf06', 'Php1lf07', 'Php1lf08',
};
extern const u64 lbl_8048D4A8[8] = {
    'Php1lk01', 'Php1lk02', 'Php1lk03', 'Php1lk04', 'Php1lk05', 'Php1lk06', 'Php1lk07', 'Php1lk08',
};
extern const u64 lbl_8048D4E8[8] = {
    'Php1lf09', 'Php1lf10', 'Php1lf11', 'Php1lf12', 'Php1lf13', 'Php1lf14', 'Php1lf15', 'Php1lf16',
};
extern const u64 lbl_8048D528[8] = {
    'Php1lk09', 'Php1lk10', 'Php1lk11', 'Php1lk12', 'Php1lk13', 'Php1lk14', 'Php1lk15', 'Php1lk16',
};
extern const u64 lbl_8048D568[12] = {
    'Php1ii01', 'Php1ii03', 'Php1ii05', 'Php1ii07', 'Php1ii09', 'Php1ii11',
    'Php1ii13', 'Php1ii15', 'Php1ii17', 'Php1ii19', 'Php1ii21', 'Php1ii23',
};
extern const u64 lbl_8048D5C8[12] = {
    'Php1ii02', 'Php1ii04', 'Php1ii06', 'Php1ii08', 'Php1ii10', 'Php1ii12',
    'Php1ii14', 'Php1ii16', 'Php1ii18', 'Php1ii20', 'Php1ii22', 'Php1ii24',
};
extern const u64 lbl_8048D628[3] = { 'Ph1piib1', 'Ph1piib2', 'Ph1piib3' };
extern const u64 lbl_8048D640[3] = { 'Ph1le201', 'Ph1le202', 'Ph1le203' };
extern const u64 lbl_8048D658[5] = { 'Ph1ps01', 'Ph1ps02', 'Ph1ps03', 'Ph1ps04', 'Ph1ps05' };
extern const u64 lbl_8048D680[5] = { 'Ph1psk01', 'Ph1psk02', 'Ph1psk03', 'Ph1psk04', 'Ph1psk05' };
extern const u64 lbl_8048D6A8[2] = { 'Ph1pr01', 'Ph1pr02' };
extern const u64 lbl_8048D6B8[4] = { 'Phbrak01', 'Phbra01', 'Phbrak02', 'Phbra02' };

// Pane tags, one row per player
extern const u64 lbl_8048D6D8[4][5] = {
    { 'P1s01', 'P1s02', 'P1s03', 'P1s04', 'P1s05' },
    { 'P2s01', 'P2s02', 'P2s03', 'P2s04', 'P2s05' },
    { 'P3s01', 'P3s02', 'P3s03', 'P3s04', 'P3s05' },
    { 'P4r02', 'P4r03', 'P4r04', 'P4r05', 'P4r06' },
};
extern const u64 lbl_8048D778[4][5] = {
    { 'P1sk01', 'P1sk02', 'P1sk03', 'P1sk04', 'P1sk05' },
    { 'P2sk01', 'P2sk02', 'P2sk03', 'P2sk04', 'P2sk05' },
    { 'P3sk01', 'P3sk02', 'P3sk03', 'P3sk04', 'P3sk05' },
    { 'P4rk02', 'P4rk03', 'P4rk04', 'P4rk05', 'P4rk06' },
};
extern const u64 lbl_8048D818[4][2] = {
    { 'P1r01', 'P1rk01' },
    { 'P2r01', 'P2rk01' },
    { 'P3r01', 'P3rk01' },
    { 'P4r01', 'P4rk01' },
};
extern const u64 lbl_8048D858[4][12] = {
    { 'Pp1ii01', 'Pp1ii03', 'Pp1ii05', 'Pp1ii07', 'Pp1ii09', 'Pp1ii11', 'Pp1ii13', 'Pp1ii15', 'Pp1ii17', 'Pp1ii19',
      'Pp1ii21', 'Pp1ii23' },
    { 'Pp2ii01', 'Pp2ii03', 'Pp2ii05', 'Pp2ii07', 'Pp2ii09', 'Pp2ii11', 'Pp2ii13', 'Pp2ii15', 'Pp2ii17', 'Pp2ii19',
      'Pp2ii21', 'Pp2ii23' },
    { 'Pp3ii01', 'Pp3ii03', 'Pp3ii05', 'Pp3ii07', 'Pp3ii09', 'Pp3ii11', 'Pp3ii13', 'Pp3ii15', 'Pp3ii17', 'Pp3ii19',
      'Pp3ii21', 'Pp3ii23' },
    { 'Pp4ii01', 'Pp4ii03', 'Pp4ii05', 'Pp4ii07', 'Pp4ii09', 'Pp4ii11', 'Pp4ii13', 'Pp4ii15', 'Pp4ii17', 'Pp4ii19',
      'Pp4ii21', 'Pp4ii23' },
};
extern const u64 lbl_8048D9D8[4][12] = {
    { 'Pp1ii02', 'Pp1ii04', 'Pp1ii06', 'Pp1ii08', 'Pp1ii10', 'Pp1ii12', 'Pp1ii14', 'Pp1ii16', 'Pp1ii18', 'Pp1ii20',
      'Pp1ii22', 'Pp1ii24' },
    { 'Pp2ii02', 'Pp2ii04', 'Pp2ii06', 'Pp2ii08', 'Pp2ii10', 'Pp2ii12', 'Pp2ii14', 'Pp2ii16', 'Pp2ii18', 'Pp2ii20',
      'Pp2ii22', 'Pp2ii24' },
    { 'Pp3ii02', 'Pp3ii04', 'Pp3ii06', 'Pp3ii08', 'Pp3ii10', 'Pp3ii12', 'Pp3ii14', 'Pp3ii16', 'Pp3ii18', 'Pp3ii20',
      'Pp3ii22', 'Pp3ii24' },
    { 'Pp4ii02', 'Pp4ii04', 'Pp4ii06', 'Pp4ii08', 'Pp4ii10', 'Pp4ii12', 'Pp4ii14', 'Pp4ii16', 'Pp4ii18', 'Pp4ii20',
      'Pp4ii22', 'Pp4ii24' },
};
extern const u64 lbl_8048DB58[4][3] = {
    { 'Pp1iib01', 'Pp1iib02', 'Pp1iib03' },
    { 'Pp2iib01', 'Pp2iib02', 'Pp2iib03' },
    { 'Pp3iib01', 'Pp3iib02', 'Pp3iib03' },
    { 'Pp4iib01', 'Pp4iib02', 'Pp4iib03' },
};
extern const u64 lbl_8048DBB8[4][3] = {
    { 'P1le201', 'P1le202', 'P1le203' },
    { 'P2le201', 'P2le202', 'P2le203' },
    { 'P3le201', 'P3le202', 'P3le203' },
    { 'P4le201', 'P4le202', 'P4le203' },
};
extern const u64 lbl_8048DC18[4][6] = {
    { 'Pp1i01', 'Pp1i02', 'Pp1ib01', 'Pp1ib02', 'Pp1ib03', 'Pp1ib04' },
    { 'Pp2i01', 'Pp2i02', 'Pp2ib01', 'Pp2ib02', 'Pp2ib03', 'Pp2ib04' },
    { 'Pp3i01', 'Pp3i02', 'Pp3ib01', 'Pp3ib02', 'Pp3ib03', 'Pp3ib04' },
    { 'Pp4i01', 'Pp4i02', 'Pp4ib01', 'Pp4ib02', 'Pp4ib03', 'Pp4ib04' },
};
extern const u64 lbl_8048DCD8[4] = { 'Pp1noi02', 'Pp1noi03', 'Pp3noi02', 'Pp4noi02' };
extern const u64 lbl_8048DCF8[4][4] = {
    { 'P1brak01', 'P1bra01', 'P1brak02', 'P1bra02' },
    { 'P2brak01', 'P2bra01', 'P2brak02', 'P2bra02' },
    { 'P3brak01', 'P3bra01', 'P3brak02', 'P3bra02' },
    { 'P4brak01', 'P4bra01', 'P4brak02', 'P4bra02' },
};
extern const u64 lbl_8048DD78[3] = { 'Php1mb03', 'Php1mb01', 'Php1mb01' };
extern const u64 lbl_8048DD90[4] = { 'Php1m04', 'Php1m03', 'Php1m02', 'Php1m01' };
extern const u64 lbl_8048DDB0[4] = { 'Php1nm04', 'Php1nm03', 'Php1nm02', 'Php1nm01' };
extern const u64 lbl_8048DDD0[6] = { 'Ptk01', 'Pt01', 'Ptk02', 'Pt02', 'Ptim01', 'Ptim02' };

// Pane tags, one per player
extern const u64 lbl_8048DE00[4] = { 'P11st02', 'P21st02', 'P31st02', 'P41st02' };
extern const u64 lbl_8048DE20[4] = { 'P11st01', 'P21st01', 'P31st01', 'P41st01' };
extern const u64 lbl_8048DE40[4] = { 'Pp1ra02', 'Pp2ra02', 'Pp3ra02', 'Pp4ra02' };
extern const u64 lbl_8048DE60[4] = { 'Pp1ra01', 'Pp2ra01', 'Pp3ra01', 'Pp4ra01' };
extern const u64 lbl_8048DE80[4] = { 'Ndata01', 'Ndata04', 'Ndata07', 'Ndata10' };
extern const u64 lbl_8048DEA0[4] = { 'Pp1noi02', 'Pp1noi03', 'Pp3noi02', 'Pp4noi02' };
extern const u64 lbl_8048DEC0[4] = { 'Pp1noi01', 'Pp1noi04', 'Pp3noi01', 'Pp4noi01' };
extern const u64 lbl_8048DEE0[4] = { 'Pp1iib03', 'Pp2iib03', 'Pp3iib03', 'Pp4iib03' };
extern const u64 lbl_8048DF00[4] = { 'Ndata20', 'Ndata21', 'Ndata22', 'Ndata23' };
extern const u64 lbl_8048DF20[4] = { 'Ndata03', 'Ndata05', 'Ndata06', 'Ndata08' };

// Pane tags of a player's own screen
extern const u64 lbl_8048DF40[8] = {
    'Pp1lf01', 'Pp1lf02', 'Pp1lf03', 'Pp1lf04', 'Pp1lf05', 'Pp1lf06', 'Pp1lf07', 'Pp1lf08',
};
extern const u64 lbl_8048DF80[8] = {
    'Pp1lf09', 'Pp1lf10', 'Pp1lf11', 'Pp1lf12', 'Pp1lf13', 'Pp1lf14', 'Pp1lf15', 'Pp1lf16',
};
extern const u64 lbl_8048DFC0[8] = {
    'Pp1lfk01', 'Pp1lfk02', 'Pp1lfk03', 'Pp1lfk04', 'Pp1lfk05', 'Pp1lfk06', 'Pp1lfk07', 'Pp1lfk08',
};
extern const u64 lbl_8048E000[8] = {
    'Pp1lfk09', 'Pp1lfk10', 'Pp1lfk11', 'Pp1lfk12', 'Pp1lfk13', 'Pp1lfk14', 'Pp1lfk15', 'Pp1lfk16',
};

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_8053AEC8* lbl_8053AEC8;

u8 fn_8022B1AC(void);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80418D08(UnkScreen_80418D08* self, s32 player, u8 force) {
    f32 oldFade = self->mFade[player];
    f32 oldTimerFade = self->mTimerFade[player];

    if (!self->isShown(player)) {
        if (self->mFade[player] > 0.0f) {
            self->mFade[player] -= 0.1f;
        } else {
            self->mFade[player] = 0.0f;
        }
        lbl_8053AB10->unk_0x20->unk_0x217[player] = 1;
    } else if (lbl_80529DEC.unk_0xD8[player] == 0 && lbl_8053AEC8->unk_0x5E == 0) {
        if (self->mFade[player] > 0.6f) {
            self->mFade[player] -= 0.1f;
            if (self->mFade[player] <= 0.6f) {
                self->mFade[player] = 0.6f;
            }
        } else if (self->mFade[player] < 0.6f) {
            self->mFade[player] += 0.1f;
            if (self->mFade[player] >= 0.6f) {
                self->mFade[player] = 0.6f;
            }
        }
    } else {
        if (self->mFade[player] < 1.0f) {
            self->mFade[player] += 0.1f;
        } else {
            self->mFade[player] = 1.0f;
        }
    }

    if (oldFade != self->mFade[player] || force) {
        if (!(self->unk_0x28F & (u8)(1 << player)) && !fn_8022B1AC()) {
            if (self->mTimerFade[player] > 0.0f) {
                self->mTimerFade[player] -= 0.1f;
            } else {
                self->mTimerFade[player] = 0.0f;
            }
        } else if (lbl_80529DEC.unk_0xD8[player] == 0 && lbl_8053AEC8->unk_0x5E == 0) {
            if (self->mTimerFade[player] > 0.6f) {
                self->mTimerFade[player] -= 0.1f;
                if (self->mTimerFade[player] <= 0.6f) {
                    self->mTimerFade[player] = 0.6f;
                }
            } else if (self->mTimerFade[player] < 0.6f) {
                self->mTimerFade[player] += 0.1f;
                if (self->mTimerFade[player] >= 0.6f) {
                    self->mTimerFade[player] = 0.6f;
                }
            }
        } else {
            if (self->mTimerFade[player] < 1.0f) {
                self->mTimerFade[player] += 0.1f;
            } else {
                self->mTimerFade[player] = 1.0f;
            }
        }

        if (oldFade != self->mFade[player] || oldTimerFade != self->mTimerFade[player] || force) {
            for (s32 i = 0; i < 8; i++) {
                self->unk_0x008[player]->search(lbl_8048DF40[i])->setAlpha(self->unk_0x250[0] * self->mFade[player]);
                self->unk_0x008[player]->search(lbl_8048DFC0[i])->setAlpha(self->unk_0x250[1] * self->mFade[player]);
                self->unk_0x008[player]->search(lbl_8048DF80[i])->setAlpha(self->unk_0x250[2] * self->mFade[player]);
                self->unk_0x008[player]->search(lbl_8048E000[i])->setAlpha(self->unk_0x250[3] * self->mFade[player]);
            }
            for (s32 i = 0; i < 6; i++) {
                self->unk_0x02C[player]->search(lbl_8048DDD0[i])->setAlpha(self->unk_0x27B[i] * self->mTimerFade[player]);
            }
        }
    }
}
#pragma cplusplus reset
