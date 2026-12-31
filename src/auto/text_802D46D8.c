/* Functions from 0x802D46D8 to 0x802D4768, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AAF8_04_0C {
    /* 0x0000 */ u8 pad_0x0000[0x2D48];
    /* 0x2D48 */ u32 unk_0x2D48[4][128]; /* bit flags */
} UnkStruct_8053AAF8_04_0C; /* the rest isn't known yet */

typedef struct UnkStruct_8053AAF8_04 {
    /* 0x00 */ u8 pad_0x00[0xC];
    /* 0x0C */ UnkStruct_8053AAF8_04_0C* unk_0x0C;
} UnkStruct_8053AAF8_04;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 pad_0x00[0x4];
    /* 0x04 */ UnkStruct_8053AAF8_04* unk_0x04;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const u32 lbl_8046E1CC[32]; /* single-bit masks, highest bit first */

BOOL fn_802D46D8(void* self, s32 arg1, u32 index, u8 set) {
    u32 word = index / 32;

    if (!set) {
        u32 mask = lbl_8046E1CC[index % 32];
        return (mask & lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x2D48[arg1][word]) != 0;
    }
    lbl_8053AAF8->unk_0x04->unk_0x0C->unk_0x2D48[arg1][word] |= lbl_8046E1CC[index % 32];
    return TRUE;
}
