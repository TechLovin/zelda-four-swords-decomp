// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

/* The original is C++; class names follow JSystem and text_8003D488.c. */
#pragma cplusplus on
#pragma exceptions on

struct JAISoundID {
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    union {
        /* 0x0 */ u32 mId;
        struct {
            /* 0x0 */ u8 mSection;
            /* 0x1 */ u8 mGroup;
            /* 0x2 */ u16 mWave;
        } mBytes;
    };
}; // size 0x4

struct JAUSoundTableItem;
struct JAUSoundTable;

extern "C" {
u8 fn_8003C358(const JAUSoundTable* self, JAISoundID id);                 /* JAUSoundTable::getTypeID */
JAUSoundTableItem* fn_8003C484(const JAUSoundTable* self, JAISoundID id); /* JAUSoundTable::getData */
}

class UnkSoundInfo_8045ABC8 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual u8 unkVirtual_0x4C(JAISoundID id);
    /* 0x50 */ virtual u32 getSwBit(JAISoundID id) const;

    /* 0x4 */ u8 unk_0x4[0x8];
    /* 0xC */ JAUSoundTable* mSoundTable;
};

extern "C" u16 fn_8045ABC8(const UnkSoundInfo_8045ABC8* self, JAISoundID id) {
    JAUSoundTableItem* item = fn_8003C484(self->mSoundTable, id);
    u8 typeID = fn_8003C358(self->mSoundTable, id);

    if (item != NULL) {
        switch (typeID) {
        case 0x10: {
            u16 flags = 0xF0;
            u32 swBit = self->getSwBit(id);

            if (!(swBit & 0x1)) {
                flags = 0x8F0;
            }
            if (!(swBit & 0x2)) {
                flags += 0x400;
            }
            if (!(swBit & 0x4)) {
                flags += 0x200;
            }
            if (swBit & 0x20) {
                flags += 0x100;
            }
            if (swBit & 0x800000) {
                flags += 0x1;
            }
            if (id.mBytes.mGroup == 6) {
                flags &= 0xFF7F;
            }
            return flags;
        }
        }
    }
    return 0xFFFF;
}
