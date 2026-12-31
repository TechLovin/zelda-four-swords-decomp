// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct JAISoundID {
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    /* 0x0 */ u32 mId;
};

struct JAUSoundTable;

struct UnkSoundTableItem {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 mPriority;
};

struct UnkSoundInfo_8045A944 {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JAUSoundTable* mSoundTable;
};

extern "C" {
u8 fn_8003C358(const JAUSoundTable* self, JAISoundID id);                  /* JAUSoundTable::getTypeID */
UnkSoundTableItem* fn_8003C484(const JAUSoundTable* self, JAISoundID id); /* JAUSoundTable::getData */
}
#pragma cplusplus reset

