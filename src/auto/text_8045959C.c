// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JASAudioReseter JASAudioReseter;

typedef struct UnkStruct_8045959C {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ JASAudioReseter* mReseter;
    /* 0x30 */ u8 unk_0x30[0x4C];
    /* 0x7C */ u8 mIsResetting;
} UnkStruct_8045959C;

s32 fn_8002A664(JASAudioReseter* self);

s32 fn_8045959C(UnkStruct_8045959C* self) {
    if (self->mIsResetting == 0) {
        return 0;
    }
    return fn_8002A664(self->mReseter) ? 2 : 1;
}
