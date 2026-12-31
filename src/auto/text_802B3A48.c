// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8016A3AC {
    /* 0x000 */ u8 unk_0x000[0x1EE];
    /* 0x1EE */ u8 unk_0x1EE;
} UnkStruct_8016A3AC;

typedef struct UnkStruct_802B3A48 {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x117];
    /* 0x234 */ void* unk_0x234;
    /* 0x238 */ void* unk_0x238;
    /* 0x23C */ void* unk_0x23C;
} UnkStruct_802B3A48;

UnkStruct_8016A3AC* fn_8016A3AC(void);
void fn_801EE434(void* arg0);

void fn_802B3A48(UnkStruct_802B3A48* self) {
    UnkStruct_8016A3AC* temp = fn_8016A3AC();

    temp->unk_0x1EE = 0;
    if (self->unk_0x234 != NULL) {
        fn_801EE434(self->unk_0x234);
    }
    if (self->unk_0x238 != NULL) {
        fn_801EE434(self->unk_0x238);
    }
    if (self->unk_0x23C != NULL) {
        fn_801EE434(self->unk_0x23C);
    }
    self->unk_0x11C = 0;
}
