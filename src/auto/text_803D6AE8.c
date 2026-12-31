// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_803D6AE8 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230; /* state */
    /* 0x234 */ u8 unk_0x234[0xD];
    /* 0x241 */ u8 unk_0x241[4]; /* per player */
} UnkStruct_803D6AE8;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x7F4];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkClass_8053AED0 {
    /* 0x00 */ u8 unk_0x00[0xDC];
    /* 0xDC */ u8 unk_0xDC; /* flags */
} UnkClass_8053AED0;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */

u8 fn_802300EC(s32 index);
s32 fn_80230AD4(s32 index);
u8 fn_80236B50(s32 index);

void fn_803D6AE8(UnkStruct_803D6AE8* self) {
    s32 playerCount = 0;
    s32 readyCount = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        self->unk_0x241[i] = 0;
        if (!fn_80236B50(i)) {
            playerCount++;
            if (fn_802300EC(i) == 1) {
                self->unk_0x241[i] = 1;
                readyCount++;
            }
        }
    }

    if (readyCount == playerCount) {
        UnkStruct_8053AB10_24* camera;
        s32 j;

        for (j = 0; j < 4; j++) {
            if (self->unk_0x241[j] != 0) {
                fn_80230AD4(j);
            }
        }
        camera = lbl_8053AB10->unk_0x24;
        if (camera->unk_0x7F5 == 0) {
            camera->unk_0x7F4 = 1;
            camera->unk_0x7F8 = -1;
            camera->unk_0x7F6 = 0;
        }
        lbl_8053AED0->unk_0xDC |= 0x10;
        self->unk_0x230 = 2;
    }
}
