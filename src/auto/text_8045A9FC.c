// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

/* The original is C++; class names follow JSystem and text_8003D488.c. */
#pragma cplusplus on
#pragma exceptions on

struct JAISoundID {
    /* 0x0 */ u32 mId;
}; // size 0x4

struct UnkSoundData_8045A9FC {
    /* 0x0 */ u8 mFlags;
};

struct JAUSoundTable;

struct UnkSoundInfo_8045A9FC {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JAUSoundTable* mSoundTable;
};

extern "C" {
u8 fn_8003C358(const JAUSoundTable* self, JAISoundID id);                     /* JAUSoundTable::getTypeID */
UnkSoundData_8045A9FC* fn_8003C484(const JAUSoundTable* self, JAISoundID id); /* JAUSoundTable::getData */
BOOL fn_8045A9FC(const UnkSoundInfo_8045A9FC* self, JAISoundID id);
}

BOOL fn_8045A9FC(const UnkSoundInfo_8045A9FC* self, JAISoundID id) {
    UnkSoundData_8045A9FC* data = fn_8003C484(self->mSoundTable, id);
    u8 typeID = fn_8003C358(self->mSoundTable, id);

    if (data != NULL) {
        if (typeID & 0x10) {
            return (data->mFlags >> 2) != 0;
        }
        if (typeID & 0x12) {
            return (data->mFlags >> 2) != 0;
        }
    }
    return FALSE;
}
