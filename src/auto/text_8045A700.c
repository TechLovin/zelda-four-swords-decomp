// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

/* The original is C++; class names follow JSystem and text_8003D488.c. */
#pragma cplusplus on
#pragma exceptions on

struct JAISoundID {
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    operator u32() const { return mId; }

    /* 0x0 */ u32 mId;
}; // size 0x4

struct JAUSoundTable;

struct JAUSoundTableItem {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 mPriority;
    /* 0x2 */ u8 mVolume;
};

struct UnkSoundInfo_8045A700 {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JAUSoundTable* mSoundTable;
};

struct UnkSound_8045A700 {
    /* 0x00 */ u8 unk_0x00[0x3C];
    /* 0x3C */ f32 mVolume;
};

extern const f32 lbl_80543ED8; /* 127.0f */

extern "C" {
u8 fn_8003C358(const JAUSoundTable* self, JAISoundID id);                 /* JAUSoundTable::getTypeID */
JAUSoundTableItem* fn_8003C484(const JAUSoundTable* self, JAISoundID id); /* JAUSoundTable::getData */
void fn_8045A700(const UnkSoundInfo_8045A700* self, JAISoundID id, UnkSound_8045A700* sound);
}

static inline JAUSoundTableItem* getData(const UnkSoundInfo_8045A700* self, u32 id) {
    return fn_8003C484(self->mSoundTable, id);
}

static inline u8 getTypeID(const UnkSoundInfo_8045A700* self, u32 id) {
    return fn_8003C358(self->mSoundTable, id);
}

void fn_8045A700(const UnkSoundInfo_8045A700* self, JAISoundID id, UnkSound_8045A700* sound) {
    u32 soundID = id;
    JAUSoundTableItem* item = fn_8003C484(self->mSoundTable, soundID);
    u8 typeID = fn_8003C358(self->mSoundTable, soundID);

    if (item != NULL) {
        switch (typeID) {
        case 0x10:
            sound->mVolume = item->mVolume / lbl_80543ED8;
            break;
        case 0x12:
            sound->mVolume = item->mVolume / lbl_80543ED8;
            break;
        case 0x11:
            sound->mVolume = item->mVolume / lbl_80543ED8;
            break;
        }
    }
}
