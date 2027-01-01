/* Functions from 0x801296FC to 0x801298E8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801296FC {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 unk_0x090; /* parameter bits */
    /* 0x094 */ u8 unk_0x094[0x234 - 0x094];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x240 - 0x23C];
    /* 0x240 */ s32 unk_0x240; /* entries used in unk_0x248 */
    /* 0x244 */ s32 unk_0x244; /* entries used in unk_0x270 */
    /* 0x248 */ s32 unk_0x248[10];
    /* 0x270 */ s32 unk_0x270[4];
    /* 0x280 */ s32 unk_0x280;
} UnkStruct_801296FC;

/* parameter bit of each unk_0x248 entry */
const s32 lbl_80465000[11] = { 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
/* bit set in unk_0x280 for each entry */
const s32 lbl_8046502C[11] = { 18, 19, 20, 21, 22, 23, 24, 25, 26, 4, 4 };
/* value added to unk_0x248 for each entry */
const s32 lbl_80465058[11] = { 10, 3, 4, 8, 6, 5, 7, 1, 9, 2, 11 };
/* parameter bit of each unk_0x270 entry */
const s32 lbl_80465084[4] = { 16, 17, 18, 19 };

void fn_801296FC(UnkStruct_801296FC* self) {
    int i;

    self->unk_0x234 = self->unk_0x090 & 0xF;
    self->unk_0x280 |= 2;

    /* one more than unk_0x248 holds: the last one is overwritten below */
    for (i = 0; i < 11; i++) {
        self->unk_0x248[i] = 10;
    }
    for (i = 0; i < 11; i++) {
        if (((self->unk_0x090 >> lbl_80465000[i]) & 1) == 1) {
            self->unk_0x280 |= 1 << lbl_8046502C[i];
            self->unk_0x248[self->unk_0x240] = lbl_80465058[i];
            self->unk_0x240++;
        }
    }

    for (i = 0; i < 4; i++) {
        self->unk_0x270[i] = 1;
    }
    for (i = 0; i < 4; i++) {
        if (((self->unk_0x090 >> lbl_80465084[i]) & 1) == 1) {
            self->unk_0x270[self->unk_0x244] = i;
            self->unk_0x244++;
        }
    }

    self->unk_0x238 = 150;
}
