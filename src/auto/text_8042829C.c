// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* Full layout in text_804283D4.c */
typedef struct THPPlayer {
    /* 0x000 */ u8 unk_0x00[0xA0];
    /* 0x0A0 */ u8 mOpen;
    /* 0x0A1 */ u8 mState;
    /* 0x0A2 */ u8 mInternalState;
    /* 0x0A3 */ u8 unk_0xA3[0x4D];
    /* 0x0F0 */ s32 mCurVideoNumber;
    /* 0x0F4 */ s32 mCurAudioNumber;
    /* 0x0F8 */ void* mDispTextureSet;
    /* 0x0FC */ void* mPlayAudioBuffer;
    /* 0x100 */ u8 unk_0x100[0xD0];
} THPPlayer; // size 0x1D0

typedef void (*VIRetraceCallback)(u32 retraceCount);

extern THPPlayer lbl_8052AAD0;         // ActivePlayer
extern VIRetraceCallback lbl_8053AE90; // OldVIPostCallback
extern u8* lbl_8053AEAC;               // buffer of the player
extern s32 lbl_8053AEB8;               // state of the movie
extern u8 lbl_8053AEBC;                // set when the movie couldn't be opened

VIRetraceCallback fn_8004BA94(VIRetraceCallback callback); // VISetPostRetraceCallback
void fn_804283B0(void* ptr);                               // frees the player's buffer
u8 fn_80428448(void);                                      // prepares the opened movie
s32 fn_804287DC(void);                                     // state of the player
void fn_80428978(void);                                    // THPPlayerStop
BOOL fn_80428A28(void);                                    // THPPlayerPlay
s32 fn_80428C6C(void);                                     // is the player prepared?
void fn_80428CBC(u32 retraceCount);                        // PlayControl
BOOL fn_80429400(void);                                    // THPPlayerClose
void fn_8042E204(s32 arg0);
u8 fn_8042E22C(void); // has the movie open thread finished?

BOOL fn_8042829C(void) {
    if (lbl_8053AEB8 == 0) {
        if (fn_8042E22C()) {
            fn_8042E204(0);
            if (lbl_8053AEBC) {
                return FALSE;
            }
            if (!fn_80428448()) {
                return FALSE;
            }
            lbl_8053AEB8 = 1;
        }
    } else if (lbl_8053AEB8 == 1) {
        switch (fn_80428C6C()) {
            case 0:
                return FALSE;
            case 1:
                lbl_8052AAD0.mState = 1;
                lbl_8052AAD0.mInternalState = 0;
                lbl_8052AAD0.mDispTextureSet = NULL;
                lbl_8052AAD0.mPlayAudioBuffer = NULL;
                lbl_8052AAD0.mCurVideoNumber = 0;
                lbl_8052AAD0.mCurAudioNumber = 0;
                lbl_8053AE90 = fn_8004BA94(fn_80428CBC);
                fn_80428A28();
                lbl_8053AEB8 = 2;
                break;
        }
    } else if (fn_804287DC() == 5) {
        fn_80428978();
        fn_80429400();
        if (lbl_8053AEAC != NULL) {
            fn_804283B0(lbl_8053AEAC);
        }
        return FALSE;
    }
    return TRUE;
}
