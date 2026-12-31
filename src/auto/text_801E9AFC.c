// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_804CA358 {
    /* 0x00 */ u8 unk_0x0[0x78];
} UnkStruct_804CA358; /* size 0x78 */

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void fn_801E9B54(void);

extern UnkStruct_804CA358 lbl_804CA358[2];
extern s8 lbl_8053AC50;

#pragma exceptions on
UnkStruct_804CA358* fn_801E9AFC(void) {
    if (!lbl_8053AC50) {
        fn_80066FFC(lbl_804CA358, fn_801E9B54, NULL, sizeof(UnkStruct_804CA358), 2);
        lbl_8053AC50 = 1;
    }
    return lbl_804CA358;
}
#pragma exceptions reset
