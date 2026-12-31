/* Functions from 0x80403E24 to 0x80403EAC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkChild_80403E24 {
    /* 0x00 */ u8 unk_0x00[0x22];
    /* 0x22 */ s16 unk_0x22;
} UnkChild_80403E24;

typedef struct UnkStruct_80403E24 {
    /* 0x000 */ u8 unk_0x000[0x240];
    /* 0x240 */ UnkChild_80403E24* unk_0x240[12];
    /* 0x270 */ u8 unk_0x270[0x42A - 0x270];
    /* 0x42A */ s16 unk_0x42A; /* countdown */
    /* 0x42C */ u8 unk_0x42C[0x659 - 0x42C];
    /* 0x659 */ u8 unk_0x659; /* state, set to 3 when the countdown ends */
} UnkStruct_80403E24;

void fn_80403E24(UnkStruct_80403E24* self) {
    self->unk_0x42A--;
    if (self->unk_0x42A <= 0) {
        self->unk_0x240[0]->unk_0x22 = 0;
        self->unk_0x240[1]->unk_0x22 = 0;
        self->unk_0x240[2]->unk_0x22 = 0;
        self->unk_0x240[3]->unk_0x22 = 0;
        self->unk_0x240[4]->unk_0x22 = 0;
        self->unk_0x240[5]->unk_0x22 = 0;
        self->unk_0x240[6]->unk_0x22 = 0;
        self->unk_0x240[7]->unk_0x22 = 0;
        self->unk_0x240[8]->unk_0x22 = 0;
        self->unk_0x240[9]->unk_0x22 = 0;
        self->unk_0x240[10]->unk_0x22 = 0;
        self->unk_0x240[11]->unk_0x22 = 0;
        self->unk_0x659 = 3;
    }
}
