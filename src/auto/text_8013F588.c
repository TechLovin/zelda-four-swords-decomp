// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x28];
    /* 0x28 */ void* unk_0x28;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_8013C958(void* self, void* actor);

void fn_8013F588(void* self, void* actor) {
    fn_8013C958(lbl_8053AB10->unk_0x28, actor);
}
