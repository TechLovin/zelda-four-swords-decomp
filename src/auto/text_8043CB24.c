// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

#define NUMBER_MAX 10
#define DIGIT_MAX 5
#define DIGIT_NONE 0xFF

// Numbers queued for drawing (names are inferred).
typedef struct UnkClass_8053AED0 {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ f32 mNumberX[NUMBER_MAX];
    /* 0x140 */ f32 mNumberY[NUMBER_MAX];
    /* 0x168 */ f32 mNumberScale[NUMBER_MAX];
    /* 0x190 */ u8 unk_0x190[0x1F4 - 0x190];
    /* 0x1F4 */ u8 mDigits[DIGIT_MAX][NUMBER_MAX];
    /* 0x226 */ u8 mDigitCount[NUMBER_MAX];
    /* 0x230 */ u8 unk_0x230[NUMBER_MAX];
    /* 0x23A */ u8 mNumberColor[NUMBER_MAX];
    /* 0x244 */ u8 mNumberAlpha[NUMBER_MAX];
    /* 0x24E */ u8 unk_0x24E[0x252 - 0x24E];
    /* 0x252 */ u8 mNumberCount;
} UnkClass_8053AED0;

extern const f32 lbl_80543CB8; // 0.5f
extern const f32 lbl_80543CBC;
extern const f32 lbl_80543CC0;

BOOL fn_8043CB24(UnkClass_8053AED0* self, s32 value, f32 x, f32 y, f32 scale, u8 alpha, u8 color, u8 digits, u8 showZeros);

static inline s32 powerOfTen(s32 exponent) {
    s32 result = 1;
    s32 i;

    for (i = 0; i < exponent; i++) {
        result *= 10;
    }
    return result;
}

BOOL fn_8043CB24(UnkClass_8053AED0* self, s32 value, f32 x, f32 y, f32 scale, u8 alpha, u8 color, u8 digits, u8 showZeros) {
    if (self->mNumberCount < NUMBER_MAX) {
        s32 i;
        s32 divisor = 1;
        u8 isStarted = FALSE;

        self->mNumberX[self->mNumberCount] = x - 0.5f * (19.0f * (digits % 2) * scale) - 16.0f * (digits >> 1) * scale;
        self->mNumberY[self->mNumberCount] = y - 0.5f * (19.0f * scale);
        self->mNumberScale[self->mNumberCount] = scale;
        self->mNumberAlpha[self->mNumberCount] = alpha;
        self->mDigitCount[self->mNumberCount] = digits;
        for (i = 0; i < DIGIT_MAX; i++) {
            self->mDigits[i][self->mNumberCount] = DIGIT_NONE;
        }
        if (showZeros) {
            isStarted = TRUE;
        }
        for (i = 0; i < digits; i++) {
            divisor *= 10;
        }
        if (value > divisor - 1) {
            value = divisor - 1;
        }
        if (value < 0) {
            value = 0;
        }
        divisor /= 10;
        for (i = 0; i < digits - 1; i++) {
            s32 digit = value / divisor;
            value %= divisor;
            if (!isStarted && digit == 0) {
                self->mDigits[i][self->mNumberCount] = DIGIT_NONE;
            } else {
                if (!isStarted) {
                    isStarted = TRUE;
                }
                self->mDigits[i][self->mNumberCount] = digit;
            }
            divisor /= 10;
        }
        self->mDigits[digits - 1][self->mNumberCount] = value;
        if (color > 5) {
            color = 5;
        }
        self->mNumberColor[self->mNumberCount] = color;
        self->mNumberCount++;
        return TRUE;
    }
    return FALSE;
}
