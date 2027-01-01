// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkCamera;

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
};

// Same object as UnkScreen_80421A34 (text_80421A34.c, inferred)
struct UnkScreen_80421A34 {
    /* 0x000 */ u8 unk_0x000[0x198];
    /* 0x198 */ s32 mSlotTimer[4]; // per player
    /* 0x1A8 */ u8 unk_0x1A8[0x1F0 - 0x1A8];
    /* 0x1F0 */ u16 mUsedSlots[4]; // per player, one bit per slot
    /* 0x1F8 */ u8 unk_0x1F8[0x24D - 0x1F8];
    /* 0x24D */ u8 mSlot[4];     // per player, 0xFF if none
    /* 0x251 */ u8 mLastSlot[4]; // per player
};

extern "C" {
// Constants of the original file up to the last table used here; the borders between the unused tables are guesses.
extern const char lbl_8048E1B8[] = "kk_heart_01.bti";
extern const char lbl_8048E1C8[] = "kk_heart_02.bti";
extern const char lbl_8048E1D8[] = "kk_heart_03.bti";
extern const char lbl_8048E1E8[] = "kk_rupyNum_00.bti";
extern const char lbl_8048E1FC[] = "kk_rupyNum_01.bti";
extern const char lbl_8048E210[] = "kk_rupyNum_02.bti";
extern const char lbl_8048E224[] = "kk_rupyNum_03.bti";
extern const char lbl_8048E238[] = "kk_rupyNum_04.bti";
extern const char lbl_8048E24C[] = "kk_rupyNum_05.bti";
extern const char lbl_8048E260[] = "kk_rupyNum_06.bti";
extern const char lbl_8048E274[] = "kk_rupyNum_07.bti";
extern const char lbl_8048E288[] = "kk_rupyNum_08.bti";
extern const char lbl_8048E29C[] = "kk_rupyNum_09.bti";
extern const char lbl_8048E2B0[] = "kk_mainRank_01.bti";
extern const char lbl_8048E2C4[] = "kk_mainRank_02.bti";
extern const char lbl_8048E2D8[] = "kk_mainRank_03.bti";
extern const char lbl_8048E2EC[] = "kk_mainRank_04.bti";

// Pane tags, one row per player
extern const u64 lbl_8048E300[4][4] = {
    { 'Pp1m01', 'Pp1m02', 'Pp1m03', 'Pp1m04' },
    { 'Pp2m01', 'Pp2m02', 'Pp2m03', 'Pp2m04' },
    { 'Pp3m01', 'Pp3m02', 'Pp3m03', 'Pp3m04' },
    { 'Pp4m01', 'Pp4m02', 'Pp4m03', 'Pp4m04' },
};
extern const u64 lbl_8048E380[4][3] = {
    { 'Pp1mb01', 'Pp1mb02', 'Pp1mb03' },
    { 'Pp2mb01', 'Pp2mb02', 'Pp2mb03' },
    { 'Pp3mb01', 'Pp3mb02', 'Pp3mb03' },
    { 'Pp4mb01', 'Pp4mb02', 'Pp4mb03' },
};
extern const u64 lbl_8048E3E0[4][8] = {
    { 'Pp1lf01', 'Pp1lf02', 'Pp1lf03', 'Pp1lf04', 'Pp1lf05', 'Pp1lf06', 'Pp1lf07', 'Pp1lf08' },
    { 'Pp2lf01', 'Pp2lf02', 'Pp2lf03', 'Pp2lf04', 'Pp2lf05', 'Pp2lf06', 'Pp2lf07', 'Pp2lf08' },
    { 'Pp3lf01', 'Pp3lf02', 'Pp3lf03', 'Pp3lf04', 'Pp3lf05', 'Pp3lf06', 'Pp3lf07', 'Pp3lf08' },
    { 'Pp4lf01', 'Pp4lf02', 'Pp4lf03', 'Pp4lf04', 'Pp4lf05', 'Pp4lf06', 'Pp4lf07', 'Pp4lf08' },
};
extern const u64 lbl_8048E4E0[4][8] = {
    { 'Pp1lfk01', 'Pp1lfk02', 'Pp1lfk03', 'Pp1lfk04', 'Pp1lfk05', 'Pp1lfk06', 'Pp1lfk07', 'Pp1lfk08' },
    { 'Pp2lfk01', 'Pp2lfk02', 'Pp2lfk03', 'Pp2lfk04', 'Pp2lfk05', 'Pp2lfk06', 'Pp2lfk07', 'Pp2lfk08' },
    { 'Pp3lfk01', 'Pp3lfk02', 'Pp3lfk03', 'Pp3lfk04', 'Pp3lfk05', 'Pp3lfk06', 'Pp3lfk07', 'Pp3lfk08' },
    { 'Pp4lfk01', 'Pp4lfk02', 'Pp4lfk03', 'Pp4lfk04', 'Pp4lfk05', 'Pp4lfk06', 'Pp4lfk07', 'Pp4lfk08' },
};
extern const u64 lbl_8048E5E0[4][8] = {
    { 'Pp1lf09', 'Pp1lf10', 'Pp1lf11', 'Pp1lf12', 'Pp1lf13', 'Pp1lf14', 'Pp1lf15', 'Pp1lf16' },
    { 'Pp2lf09', 'Pp2lf10', 'Pp2lf11', 'Pp2lf12', 'Pp2lf13', 'Pp2lf14', 'Pp2lf15', 'Pp2lf16' },
    { 'Pp3lf09', 'Pp3lf10', 'Pp3lf11', 'Pp3lf12', 'Pp3lf13', 'Pp3lf14', 'Pp3lf15', 'Pp3lf16' },
    { 'Pp4lf09', 'Pp4lf10', 'Pp4lf11', 'Pp4lf12', 'Pp4lf13', 'Pp4lf14', 'Pp4lf15', 'Pp4lf16' },
};
extern const u64 lbl_8048E6E0[4][8] = {
    { 'Pp1lfk09', 'Pp1lfk10', 'Pp1lfk11', 'Pp1lfk12', 'Pp1lfk13', 'Pp1lfk14', 'Pp1lfk15', 'Pp1lfk16' },
    { 'Pp2lfk09', 'Pp2lfk10', 'Pp2lfk11', 'Pp2lfk12', 'Pp2lfk13', 'Pp2lfk14', 'Pp2lfk15', 'Pp2lfk16' },
    { 'Pp3lfk09', 'Pp3lfk10', 'Pp3lfk11', 'Pp3lfk12', 'Pp3lfk13', 'Pp3lfk14', 'Pp3lfk15', 'Pp3lfk16' },
    { 'Pp4lfk09', 'Pp4lfk10', 'Pp4lfk11', 'Pp4lfk12', 'Pp4lfk13', 'Pp4lfk14', 'Pp4lfk15', 'Pp4lfk16' },
};
extern const u64 lbl_8048E7E0[4][3] = {
    { 'Pp1iib01', 'Pp1iib02', 'Pp1iib03' },
    { 'Pp2iib01', 'Pp2iib02', 'Pp2iib03' },
    { 'Pp3iib01', 'Pp3iib02', 'Pp3iib03' },
    { 'Pp4iib01', 'Pp4iib02', 'Pp4iib03' },
};
extern const u64 lbl_8048E840[4][3] = {
    { 'P1le201', 'P1le202', 'P1le203' },
    { 'P2le201', 'P2le202', 'P2le203' },
    { 'P3le201', 'P3le202', 'P3le203' },
    { 'P4le201', 'P4le202', 'P4le203' },
};
extern const u64 lbl_8048E8A0[4][12] = {
    { 'Pp1ii01', 'Pp1ii03', 'Pp1ii05', 'Pp1ii07', 'Pp1ii09', 'Pp1ii11', 'Pp1ii13', 'Pp1ii15', 'Pp1ii17', 'Pp1ii19',
      'Pp1ii21', 'Pp1ii23' },
    { 'Pp2ii01', 'Pp2ii03', 'Pp2ii05', 'Pp2ii07', 'Pp2ii09', 'Pp2ii11', 'Pp2ii13', 'Pp2ii15', 'Pp2ii17', 'Pp2ii19',
      'Pp2ii21', 'Pp2ii23' },
    { 'Pp3ii01', 'Pp3ii03', 'Pp3ii05', 'Pp3ii07', 'Pp3ii09', 'Pp3ii11', 'Pp3ii13', 'Pp3ii15', 'Pp3ii17', 'Pp3ii19',
      'Pp3ii21', 'Pp3ii23' },
    { 'Pp4ii01', 'Pp4ii03', 'Pp4ii05', 'Pp4ii07', 'Pp4ii09', 'Pp4ii11', 'Pp4ii13', 'Pp4ii15', 'Pp4ii17', 'Pp4ii19',
      'Pp4ii21', 'Pp4ii23' },
};
extern const u64 lbl_8048EA20[4][12] = {
    { 'Pp1ii02', 'Pp1ii04', 'Pp1ii06', 'Pp1ii08', 'Pp1ii10', 'Pp1ii12', 'Pp1ii14', 'Pp1ii16', 'Pp1ii18', 'Pp1ii20',
      'Pp1ii22', 'Pp1ii24' },
    { 'Pp2ii02', 'Pp2ii04', 'Pp2ii06', 'Pp2ii08', 'Pp2ii10', 'Pp2ii12', 'Pp2ii14', 'Pp2ii16', 'Pp2ii18', 'Pp2ii20',
      'Pp2ii22', 'Pp2ii24' },
    { 'Pp3ii02', 'Pp3ii04', 'Pp3ii06', 'Pp3ii08', 'Pp3ii10', 'Pp3ii12', 'Pp3ii14', 'Pp3ii16', 'Pp3ii18', 'Pp3ii20',
      'Pp3ii22', 'Pp3ii24' },
    { 'Pp4ii02', 'Pp4ii04', 'Pp4ii06', 'Pp4ii08', 'Pp4ii10', 'Pp4ii12', 'Pp4ii14', 'Pp4ii16', 'Pp4ii18', 'Pp4ii20',
      'Pp4ii22', 'Pp4ii24' },
};
extern const u64 lbl_8048EBA0[4][2] = {
    { 'P1r01', 'P1rk01' },
    { 'P2r01', 'P2rk01' },
    { 'P3r01', 'P3rk01' },
    { 'P4r01', 'P4rk01' },
};
extern const u64 lbl_8048EBE0[4][5] = {
    { 'P1s01', 'P1s02', 'P1s03', 'P1s04', 'P1s05' },
    { 'P2s01', 'P2s02', 'P2s03', 'P2s04', 'P2s05' },
    { 'P3s01', 'P3s02', 'P3s03', 'P3s04', 'P3s05' },
    { 'P4r01', 'P4r02', 'P4r03', 'P4r04', 'P4r05' },
};
extern const u64 lbl_8048EC80[4][5] = {
    { 'P1sk01', 'P1sk02', 'P1sk03', 'P1sk04', 'P1sk05' },
    { 'P2sk01', 'P2sk02', 'P2sk03', 'P2sk04', 'P2sk05' },
    { 'P3sk01', 'P3sk02', 'P3sk03', 'P3sk04', 'P3sk05' },
    { 'P4rk01', 'P4rk02', 'P4rk03', 'P4rk04', 'P4rk05' },
};
extern const u64 lbl_8048ED20[4][6] = {
    { 'Pp1i01', 'Pp1i02', 'Pp1ib01', 'Pp1ib02', 'Pp1ib03', 'Pp1ib04' },
    { 'Pp2i01', 'Pp2i02', 'Pp2ib01', 'Pp2ib02', 'Pp2ib03', 'Pp2ib04' },
    { 'Pp3i01', 'Pp3i02', 'Pp3ib01', 'Pp3ib02', 'Pp3ib03', 'Pp3ib04' },
    { 'Pp4i01', 'Pp4i02', 'Pp4ib01', 'Pp4ib02', 'Pp4ib03', 'Pp4ib04' },
};
extern const u64 lbl_8048EDE0[4][2] = {
    { 'P11st01', 'P11st02' },
    { 'P21st01', 'P21st02' },
    { 'P31st01', 'P31st02' },
    { 'P41st01', 'P41st02' },
};

// Pane tags of a player's own screen
extern const u64 lbl_8048EE20[8] = {
    'Pp1lf01', 'Pp1lf02', 'Pp1lf03', 'Pp1lf04', 'Pp1lf05', 'Pp1lf06', 'Pp1lf07', 'Pp1lf08',
};
extern const u64 lbl_8048EE60[8] = {
    'Pp1lf09', 'Pp1lf10', 'Pp1lf11', 'Pp1lf12', 'Pp1lf13', 'Pp1lf14', 'Pp1lf15', 'Pp1lf16',
};
extern const u64 lbl_8048EEA0[8] = {
    'Pp1lfk01', 'Pp1lfk02', 'Pp1lfk03', 'Pp1lfk04', 'Pp1lfk05', 'Pp1lfk06', 'Pp1lfk07', 'Pp1lfk08',
};
extern const u64 lbl_8048EEE0[8] = {
    'Pp1lfk09', 'Pp1lfk10', 'Pp1lfk11', 'Pp1lfk12', 'Pp1lfk13', 'Pp1lfk14', 'Pp1lfk15', 'Pp1lfk16',
};

// Pane tags, one per player
extern const u64 lbl_8048EF20[4] = { 'P11st02', 'P21st02', 'P31st02', 'P41st02' };
extern const u64 lbl_8048EF40[4] = { 'P11st01', 'P21st01', 'P31st01', 'P41st01' };
extern const u64 lbl_8048EF60[4] = { 'Pp1ra02', 'Pp2ra02', 'Pp3ra02', 'Pp4ra02' };
extern const u64 lbl_8048EF80[4] = { 'Pp1ra01', 'Pp2ra01', 'Pp3ra01', 'Pp4ra01' };
extern const u64 lbl_8048EFA0[4] = { 'Ndata01', 'Ndata04', 'Ndata07', 'Ndata10' };
extern const u64 lbl_8048EFC0[4] = { 'Ndata20', 'Ndata21', 'Ndata22', 'Ndata23' };
extern const u64 lbl_8048EFE0[4] = { 'Pp1noi02', 'Pp1noi03', 'Pp3noi02', 'Pp4noi02' };
extern const u64 lbl_8048F000[4] = { 'Pp1noi01', 'Pp1noi04', 'Pp3noi01', 'Pp4noi01' };
extern const u64 lbl_8048F020[4] = { 'Pp1iib03', 'Pp2iib03', 'Pp3iib03', 'Pp4iib03' };
extern const u64 lbl_8048F040[4] = { 'Ndata03', 'Ndata06', 'Ndata09', 'Ndata12' };
extern const u64 lbl_8048F060[4] = { 'Ndata02', 'Ndata05', 'Ndata08', 'Ndata11' };
extern const u64 lbl_8048F080[4][4] = {
    { 'Pp1nm04', 'Pp2nm04', 'Pp3nm04', 'Pp4nm04' },
    { 'Pp1nm03', 'Pp2nm03', 'Pp3nm03', 'Pp4nm03' },
    { 'Pp1nm02', 'Pp2nm02', 'Pp3nm02', 'Pp4nm02' },
    { 'Pp1nm01', 'Pp2nm01', 'Pp3nm01', 'Pp4nm01' },
};
extern const u64 lbl_8048F100[3] = { 'Php1mb03', 'Php1mb01', 'Php1mb01' };
extern const u64 lbl_8048F118[4] = { 'Php1m04', 'Php1m03', 'Php1m02', 'Php1m01' };
extern const u64 lbl_8048F138[4] = { 'Php1nm04', 'Php1nm03', 'Php1nm02', 'Php1nm01' };
extern const u64 lbl_8048F158[6] = { 'Ptk01', 'Pt01', 'Ptk02', 'Pt02', 'Ptim01', 'Ptim02' };

// Centers of the ten screen slots
extern const f32 lbl_8048F188[10] = {
    102.5f, 502.5f, 102.5f, 502.5f, 302.5f, 302.5f, 102.5f, 102.5f, 502.5f, 502.5f,
};
extern const f32 lbl_8048F1B0[10] = {
    60.0f, 60.0f, 420.0f, 420.0f, 60.0f, 420.0f, 180.0f, 300.0f, 180.0f, 300.0f,
};
// Slots in the order each player tries them
extern const u8 lbl_8048F1D8[4][10] = {
    { 0, 1, 2, 3, 4, 6, 7, 5, 8, 9 },
    { 1, 3, 0, 2, 4, 8, 9, 5, 6, 7 },
    { 2, 0, 3, 1, 5, 7, 6, 4, 9, 8 },
    { 3, 2, 1, 0, 5, 9, 8, 4, 7, 6 },
};

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AED0;

u8 fn_8022C8EC(s32 player);
s32 fn_8023DE58(s32 player);    // the player's layer
Vec3f* fn_8023E724(s32 player); // the player's position
void fn_8030C5F0(UnkCamera* self, const Vec3f* pos, u8 useScissor, u8 normalized, Vec3f* out);
u8 fn_8043DF24(void* self, f32 centerX, f32 centerY, f32 x, f32 y, f32 margin); // FALSE if x, y is in the slot
}

static inline BOOL isPlayerBitSet(s32 index) {
    return (lbl_8053AAF8->unk_0x82 & (u8)(1 << index)) ? TRUE : FALSE;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8042165C(UnkScreen_80421A34* self) {
    for (s32 i = 0; i < 4; i++) {
        self->mUsedSlots[i] = 0;
    }

    for (s32 i = 0; i < 4; i++) {
        if (isPlayerBitSet(i) && !fn_8022C8EC(i)) {
            for (s32 j = 0; j < 4; j++) {
                if (j != i) {
                    self->mUsedSlots[j] |= (u16)(1 << i);
                }
            }
            if (fn_8023DE58(i) < 8) {
                Vec3f screenPos;

                fn_8030C5F0(lbl_8053AB10->unk_0x24, fn_8023E724(i), 0, 0, &screenPos);
                for (s32 slot = 0; slot < 10; slot++) {
                    if (!fn_8043DF24(lbl_8053AED0, lbl_8048F188[slot], lbl_8048F1B0[slot], screenPos.x, screenPos.y,
                                     0.0f)) {
                        for (s32 j = 0; j < 4; j++) {
                            self->mUsedSlots[j] |= (u16)(1 << slot);
                        }
                    }
                }
            }
        }
        if (self->mSlot[i] != 0xFF) {
            for (s32 j = 0; j < 4; j++) {
                if (j != i) {
                    self->mUsedSlots[j] |= (u16)(1 << self->mSlot[i]);
                }
            }
        }
    }

    for (s32 i = 0; i < 4; i++) {
        if ((lbl_8053AAF8->unk_0x82 & (u8)(1 << i)) && !fn_8022C8EC(i) && fn_8023DE58(i) < 8) {
            for (s32 j = 0; j < 10; j++) {
                if (!(self->mUsedSlots[i] & (u16)(1 << lbl_8048F1D8[i][j]))) {
                    if (self->mLastSlot[i] != lbl_8048F1D8[i][j] && self->mSlot[i] == 0xFF) {
                        self->mSlot[i] = lbl_8048F1D8[i][j];
                        self->mSlotTimer[i] = 0;
                        for (s32 k = 0; k < 4; k++) {
                            self->mUsedSlots[k] |= (u16)(1 << self->mSlot[i]);
                        }
                    }
                    break;
                }
            }

            if (self->mSlot[i] != 0xFF) {
                self->mSlotTimer[i]++;
                if (self->mSlotTimer[i] >= 60) {
                    self->mLastSlot[i] = self->mSlot[i];
                    self->mSlot[i] = 0xFF;
                }
            } else if (self->mSlotTimer[i] != 0) {
                self->mSlotTimer[i]++;
                if (self->mSlotTimer[i] >= 120) {
                    self->mSlotTimer[i] = 0;
                }
            }
        }
    }
}
#pragma cplusplus reset
