// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkTimer {
    /* 0x0 */ u8 unk_0x0;
    /* 0x4 */ s32 frames;
    /* 0x8 */ u8 seconds;
    /* 0x9 */ u8 hundredths;
} UnkTimer; // size 0xC

extern const f32 lbl_8053F6F0; /* 1.0f / 60.0f */
extern const f32 lbl_8053F6F4; /* 0.5f */
extern const f32 lbl_8053F6F8; /* -0.5f */
extern const f32 lbl_8053F6FC; /* 0.0f */
extern const f32 lbl_8053F708; /* 1.0f */
extern const f32 lbl_8053F70C; /* 100.0f */

static inline s32 roundToInt(f32 value) {
    return value + (value > lbl_8053F6FC ? lbl_8053F6F4 : lbl_8053F6F8);
}

static inline u8 minU8(u8 value, u8 max) {
    return value > max ? max : value;
}
