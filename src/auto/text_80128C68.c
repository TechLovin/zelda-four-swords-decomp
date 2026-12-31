// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80128C68 {
    /* 0x000 */ u8 pad_0x000[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
} UnkStruct_80128C68;

typedef struct UnkStruct_8044C028 UnkStruct_8044C028;

extern UnkStruct_8044C028* lbl_8053AF38;

void fn_80128C58(u8 arg0);
void fn_8044C028(UnkStruct_8044C028* self, f32 value);
void fn_8010DF58(UnkStruct_80128C68* self);

void fn_80128C68(UnkStruct_80128C68* self) {
    fn_80128C58(self->unk_0x234);
    if (self->unk_0x230 >= 1 && self->unk_0x230 <= 3) {
        fn_8044C028(lbl_8053AF38, self->unk_0x238);
    }
    fn_8010DF58(self);
}
