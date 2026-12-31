// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JAISoundHandle JAISoundHandle;
typedef struct JAISoundHandles JAISoundHandles;

typedef struct JAISoundID {
    /* 0x0 */ u32 mId;
} JAISoundID; // size 0x4

typedef struct UnkSoundObjects_80457F80 {
    /* 0x00 */ u8 pad_0x0[0x14];
    /* 0x14 */ JAISoundHandles* unk_0x14;
    /* 0x18 */ JAISoundHandles* unk_0x18[4];
} UnkSoundObjects_80457F80;

JAISoundHandle* fn_80026060(JAISoundHandles* self, JAISoundID id);

