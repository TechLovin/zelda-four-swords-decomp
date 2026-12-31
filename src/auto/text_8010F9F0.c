// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8010F9F0 {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238; /* state */
} UnkStruct_8010F9F0; /* the rest isn't known yet */

void fn_8010E2D4(UnkStruct_8010F9F0* self, u32 state);
void fn_8010E7E8(UnkStruct_8010F9F0* self, s32 state);

void fn_8010F9F0(UnkStruct_8010F9F0* self) {
    switch (self->unk_0x234) {
        case 3:
            break;
        case 0:
        case 1:
            fn_8010E7E8(self, 0x31);
            break;
        case 2:
            fn_8010E2D4(self, 0x31);
            break;
    }
    self->unk_0x238 = 0x31;
}
