// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct JAISoundID {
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

#pragma cplusplus on
extern "C" u32 fn_8045A944(UnkSoundInfo_8045A944* self, JAISoundID id) {
    UnkSoundTableItem* item = fn_8003C484(self->mSoundTable, id);
    u8 typeID = fn_8003C358(self->mSoundTable, id);

    if (item != NULL) {
        switch (typeID) {
            case 0x10:
                return 0xFF - item->mPriority;
            case 0x12:
                return 0xFF - item->mPriority;
            case 0x11:
                return 0xFF - item->mPriority;
        }
    }
    return 0;
}
#pragma cplusplus reset
