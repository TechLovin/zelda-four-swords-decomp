// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 UnkStruct_8053AAF8;

typedef struct UnkStruct_801C1374 {
    /* 0x00 */ u16 mFlags;
    /* 0x02 */ u8 unk_0x2[0x2];
    /* 0x04 */ u16 mDuration;
    /* 0x06 */ u8 unk_0x6[0x2];
    /* 0x08 */ u16 mTimer;
    /* 0x0A */ u8 unk_0xA[0x46];
    /* 0x50 */ s32 mActorId; // -1: none
} UnkStruct_801C1374;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

static inline u8 hasActor(UnkStruct_801C1374* self) {
    return self->mActorId >= 0;
}
