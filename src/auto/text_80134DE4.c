// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* JUTGamePad::CRumble */
typedef struct CRumble {
    /* 0x00 */ u32 mFrame;
    /* 0x04 */ u32 mLength;
    /* 0x08 */ u8* mData;
    /* 0x0C */ u32 mFrameCount;
    /* 0x10 */ u32 unk_0x10;
} CRumble; // size 0x14

typedef struct JUTGamePad {
    /* 0x00 */ u8 unk_0x00[0x68];
    /* 0x68 */ CRumble mRumble;
    /* 0x7C */ s16 mPortNum;
} JUTGamePad;

typedef struct UnkStruct_80134DE4 {
    /* 0x000 */ u8 unk_0x000[0x108];
    /* 0x108 */ s32 unk_0x108; // rumble frames left
    /* 0x10C */ s32 unk_0x10C; // playing a pattern
} UnkStruct_80134DE4;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x246];
    /* 0x246 */ u8 unk_0x246; // rumble enabled
    /* 0x247 */ u8 unk_0x247[0x354 - 0x247];
} UnkStruct_80529DEC; // size 0x354

extern const char lbl_8046538C[], lbl_80465398[], lbl_804653A4[], lbl_804653B0[];
extern const char lbl_804653BC[], lbl_804653C8[], lbl_804653D4[], lbl_804653E0[];
extern const char lbl_804653EC[], lbl_804653F8[], lbl_80465404[], lbl_80465410[];
extern const char lbl_8046541C[], lbl_80465428[], lbl_80465434[], lbl_80465440[];
extern const char lbl_8046544C[], lbl_80465458[], lbl_80465464[], lbl_80465470[];
extern const char lbl_8046547C[], lbl_80465488[], lbl_80465494[], lbl_804654A0[];
extern const char lbl_804654AC[], lbl_804654B8[], lbl_804654C4[], lbl_804654D0[];
extern const char lbl_804654DC[], lbl_804654E8[], lbl_804654F4[], lbl_80465500[];
extern const char lbl_8046550C[], lbl_80465518[], lbl_80465524[], lbl_80465530[];
extern const char lbl_8046553C[], lbl_80465548[], lbl_80465554[], lbl_80465560[];
extern const char lbl_8046556C[], lbl_80465578[], lbl_80465584[], lbl_80465590[];
extern const char lbl_8046559C[], lbl_804655A8[], lbl_804655B4[], lbl_804655C0[];
extern const char lbl_804655CC[], lbl_804655D8[], lbl_804655E4[], lbl_804655F0[];

// Archive names, the first one is "boss010.arc".
const char* lbl_8049ED88[52] = {
    lbl_8046538C, lbl_80465398, lbl_804653A4, lbl_804653B0,
    lbl_804653BC, lbl_804653C8, lbl_804653D4, lbl_804653E0,
    lbl_804653EC, lbl_804653F8, lbl_80465404, lbl_80465410,
    lbl_8046541C, lbl_80465428, lbl_80465434, lbl_80465440,
    lbl_8046544C, lbl_80465458, lbl_80465464, lbl_80465470,
    lbl_8046547C, lbl_80465488, lbl_80465494, lbl_804654A0,
    lbl_804654AC, lbl_804654B8, lbl_804654C4, lbl_804654D0,
    lbl_804654DC, lbl_804654E8, lbl_804654F4, lbl_80465500,
    lbl_8046550C, lbl_80465518, lbl_80465524, lbl_80465530,
    lbl_8046553C, lbl_80465548, lbl_80465554, lbl_80465560,
    lbl_8046556C, lbl_80465578, lbl_80465584, lbl_80465590,
    lbl_8046559C, lbl_804655A8, lbl_804655B4, lbl_804655C0,
    lbl_804655CC, lbl_804655D8, lbl_804655E4, lbl_804655F0,
};

extern UnkStruct_80529DEC lbl_80529DEC;

// Rumble patterns: u16 frame count, u16 repeat frame, then one bit per frame.
u8 lbl_8049EE58[0x88] = {
    0x04, 0x1A, 0x00, 0x00, 0x02, 0x02, 0x08, 0x21, 0x10, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x88,
    0x88, 0x88, 0x42, 0x04, 0x02, 0x00, 0x20, 0x10, 0x08, 0x22, 0x25, 0x2A, 0xAA, 0xAA, 0xAB, 0x55,
    0x6A, 0xB5, 0x55, 0x55, 0x55, 0x55, 0x52, 0xAA, 0xB7, 0x77, 0xBD, 0xEF, 0xBF, 0x7F, 0xBF, 0xFD,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xDF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFD, 0xFF, 0xBF, 0x7B, 0xDD, 0xB6, 0xAA, 0xA5, 0x52, 0xAA, 0xAA, 0xAA, 0xAA,
    0xB5, 0xB5, 0xB6, 0xDA, 0xDD, 0xB6, 0xDB, 0x6D, 0xB5, 0xAA, 0xA5, 0x24, 0x92, 0x25, 0x29, 0x56,
    0xAD, 0xAD, 0x6D, 0x55, 0x52, 0x89, 0x24, 0x94, 0x92, 0x94, 0xAB, 0x55, 0x54, 0x92, 0x49, 0x29,
    0x25, 0x29, 0x25, 0x24, 0x89, 0x24, 0x48, 0x88, 0x88, 0x88, 0x89, 0x25, 0x25, 0x24, 0x92, 0x48,
    0x84, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
u8 lbl_8049EEE0[0x10] = {
    0x00, 0x5B, 0x00, 0x00, 0x81, 0x02, 0x04, 0x10, 0x20, 0x10, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
};
u8 lbl_8049EEF0[0x10] = {
    0x00, 0x5B, 0x00, 0x08, 0x89, 0x12, 0x44, 0x91, 0x10, 0x84, 0x08, 0x04, 0x00, 0x00, 0x00, 0x00,
};
u8 lbl_8049EF00[0x10] = {
    0x00, 0x5B, 0x00, 0x22, 0x4A, 0x52, 0x94, 0xA4, 0x92, 0x22, 0x10, 0x20, 0x02, 0x00, 0x00, 0x00,
};
u8 lbl_8049EF10[0x10] = {
    0x00, 0x5B, 0x00, 0x10, 0x92, 0x4A, 0x52, 0x94, 0xA4, 0x88, 0x84, 0x10, 0x00, 0x40, 0x00, 0x00,
};

void fn_8008E1FC(CRumble* self, u8* data, s32 rumble, u32 length); /* JUTGamePad::CRumble::startPatternedRumble */
JUTGamePad* fn_8008E328(s32 port);                                 /* JUTGamePad::getGamePad */

void fn_80134DE4(UnkStruct_80134DE4* self, s32 arg1, s32 arg2) {
    JUTGamePad* pad;

    if (lbl_80529DEC.unk_0x246 != 0) {
        pad = fn_8008E328(0);
        self->unk_0x10C = 0;
        if (arg1 == 1) {
            self->unk_0x108 = 30;
        } else if (arg1 == 2) {
            self->unk_0x108 = 60;
        } else if (arg1 == 3) {
            self->unk_0x108 = 90;
        } else if (arg1 == 4) {
            self->unk_0x108 = 120;
        } else if (arg1 == 5) {
            fn_8008E1FC(&pad->mRumble, lbl_8049EE58, 0, 60);
            self->unk_0x10C = 1;
            self->unk_0x108 = 1050;
        } else if (arg1 == 6) {
            fn_8008E1FC(&pad->mRumble, lbl_8049EEE0, 0, 60);
            self->unk_0x10C = 1;
            self->unk_0x108 = 91;
        } else if (arg1 == 7) {
            fn_8008E1FC(&pad->mRumble, lbl_8049EEF0, 0, 60);
            self->unk_0x10C = 1;
            self->unk_0x108 = 91;
        } else if (arg1 == 8) {
            fn_8008E1FC(&pad->mRumble, lbl_8049EF00, 0, 60);
            self->unk_0x10C = 1;
            self->unk_0x108 = 91;
        } else if (arg1 == 9) {
            fn_8008E1FC(&pad->mRumble, lbl_8049EF10, 0, 60);
            self->unk_0x10C = 1;
            self->unk_0x108 = 91;
        } else if (arg1 == 10) {
            s32 frames = arg2;

            if (arg2 == 0) {
                frames = 120;
            }
            self->unk_0x108 = frames;
        } else {
            self->unk_0x108 = arg1;
        }
    }
}
