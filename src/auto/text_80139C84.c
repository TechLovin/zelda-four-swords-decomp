// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

typedef struct UnkStruct_80139C84 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ void* unk_0x2C;
} UnkStruct_80139C84;

extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */

extern void fn_8043DC98(UnkClass_8053AED0* self);
extern void fn_8044B8EC(void* self);

void fn_80139C84(UnkStruct_80139C84* self) {
    fn_8043DC98(lbl_8053AED0);
    if (self->unk_0x2C != NULL) {
        fn_8044B8EC(self->unk_0x2C);
    }
}
