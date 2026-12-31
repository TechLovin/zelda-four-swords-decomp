// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct THPTextureSet {
    /* 0x0 */ u8* mYTexture;
    /* 0x4 */ u8* mUTexture;
    /* 0x8 */ u8* mVTexture;
    /* 0xC */ s32 mFrameNumber;
} THPTextureSet; // size 0x10

/* Full layout in text_804283D4.c */
typedef struct THPPlayer {
    /* 0x000 */ u8 unk_0x00[0x50];
    /* 0x050 */ u32 mNumFrames;
    /* 0x054 */ u8 unk_0x54[0x4C];
    /* 0x0A0 */ u8 mOpen;
    /* 0x0A1 */ u8 mState;
    /* 0x0A2 */ u8 unk_0xA2[0x1E];
    /* 0x0C0 */ s32 mInitReadFrame;
    /* 0x0C4 */ u8 unk_0xC4[0x34];
    /* 0x0F8 */ THPTextureSet* mDispTextureSet;
    /* 0x0FC */ u8 unk_0xFC[0xD4];
} THPPlayer; // size 0x1D0

extern u8 lbl_8053AEBD;
extern THPPlayer lbl_8052AAD0; // ActivePlayer

s32 fn_804287DC(void); // state of the player
u32 fn_804287EC(void); // number of frames of the open movie

s32 fn_80428134(void) {
    u32 frame;
    u32 numFrames;
    u32 lastFrame;

    if (lbl_8053AEBD || fn_804287DC() == 5) {
        return 0;
    }

    if (lbl_8052AAD0.mOpen && lbl_8052AAD0.mDispTextureSet != NULL) {
        frame = (lbl_8052AAD0.mDispTextureSet->mFrameNumber + lbl_8052AAD0.mInitReadFrame) % lbl_8052AAD0.mNumFrames;
    } else {
        return -1;
    }

    numFrames = fn_804287EC();
    if (numFrames == 0) {
        return 0;
    }
    if (numFrames <= 1) {
        return 0;
    }

    lastFrame = numFrames - 1;
    return frame >= lastFrame ? 0 : lastFrame - frame;
}
