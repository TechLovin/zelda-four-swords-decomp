// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802CEBC0 UnkStruct_802CEBC0;

typedef struct UnkVtbl_802CEBC0 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void (*unk_0x24)(UnkStruct_802CEBC0* self);
} UnkVtbl_802CEBC0;

struct UnkStruct_802CEBC0 {
    /* 0x00 */ UnkVtbl_802CEBC0* vtbl;
};

void fn_802CEBC0(UnkStruct_802CEBC0* self) {
    self->vtbl->unk_0x24(self);
}
