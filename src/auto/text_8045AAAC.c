// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

/* The original is C++: JAISoundID is passed by value through its copy constructor. */
#pragma cplusplus on
#pragma exceptions on

struct JAISoundID {
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    /* 0x0 */ u32 mId;
}; // size 0x4

struct JAUSoundTableItem {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ s32 mResourceId;
};

struct JAUSoundTable;

struct UnkSoundInfo_8045AAAC {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JAUSoundTable* mSoundTable;
};

extern "C" {
u8 fn_8003C358(const JAUSoundTable* self, JAISoundID id);                 /* JAUSoundTable::getTypeID */
JAUSoundTableItem* fn_8003C484(const JAUSoundTable* self, JAISoundID id); /* JAUSoundTable::getData */
s32 fn_8045AAAC(UnkSoundInfo_8045AAAC* self, JAISoundID id);
}

s32 fn_8045AAAC(UnkSoundInfo_8045AAAC* self, JAISoundID id) {
    JAUSoundTableItem* item = fn_8003C484(self->mSoundTable, id);
    u8 type = fn_8003C358(self->mSoundTable, id);

    if (item != NULL) {
        switch (type) {
            case 0x11:
                return item->mResourceId;
            case 0x10:
                return item->mResourceId;
        }
    }
    return -1;
}
