// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8046F610 {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
} UnkStruct_8046F610;

typedef struct UnkStruct_802EF4AC {
    /* 0x000 */ u8 pad_0x000[0x230];
    /* 0x230 */ s32 mIndex;
    /* 0x234 */ s32 mTimer;
} UnkStruct_802EF4AC;

extern const UnkStruct_8046F610 lbl_8046F610[3];
extern void* lbl_8053AAF8;

void* fn_802D6A9C(void);
void fn_802D9FF4(void* self, s32 arg1, s32 arg2);
void fn_80136798(void* self, s32 arg1, s32 arg2);

static inline s32 getEntryUnk0(s32 index) {
    return lbl_8046F610[index].unk_0x0;
}

static inline s32 getEntryUnk4(s32 index) {
    return lbl_8046F610[index].unk_0x4;
}

void fn_802EF4AC(UnkStruct_802EF4AC* self) {
    self->mTimer--;
    if (self->mTimer == 0) {
        s32 value;
        s32 index;

        index = self->mIndex;
        value = lbl_8046F610[index].unk_0x0;
        fn_802D9FF4(fn_802D6A9C(), value, lbl_8046F610[index].unk_0x4);
        fn_80136798(lbl_8053AAF8, 0xF, 0);
    }
}
