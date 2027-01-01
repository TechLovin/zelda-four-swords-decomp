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
    /* 0x08 */ f32 mInitPosX;
    /* 0x0C */ f32 mInitPosY;
    /* 0x10 */ u8 unk_0x10[0x20 - 0x10];
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ s16 unk_0x22;
    /* 0x24 */ u8 unk_0x24[0x26 - 0x24];
    /* 0x26 */ s16 unk_0x26;
    /* 0x28 */ u8 mInitAlpha;
};

/* same object as in text_803CE370.c */
struct UnkStruct_803CE370 {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ J2DPane* mScreen;
    /* 0x00C */ u8 unk_0x00C[0x20 - 0xC];
    /* 0x020 */ UnkPaneAnm* unk_0x020;
    /* 0x024 */ u8 unk_0x024[0x38 - 0x24];
    /* 0x038 */ UnkPaneAnm* unk_0x038[3]; /* one per save file */
    /* 0x044 */ u8 unk_0x044[0xA4 - 0x44];
    /* 0x0A4 */ s32 unk_0x0A4; /* selected save file */
    /* 0x0A8 */ u8 unk_0x0A8[0xD8 - 0xA8];
    /* 0x0D8 */ s16 unk_0x0D8;
    /* 0x0DA */ s16 unk_0x0DA;
    /* 0x0DC */ u8 unk_0x0DC[0x110 - 0xDC];
    /* 0x110 */ u8 mState;
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 mPrevState;
    /* 0x113 */ u8 unk_0x113[0x125 - 0x113];
    /* 0x125 */ u8 mFilePaneAlpha[13];
};

/* Pane tags of the save menu, one per save file in each table */
struct UnkPaneTags_804765D0 {
    /* 0x000 */ u64 unk_0x000[0x5F0 / 8];
    /* 0x5F0 */ u64 unk_0x5F0[3];
    /* 0x608 */ u64 unk_0x608[3];
    /* 0x620 */ u64 unk_0x620[3];
    /* 0x638 */ u64 unk_0x638[3];
    /* 0x650 */ u64 unk_0x650[3];
    /* 0x668 */ u64 unk_0x668[3];
    /* 0x680 */ u64 unk_0x680[3];
    /* 0x698 */ u64 unk_0x698[3];
    /* 0x6B0 */ u64 unk_0x6B0[3];
    /* 0x6C8 */ u64 unk_0x6C8[3];
    /* 0x6E0 */ u64 unk_0x6E0[(0x750 - 0x6E0) / 8];
    /* 0x750 */ u64 unk_0x750[3];
    /* 0x768 */ u64 unk_0x768[3];
    /* 0x780 */ u64 unk_0x780[3];
};

extern "C" {
extern const UnkPaneTags_804765D0 lbl_804765D0;
extern void* lbl_8053AF80;
extern const f32 lbl_80543458;

void fn_804023D0(UnkPaneAnm* self, J2DPane* pane, u8 alpha);
void fn_80402E08(UnkPaneAnm* self, f32 x, f32 y);
void fn_80458880(void* self, u32 arg1, s8 arg2);
}

static inline void UnkStruct_803CE370_resetFileAlphas(UnkStruct_803CE370* self, s32 i) {
    fn_804023D0(self->unk_0x038[i], self->mScreen->search(lbl_804765D0.unk_0x780[i]), self->mFilePaneAlpha[0]);
    fn_804023D0(self->unk_0x038[i], self->mScreen->search(lbl_804765D0.unk_0x768[i]), self->mFilePaneAlpha[1]);
    fn_804023D0(self->unk_0x038[i], self->mScreen->search(lbl_804765D0.unk_0x750[i]), self->mFilePaneAlpha[2]);
    fn_804023D0(self->unk_0x038[i], self->mScreen->search(lbl_804765D0.unk_0x6C8[i]), self->mFilePaneAlpha[3]);
    fn_804023D0(self->unk_0x038[i], self->mScreen->search(lbl_804765D0.unk_0x6B0[i]), self->mFilePaneAlpha[4]);
    fn_804023D0(self->unk_0x038[i], self->mScreen->search(lbl_804765D0.unk_0x698[i]), self->mFilePaneAlpha[5]);
    fn_804023D0(self->unk_0x038[i], self->mScreen->search(lbl_804765D0.unk_0x680[i]), self->mFilePaneAlpha[6]);
    fn_804023D0(self->unk_0x038[i], self->mScreen->search(lbl_804765D0.unk_0x668[i]), self->mFilePaneAlpha[7]);
    fn_804023D0(self->unk_0x038[i], self->mScreen->search(lbl_804765D0.unk_0x650[i]), self->mFilePaneAlpha[8]);
    fn_804023D0(self->unk_0x038[i], self->mScreen->search(lbl_804765D0.unk_0x638[i]), self->mFilePaneAlpha[9]);
    fn_804023D0(self->unk_0x038[i], self->mScreen->search(lbl_804765D0.unk_0x620[i]), self->mFilePaneAlpha[10]);
    fn_804023D0(self->unk_0x038[i], self->mScreen->search(lbl_804765D0.unk_0x608[i]), self->mFilePaneAlpha[11]);
    fn_804023D0(self->unk_0x038[i], self->mScreen->search(lbl_804765D0.unk_0x5F0[i]), self->mFilePaneAlpha[12]);
}
#pragma cplusplus reset
