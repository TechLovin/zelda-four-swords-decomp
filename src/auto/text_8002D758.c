// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_8052E318 {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ f32 unk_0x8;
    /* 0x0C */ f32 unk_0xC;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ s16 unk_0x14;
    /* 0x16 */ s16 unk_0x16;
} UnkStruct_8052E318; // size 0x18

extern UnkStruct_8052E318 lbl_8052E318;
extern const f32 lbl_8053B138; // 0.0f
extern const f32 lbl_8053B13C; // 1.0f

// Static initialiser: sets the global struct's default values.
void fn_8002D758(void) {
    lbl_8052E318.unk_0x0 = 0;
    lbl_8052E318.unk_0x4 = 1;
    lbl_8052E318.unk_0x8 = lbl_8053B138;
    lbl_8052E318.unk_0xC = lbl_8053B138;
    lbl_8052E318.unk_0x10 = lbl_8053B13C;
    lbl_8052E318.unk_0x14 = 0;
    lbl_8052E318.unk_0x16 = 0;
}
__declspec(section ".ctors") extern void (*const fn_8002D758_reference)(void) = fn_8002D758;
