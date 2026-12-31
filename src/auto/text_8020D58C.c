// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkEntry_8020D60C {
    /* 0x00 */ u8 unk_0x00[0x18];
} UnkEntry_8020D60C;

typedef struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
} UnkList_8020D60C; /* size 0x784 */

typedef struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0;
    /* 0x001 */ u8 unk_0x1;
    /* 0x004 */ UnkList_8020D60C mLists[2];
} UnkStruct_804CB8B0; /* size 0xF0C */

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
UnkList_8020D60C* fn_8020D60C(UnkList_8020D60C* self);

extern UnkStruct_804CB8B0 lbl_804CB8B0;
extern s8 lbl_8053AC68;

#pragma exceptions on
UnkStruct_804CB8B0* fn_8020D58C(void) {
    if (!lbl_8053AC68) {
        UnkList_8020D60C* lists = lbl_804CB8B0.mLists;

        fn_80066FFC(lists, fn_8020D60C, NULL, sizeof(UnkList_8020D60C), 2);
        lbl_804CB8B0.unk_0x0 = 0;
        lbl_804CB8B0.unk_0x1 = 1;
        lists[0].mCount = 0;
        lbl_804CB8B0.mLists[1].mCount = 0;
        lbl_8053AC68 = 1;
    }
    return &lbl_804CB8B0;
}
#pragma exceptions reset
