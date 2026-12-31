// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x3DC];
    /* 0x3DC */ s32 unk_0x3DC; // direction
} UnkPlayer;

typedef struct UnkPlayerState {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ UnkPlayer* unk_0x4;
} UnkPlayerState;

u8 fn_80250D30(UnkPlayer* player);

u8 fn_8026EB1C(UnkPlayerState* self, u16 type) {
    if (!fn_80250D30(self->unk_0x4)) {
        return FALSE;
    }

    switch (type) {
        case 0x10:
            return self->unk_0x4->unk_0x3DC == 3;
        case 0x11:
            return self->unk_0x4->unk_0x3DC == 2;
        case 0x12:
            return self->unk_0x4->unk_0x3DC == 1;
        case 0x13:
            return self->unk_0x4->unk_0x3DC == 0;
        case 0x14:
            if (self->unk_0x4->unk_0x3DC == 3) {
                return TRUE;
            }
            return self->unk_0x4->unk_0x3DC == 1;
        case 0x15:
            if (self->unk_0x4->unk_0x3DC == 3) {
                return TRUE;
            }
            return self->unk_0x4->unk_0x3DC == 0;
        case 0x16:
            if (self->unk_0x4->unk_0x3DC == 2) {
                return TRUE;
            }
            return self->unk_0x4->unk_0x3DC == 1;
        case 0x17:
            if (self->unk_0x4->unk_0x3DC == 2) {
                return TRUE;
            }
            return self->unk_0x4->unk_0x3DC == 0;
    }

    return FALSE;
}
