// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8034AFE8 {
    /* 0x000 */ u8 unk_0x0[0x238];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x244 - 0x240];
    /* 0x244 */ s32 unk_0x244;
} UnkActor_8034AFE8;

const s32 lbl_804720E8[4] = { 10, 7, 10, 7 };

/* sprite index offsets by unk_0x23C and unk_0x238 */
const s32 lbl_804720F8[4][4] = {
    { 1, 0, 2, 0 },
    { 4, 3, 5, 3 },
    { 7, 6, 8, 6 },
    { 10, 9, 11, 9 },
};
const s32 lbl_80472138[4][2] = { { 0, 1 }, { 2, 3 }, { 4, 5 }, { 6, 7 } };

const s32 lbl_80472158[3] = { 10, 5, 1 };
const char lbl_80472164[] = "enemy_both2_sob.bin";
const char lbl_80472178[] = "enemy_gc_sob.bin";

extern const f32 lbl_80542518; // 1.0f

void fn_801F06F0(UnkActor_8034AFE8* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

void fn_8034AFE8(UnkActor_8034AFE8* self) {
    const char* fileName;
    s32 index;

    switch (self->unk_0x244) {
        case 0:
            fileName = lbl_80472164;
            index = lbl_804720F8[self->unk_0x23C][self->unk_0x238] + 0x218;
            break;
        case 1:
            fileName = lbl_80472178;
            index = lbl_80472138[self->unk_0x23C][self->unk_0x238] + 0x2E6;
            break;
    }
    fn_801F06F0(self, fileName, index, lbl_80542518, lbl_80542518, NULL, 0);
}
