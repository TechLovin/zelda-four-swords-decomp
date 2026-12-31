// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

/* The original is C++; class names follow JSystem and text_8003D488.c. */
#pragma cplusplus on
#pragma exceptions on

struct JAISoundID {
    /* 0x0 */ u32 mId;
}; // size 0x4

struct UnkSoundData_8045AD64 {
    /* 0x0 */ u8 unk_0x0[0xA];
    /* 0xA */ u16 unk_0xA;
};

struct JAUSoundTable;

extern "C" {
u8 fn_8003C358(const JAUSoundTable* self, JAISoundID id);                     /* JAUSoundTable::getTypeID */
UnkSoundData_8045AD64* fn_8003C484(const JAUSoundTable* self, JAISoundID id); /* JAUSoundTable::getData */
}

struct UnkStruct_8045AD64 {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JAUSoundTable* mSoundTable;
};

