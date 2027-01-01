// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8011921C {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
    /* 0x2 */ u8 unk_0x2;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8; // frame counter
} UnkClass_8011921C;

typedef struct UnkActor_80112C9C {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 unk_0x234; // which of the six actors this is
    /* 0x238 */ u32 mState;
    /* 0x23C */ s32 unk_0x23C;
} UnkActor_80112C9C;

typedef struct UnkAnimFrame {
    /* 0x0 */ s16 mIndex;
    /* 0x2 */ s16 mDuration;
} UnkAnimFrame;

// Animation sequences, ended by -1.
const UnkAnimFrame lbl_80464678[] = { { 0, 9 }, { 1, 9 }, { 2, 9 }, { 3, 9 }, { 4, 9 }, { 5, 9 }, { -1, -1 } };
const UnkAnimFrame lbl_80464694[] = { { 8, 5 }, { 21, 6 }, { 22, 6 }, { 23, 60 }, { -1, -1 } };
const UnkAnimFrame lbl_804646A8[] = { { 8, 9 }, { 12, 9 }, { 13, 40 }, { -1, -1 } };
const UnkAnimFrame lbl_804646B8[] = { { 14, 9 }, { 15, 9 }, { 16, 9 }, { 17, 9 }, { 18, 9 }, { 19, 9 }, { -1, -1 } };
const UnkAnimFrame lbl_804646D4[] = { { 8, 6 }, { 20, 9 }, { 14, 9 }, { -1, -1 } };
const UnkAnimFrame lbl_804646E4[] = { { 8, 1 }, { 10, 30 }, { 11, 10 }, { -1, -1 } };
const UnkAnimFrame lbl_804646F4[] = { { 19, 9 }, { 20, 9 }, { 8, 40 }, { -1, -1 } };

const s32 lbl_80464704[6] = { 0x199, 0x1E7, 0x17F, 0x201, 0x1CD, 0x1B3 }; // base sprite index of each actor

// Frame each state starts at.
const s32 lbl_8046471C[16] = {
    0, 0, 0, 630, 690, 1150, 1900, 2110, 2120, 2620, 2800, 3230, 3420, 3430, 3620, 0,
};

// Delay of each actor in states 3, 12 and 9.
const s32 lbl_8046475C[6] = { 10, 30, 50, 0, 20, 40 };
const s32 lbl_80464774[6] = { 20, 55, 75, 0, 40, 65 };
const s32 lbl_8046478C[6] = { 5, 10, 0, 0, 15, 20 };

UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_80112654(UnkActor_80112C9C* self, u32 state);

// Enters the state that starts at this frame, if any.
static inline void UnkActor_updateState(UnkActor_80112C9C* self, s32 frame) {
    if (frame == lbl_8046471C[2]) {
        fn_80112654(self, 2);
    } else if (frame == lbl_8046471C[3] + lbl_8046475C[self->unk_0x234]) {
        fn_80112654(self, 3);
    } else if (frame == lbl_8046471C[4]) {
        fn_80112654(self, 4);
    } else if (frame == lbl_8046471C[5]) {
        fn_80112654(self, 5);
    } else if (frame == lbl_8046471C[6]) {
        fn_80112654(self, 6);
    } else if (frame == lbl_8046471C[7]) {
        fn_80112654(self, 7);
    } else if (frame == lbl_8046471C[8]) {
        fn_80112654(self, 8);
    } else if (frame == lbl_8046471C[9] + lbl_8046478C[self->unk_0x234]) {
        fn_80112654(self, 9);
    } else if (frame == lbl_8046471C[10]) {
        fn_80112654(self, 10);
    } else if (frame == lbl_8046471C[11]) {
        fn_80112654(self, 11);
    } else if (frame == lbl_8046471C[12] + lbl_80464774[self->unk_0x234]) {
        fn_80112654(self, 12);
    } else if (frame == lbl_8046471C[14]) {
        fn_80112654(self, 15);
    }
}

void fn_80112C9C(UnkActor_80112C9C* self) {
    s32 frame = fn_8011921C()->unk_0x8;

    switch (self->unk_0x23C) {
    case 0:
        if (frame == lbl_8046471C[2]) {
            fn_80112654(self, 2);
        } else if (frame == lbl_8046471C[3] + lbl_8046475C[self->unk_0x234]) {
            fn_80112654(self, 3);
        } else if (frame == lbl_8046471C[4]) {
            fn_80112654(self, 4);
        } else if (frame == lbl_8046471C[5]) {
            fn_80112654(self, 5);
        } else if (frame == lbl_8046471C[6]) {
            fn_80112654(self, 6);
        } else if (frame == lbl_8046471C[7]) {
            fn_80112654(self, 7);
        } else if (frame == lbl_8046471C[8]) {
            fn_80112654(self, 8);
        } else if (frame == lbl_8046471C[9] + lbl_8046478C[self->unk_0x234]) {
            fn_80112654(self, 9);
        } else if (frame == lbl_8046471C[10]) {
            fn_80112654(self, 10);
        } else if (frame == lbl_8046471C[11]) {
            fn_80112654(self, 11);
        } else if (frame == lbl_8046471C[12] + lbl_80464774[self->unk_0x234]) {
            fn_80112654(self, 12);
        } else if (frame == lbl_8046471C[14]) {
            fn_80112654(self, 15);
        }
        break;
    }
}
