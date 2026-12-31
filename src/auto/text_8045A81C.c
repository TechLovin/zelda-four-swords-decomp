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

struct UnkSoundInfo_8045A81C {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JAUSoundTable* mSoundTable;
};

struct UnkSoundBase_8045A81C {
    /* 0x00 */ u8 unk_0x00[0x10];
};

/* The class fn_8045A700 takes. */
struct UnkSound_8045A700 {
    /* 0x00 */ u8 unk_0x00[0x3C];
    /* 0x3C */ f32 mVolume;
};

struct UnkSound_8045A81C : public UnkSoundBase_8045A81C, public UnkSound_8045A700 {};

extern const f32 lbl_80543ED8; /* 127.0f */

extern "C" {
u8 fn_8003C358(const JAUSoundTable* self, JAISoundID id);                 /* JAUSoundTable::getTypeID */
JAUSoundTableItem* fn_8003C484(const JAUSoundTable* self, JAISoundID id); /* JAUSoundTable::getData */
void fn_8045A81C(const UnkSoundInfo_8045A81C* self, JAISoundID id, UnkSound_8045A81C* sound);
}

/* The body of fn_8045A700. */
static inline void initVolume(const UnkSoundInfo_8045A81C* self, JAISoundID id, UnkSound_8045A700* sound) {
    JAUSoundTableItem* item = fn_8003C484(self->mSoundTable, id);
    u8 typeID = fn_8003C358(self->mSoundTable, id);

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

void fn_8045A81C(const UnkSoundInfo_8045A81C* self, JAISoundID id, UnkSound_8045A81C* sound) {
    initVolume(self, id, sound);
}
