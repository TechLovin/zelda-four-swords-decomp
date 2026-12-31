// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkTileLayers {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ u16* layers[8];
} UnkTileLayers;

typedef struct UnkStruct_8053AB10 {
    u8 unk_0x00[0x20];
    UnkTileLayers* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_802F9974(UnkTileLayers* self, s32 layer, s32 index, u16 tile);

void fn_8029DEBC(void* self, u32 layer, s32 index, s32 vertical, s32 tile0, s32 tile1) {
    if (vertical == 0) {
        fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile0);
        index++;
        if ((index & 0xF) == 0) {
            index += 0xF0;
        }
        fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile1);
    } else {
        s32 below;

        fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile0);
        below = index + 0x10;
        if ((index & 0x100) != (below & 0x100)) {
            below = index + 0x110;
        }
        fn_802F9974(lbl_8053AB10->unk_0x20, layer, below, tile1);
    }
}
