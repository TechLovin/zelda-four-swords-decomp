// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_80536C40 {
    f32 unk_0x0;
    f32 unk_0x4;
    f32 unk_0x8;
    f32 unk_0xC;
} UnkStruct_80536C40;

extern UnkStruct_80536C40 lbl_80536C40;
extern const f32 lbl_8053B9B0; // 0.0f

// Static initialiser: clears the global struct.
void fn_80097048(void) {
    lbl_80536C40.unk_0x0 = lbl_8053B9B0;
    lbl_80536C40.unk_0x4 = lbl_8053B9B0;
    lbl_80536C40.unk_0x8 = lbl_8053B9B0;
    lbl_80536C40.unk_0xC = lbl_8053B9B0;
}
__declspec(section ".ctors") extern void (*const fn_80097048_reference)(void) = fn_80097048;
