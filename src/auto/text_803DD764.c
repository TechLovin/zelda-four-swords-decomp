// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct DVDFileInfo {
    /* 0x00 */ u8 unk_0x0[0x30];
    /* 0x30 */ u32 startAddr;
    /* 0x34 */ u32 length;
    /* 0x38 */ void* callback;
} DVDFileInfo; // size 0x3C

typedef struct JAISoundID {
    /* 0x0 */ u32 mId;
} JAISoundID; // size 0x4

typedef struct ResetData {
    /* 0x00 */ u8 unk_0x0[4][8];
} ResetData; // size 0x20

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x216];
    /* 0x216 */ union {
        u8 unk_0x216[0x20]; // kept at 0x80700000 across a reset
        ResetData mResetData;
    };
    /* 0x236 */ u8 unk_0x236[0x11E];
} UnkStruct_80529DEC; // size 0x354

typedef struct UnkStruct_803DD764 {
    /* 0x00 */ u8 unk_0x0[0x7C];
    /* 0x7C */ f32 mAlpha;
    /* 0x80 */ u8 unk_0x80[0x18];
    /* 0x98 */ s16 mTimer;
} UnkStruct_803DD764;

extern const char lbl_80477898[]; // "/DOL/framework.dol"
extern UnkStruct_80529DEC lbl_80529DEC;
extern void* lbl_8053ACA8;
extern void* lbl_8053AF80;
extern const f32 lbl_8054360C; // 10.0f
extern const f32 lbl_80543610; // 255.0f

void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu);
BOOL __PADDisableRecalibration(BOOL disable);
void fn_80043CA8(void* start, void* end);                     // OSSetSaveRegion
u32 fn_800440D8(u32 dolOffset);                               // __OSSetBootDol-like: sets bootThisDol
BOOL fn_80048474(const char* fileName, DVDFileInfo* fileInfo); // DVDOpen
void fn_802B1558(void* self);
u8 fn_80457F80(void* self, JAISoundID* id, s8 index);

static inline void saveResetData(void) {
    int i;
    int j;
    int index = 0;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            ((u8*)0x80700000)[index] = lbl_80529DEC.unk_0x216[index];
            index++;
        }
    }
}

void fn_803DD764(UnkStruct_803DD764* self) {
    DVDFileInfo fileInfo;
    JAISoundID soundId;
    int i;
    int j;
    int index;

    self->mAlpha += 10.0f;
    if (self->mAlpha >= 255.0f) {
        self->mAlpha = 255.0f;
        soundId.mId = 11;
        if (fn_80457F80(lbl_8053AF80, &soundId, -2)) {
            if (--self->mTimer <= 0 && fn_80048474(lbl_80477898, &fileInfo) == TRUE) {
                index = 0;
                for (i = 0; i < 4; i++) {
                    for (j = 0; j < 8; j++, index++) {
                        *(u8*)(0x80700000 + index) = lbl_80529DEC.unk_0x216[index];
                    }
                }
                fn_80043CA8((void*)0x80700000, (void*)0x8070001F);
                __PADDisableRecalibration(TRUE);
                fn_802B1558(lbl_8053ACA8);
                fn_800440D8(fileInfo.startAddr);
                OSResetSystem(0, 0, FALSE);
            }
        }
    }
}
