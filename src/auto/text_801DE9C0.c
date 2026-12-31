// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct JUTProcBarTime {
    /* 0x00 */ u32 mTick;
    /* 0x04 */ u32 mCost;
    /* 0x08 */ u32 mMaxCost;
    /* 0x0C */ u32 unk_0x0C;
    /* 0x10 */ u8 mR;
    /* 0x11 */ u8 mG;
    /* 0x12 */ u8 mB;
} JUTProcBarTime;
typedef struct JUTProcBar {
    /* 0x000 */ JUTProcBarTime mIdle;
    /* 0x014 */ JUTProcBarTime mGp;
    /* 0x028 */ JUTProcBarTime mCpu;
    /* 0x03C */ JUTProcBarTime mGpWait;
    /* 0x050 */ JUTProcBarTime mWholeLoop;
    /* 0x064 */ JUTProcBarTime mUsers[8];
    /* 0x104 */ s32 mCostFrame;
    /* 0x108 */ u32 unk_0x108;
    /* 0x10C */ u8 mVisible;
    /* 0x110 */ s32 unk_0x110;
    /* 0x114 */ s32 mBarWidth;
    /* 0x118 */ s32 mPosX;
    /* 0x11C */ s32 mPosY;
    /* 0x120 */ s32 mWidth;
    /* 0x124 */ s32 mUserPosition;
    /* 0x128 */ s32 unk_0x128;
    /* 0x12C */ void* mWatchHeap;
    /* 0x130 */ u8 mHeapBarVisible;
} JUTProcBar;


void fn_801CE2BC(JUTProcBar* self);
void fn_8021835C(JUTProcBar* self);
void fn_801DE9C0(JUTProcBar* self) {
    fn_801CE2BC(self);
    fn_8021835C(self);
}
