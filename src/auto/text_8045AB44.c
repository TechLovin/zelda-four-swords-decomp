// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

/* The original is C++; class names follow JSystem and text_8003D488.c. */
#pragma cplusplus on
#pragma exceptions on

struct JAISoundID {
    /* 0x0 */ u32 mId;
}; // size 0x4

struct UnkSoundData_8045AB44 {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ u8 unk_0x8;
};

struct JAUSoundTable;

extern "C" {
u8 fn_8003C358(const JAUSoundTable* self, JAISoundID id);                     /* JAUSoundTable::getTypeID */
UnkSoundData_8045AB44* fn_8003C484(const JAUSoundTable* self, JAISoundID id); /* JAUSoundTable::getData */
}

struct JAUSoundTable {
    u8 getTypeID(const JAISoundID& id) const { return fn_8003C358(this, id); }
    UnkSoundData_8045AB44* getData(const JAISoundID& id) const { return fn_8003C484(this, id); }
};

struct UnkStruct_8045AB44 {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JAUSoundTable* mSoundTable;
};

extern "C" {
u8 fn_8003C358(const JAUSoundTable* self, JAISoundID id);                     /* JAUSoundTable::getTypeID */
UnkSoundData_8045AB44* fn_8003C484(const JAUSoundTable* self, JAISoundID id); /* JAUSoundTable::getData */
}

extern "C" u8 fn_8045AB44(const UnkStruct_8045AB44* __restrict self, JAISoundID id) {
    UnkSoundData_8045AB44* data = fn_8003C484(self->mSoundTable, id);
    u8 typeID = fn_8003C358(self->mSoundTable, id);

    if (data != NULL) {
        switch (typeID) {
        case 0x11:
            return data->unk_0x8;
        }
    }
    return 0xFF;
}
