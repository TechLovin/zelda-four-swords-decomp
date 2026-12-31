// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkEntry_8020D60C {
    /* 0x00 */ u8 unk_0x00[0x18];
} UnkEntry_8020D60C;

typedef struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
} UnkList_8020D60C;

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void fn_8020D65C(void); /* empty UnkEntry_8020D60C constructor */

UnkList_8020D60C* fn_8020D60C(UnkList_8020D60C* self) {
    fn_80066FFC(self->mEntries, fn_8020D65C, NULL, sizeof(UnkEntry_8020D60C), 80);
    self->mCount = 0;
    return self;
}
