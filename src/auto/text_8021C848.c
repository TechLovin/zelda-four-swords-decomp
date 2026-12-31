/* Functions from 0x8021C848 to 0x8021CBC0, found by decomp-toolkit. */
#include "common.h"

/* Steps through one of three frame sequences: 1, 7 or 2 frames long, in four variants each. */
typedef struct UnkStruct_8021CBA0 {
    /* 0x00 */ s32 unk_0x00; /* sequence type, 0-2 */
    /* 0x04 */ s32 unk_0x04; /* current value from the sequence */
    /* 0x08 */ s32 unk_0x08; /* frame index */
    /* 0x0C */ s32 unk_0x0C; /* time spent on this frame */
    /* 0x10 */ s32 unk_0x10; /* variant, 0-3 */
    /* 0x14 */ u8 unk_0x14;  /* finished */
} UnkStruct_8021CBA0;

/* frame durations of types 0, 1 and 2 */
static const s32 lbl_8053FD20[1] = { 3 };
static const s32 lbl_8046A688[7] = { 5, 4, 4, 4, 4, 4, 5 };
static const s32 lbl_8053FD24[2] = { 3, 4 };

/* frame values of types 0, 1 and 2, by variant */
static const s32 lbl_8046A6A4[4][1] = { { 0xF1 }, { 0xF9 }, { 0x101 }, { 0x109 } };
static const s32 lbl_8046A6B4[4][7] = {
    { 0xF2, 0xF7, 0xF6, 0xF5, 0xF4, 0xF3, 0xF2 },
    { 0xFA, 0xFF, 0xFE, 0xFD, 0xFC, 0xFB, 0xFA },
    { 0x102, 0x107, 0x106, 0x105, 0x104, 0x103, 0x102 },
    { 0x10A, 0x10F, 0x10E, 0x10D, 0x10C, 0x10B, 0x10A },
};
static const s32 lbl_8046A724[4][2] = { { 0xF1, 0x3C }, { 0xF9, 0x3D }, { 0x101, 0x3E }, { 0x109, 0x3F } };

static inline s32 getFrameCount(const UnkStruct_8021CBA0* self) {
    s32 count = 0;

    switch (self->unk_0x00) {
    case 0:
        count = 1;
        break;
    case 1:
        count = 7;
        break;
    case 2:
        count = 2;
        break;
    }
    return count;
}

static inline const s32* getFrameDurations(const UnkStruct_8021CBA0* self) {
    const s32* durations = NULL;

    switch (self->unk_0x00) {
    case 0:
        durations = lbl_8053FD20;
        break;
    case 1:
        durations = lbl_8046A688;
        break;
    case 2:
        durations = lbl_8053FD24;
        break;
    }
    return durations;
}

static inline s32 getFrameValue(const UnkStruct_8021CBA0* self) {
    s32 value = 0;

    switch (self->unk_0x00) {
    case 0:
        value = lbl_8046A6A4[self->unk_0x10][self->unk_0x08];
        break;
    case 1:
        value = lbl_8046A6B4[self->unk_0x10][self->unk_0x08];
        break;
    case 2:
        value = lbl_8046A724[self->unk_0x10][self->unk_0x08];
        break;
    }
    return value;
}

u8 fn_8021C848(UnkStruct_8021CBA0* self) {
    if (self->unk_0x14 == 0) {
        s32 count = getFrameCount(self);

        self->unk_0x0C++;
        if (self->unk_0x0C >= getFrameDurations(self)[self->unk_0x08]) {
            self->unk_0x0C = 0;
            self->unk_0x08++;
            if (self->unk_0x08 >= count) {
                self->unk_0x08--;
                self->unk_0x14 = 1;
            }
        }
    }
    self->unk_0x04 = getFrameValue(self);
    return self->unk_0x14;
}

void fn_8021C9C4(UnkStruct_8021CBA0* self, s32 variant) {
    self->unk_0x10 = variant;
    self->unk_0x00 = 0;
    self->unk_0x08 = 0;
    self->unk_0x0C = 0;
    self->unk_0x14 = 0;
    self->unk_0x04 = getFrameValue(self);
}

void fn_8021CA70(UnkStruct_8021CBA0* self, s32 type) {
    self->unk_0x00 = type;
    self->unk_0x08 = 0;
    self->unk_0x0C = 0;
    self->unk_0x14 = 0;
    self->unk_0x04 = getFrameValue(self);
}

s32 fn_8021CB18(const UnkStruct_8021CBA0* self) {
    s32 total = 0;
    int i;

    switch (self->unk_0x00) {
    case 0:
        for (i = 0; i < 1; i++) {
            total += lbl_8053FD20[i];
        }
        break;
    case 1:
        for (i = 0; i < 7; i++) {
            total += lbl_8046A688[i];
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            total += lbl_8053FD24[i];
        }
        break;
    }
    return total;
}

void fn_8021CBA0(UnkStruct_8021CBA0* self) {
    self->unk_0x00 = 0;
    self->unk_0x04 = 0;
    self->unk_0x08 = 0;
    self->unk_0x0C = 0;
    self->unk_0x10 = 0;
    self->unk_0x14 = 0;
}

