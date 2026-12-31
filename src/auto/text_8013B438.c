// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkCamera UnkCamera;

typedef struct UnkCameraOwner {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
} UnkCameraOwner;

void fn_8030DFE8(UnkCamera* self, u8 arg1);

void fn_8013B438(UnkCameraOwner* self) {
    fn_8030DFE8(self->unk_0x24, 0);
}
