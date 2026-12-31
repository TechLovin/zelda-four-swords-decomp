// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801F1184 {
    /* 0x000 */ u8 unk_0x000[0x19C];
    /* 0x19C */ s32 unk_0x19C;
} UnkStruct_801F1184;

typedef struct UnkStruct_8053AAF8_0x04 {
    /* 0x00 */ u8 unk_0x00[0x08];
    /* 0x08 */ void* unk_0x08;
} UnkStruct_8053AAF8_0x04;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x04];
    /* 0x04 */ UnkStruct_8053AAF8_0x04* unk_0x04;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_801F6644(void* arg0, s32 index);

static inline s32 getEntry(s32 index) {
    return fn_801F6644(lbl_8053AAF8->unk_0x04->unk_0x08, index);
}

s32 fn_801F1184(UnkStruct_801F1184* self) {
    return getEntry(self->unk_0x19C);
}
