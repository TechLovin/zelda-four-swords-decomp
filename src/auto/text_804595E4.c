// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JASAudioReseter JASAudioReseter;

typedef struct UnkStruct_804595E4 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ JASAudioReseter* mAudioReseter;
    /* 0x30 */ u8 unk_0x30[0x4C];
    /* 0x7C */ u8 unk_0x7C;
} UnkStruct_804595E4;

s32 fn_8002A5A4(JASAudioReseter* self, u32 fadeCount, u8 stopThread);

void fn_804595E4(UnkStruct_804595E4* self, u8 stopThread) {
    fn_8002A5A4(self->mAudioReseter, 5, stopThread);
    self->unk_0x7C = 1;
}
