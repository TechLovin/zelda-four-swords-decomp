// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVector {
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ s32* begin;
    /* 0x8 */ s32* end;
} UnkVector;

typedef struct UnkVectorOwner {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ UnkVector unk_0xC;
} UnkVectorOwner;

void fn_801188B8(UnkVector* self, const s32* value);

void fn_8011888C(UnkVectorOwner* self, s32 value) {
    fn_801188B8(&self->unk_0xC, &value);
}
