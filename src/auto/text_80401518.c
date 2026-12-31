// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x250];
    /* 0x250 */ u8 unk_0x250;
    /* 0x251 */ u8 unk_0x251[0x103];
} UnkStruct_80529DEC; // size 0x354

typedef struct UnkStruct_802B1D98 UnkStruct_802B1D98;

s32 DVDGetDriveStatus(void);
void fn_802B1BE0(UnkStruct_802B1D98* self, s32 reset, u32 resetCode, BOOL forceMenu);
u8 fn_802B1DCC(UnkStruct_802B1D98* self);
void fn_802B1DE8(UnkStruct_802B1D98* self);
void fn_80401318(void* self, s32 driveStatus);

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_802B1D98* lbl_8053ACA8;
extern BOOL lbl_8053ADE0; // a drive error is being shown
extern s8 lbl_8053ADE4;   // init guard of lbl_8053ADE0

BOOL fn_80401518(void* self) {
    s32 driveStatus;

    if (!lbl_8053ADE4) {
        lbl_8053ADE0 = FALSE;
        lbl_8053ADE4 = TRUE;
    }

    driveStatus = DVDGetDriveStatus();
    if (driveStatus != 0 && driveStatus != 1) {
        lbl_8053ADE0 = TRUE;
    }

    if (lbl_8053ADE0) {
        if (driveStatus == 0) {
            lbl_8053ADE0 = FALSE;
        } else if (DVDGetDriveStatus() != -1 && fn_802B1DCC(lbl_8053ACA8)) {
            fn_802B1DE8(lbl_8053ACA8);
            fn_802B1BE0(lbl_8053ACA8, 1, 0x80000000, FALSE);
        } else {
            fn_80401318(self, driveStatus);
        }
    }

    if (lbl_8053ADE0 == TRUE) {
        lbl_80529DEC.unk_0x250 = 1;
    }
    return lbl_8053ADE0;
}
