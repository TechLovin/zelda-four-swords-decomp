// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef enum UnkMode {
    UNK_MODE_7 = 7,
    UNK_MODE_8 = 8,
    UNK_MODE_9 = 9,
    UNK_MODE_A = 0xA,
    UNK_MODE_B = 0xB,
    UNK_MODE_C = 0xC,
    UNK_MODE_16 = 0x16
} UnkMode;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ UnkMode unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x2F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkCamera {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ f32 mViewMtx[3][4];
    /* 0x034 */ u8 unk_0x034[0x824];
    /* 0x858 */ f32 unk_0x858;
} UnkCamera;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkStruct_8016ED88_Entry {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ u8 unk_0x04[0x10];
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ u8 unk_0x18[0x4];
} UnkStruct_8016ED88_Entry; /* size = 0x1C */

typedef struct UnkStruct_8016ED88 {
    /* 0x00 */ UnkStruct_8016ED88_Entry entries[4];
} UnkStruct_8016ED88; /* size = 0x70 */

typedef struct UnkStruct_8016DCEC {
    /* 0x000 */ u8 unk_0x000[0x54];
    /* 0x054 */ void* unk_0x54[6];
    /* 0x06C */ void* unk_0x6C[6];
    /* 0x084 */ u8 unk_0x84[0xBC];
    /* 0x140 */ UnkStruct_8016ED88 unk_0x140;
    /* 0x1B0 */ s32 unk_0x1B0;
    /* 0x1B4 */ u8 unk_0x1B4;
    /* 0x1B8 */ s32 unk_0x1B8;
    /* 0x1BC */ u8 unk_0x1BC;
    /* 0x1C0 */ s32 unk_0x1C0;
    /* 0x1C4 */ u8 unk_0x1C4[0xB];
    /* 0x1CF */ u8 unk_0x1CF;
    /* 0x1D0 */ u8 unk_0x1D0;
} UnkStruct_8016DCEC;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053D968; /* 6.0f */

#pragma cplusplus on
extern "C" void fn_8016D398(f32 (*viewMtx)[4], s32 arg1, bool arg2, bool arg3, UnkStruct_8016ED88* arg4, s32* arg5,
                            s32* arg6, u8* arg7, void** arg8, void** arg9, f32 scale);

static inline bool isRemapMode7F(UnkStruct_8053AAF8* self) {
    return (self->unk_0x4C == UNK_MODE_7 || self->unk_0x4C == UNK_MODE_8 || self->unk_0x4C == UNK_MODE_9 ||
            self->unk_0x4C == UNK_MODE_16 || self->unk_0x4C == UNK_MODE_A || self->unk_0x4C == UNK_MODE_B)
               ? true
               : false;
}

static inline bool isRemapMode(UnkStruct_8053AAF8* self) {
    return (self->unk_0x4C == UNK_MODE_7 || self->unk_0x4C == UNK_MODE_8 || self->unk_0x4C == UNK_MODE_9 ||
            self->unk_0x4C == UNK_MODE_16 || self->unk_0x4C == UNK_MODE_A || self->unk_0x4C == UNK_MODE_B ||
            self->unk_0x4C == UNK_MODE_C)
               ? true
               : false;
}

static inline bool isRemapped(void) {
    if (lbl_8053AAF8->unk_0x7F) {
        return isRemapMode7F(lbl_8053AAF8);
    }
    return isRemapMode(lbl_8053AAF8);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8016DCEC(UnkStruct_8016DCEC* self) {
    if (isRemapped() && self->unk_0x1CF && lbl_8053AAF8->unk_0x4C != UNK_MODE_B) {
        UnkCamera* camera = lbl_8053AB10->unk_0x24;

        fn_8016D398(camera->mViewMtx, self->unk_0x1C0, 0, self->unk_0x1D0 == 0, &self->unk_0x140, &self->unk_0x1B0,
                    &self->unk_0x1B8, &self->unk_0x1B4, self->unk_0x54, self->unk_0x6C, lbl_8053D968 / camera->unk_0x858);
    }
}
#pragma cplusplus reset
