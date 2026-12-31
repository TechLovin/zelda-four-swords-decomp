// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    f32 x;
    f32 y;
} UnkVec2_80226AE0;

typedef struct {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} UnkRect_80226AE0;

typedef struct {
    u8 unk_0x0[0xCC];
    UnkRect_80226AE0 unk_0xCC;
    UnkRect_80226AE0 unk_0xDC;
} UnkStruct_802D6A9C;

UnkStruct_802D6A9C* fn_802D6A9C(void);

