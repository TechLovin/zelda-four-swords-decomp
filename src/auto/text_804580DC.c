// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
/* Class, slot and member names follow JSystem (inferred) */
class JASWaveArc {
public:
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 mStatus;
};

class JASWaveBank {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual JASWaveArc* getWaveArc(int index);
};

class JAUWaveBankTable {
public:
    JASWaveBank* getWaveBank(u32 index) {
        if (index >= mSize) {
            return 0;
        }
        return mWaveBanks[index];
    }

    /* 0x00 */ JASWaveBank** mWaveBanks;
    /* 0x04 */ u32 mSize;
};

class JAUSectionHeap {
public:
    /* 0x00 */ u8 unk_0x00[0xEC];
    /* 0xEC */ JAUWaveBankTable mWaveBankTable;
};

class UnkStruct_80458090 {
public:
    /* 0x00 */ u8 unk_0x0[0x44];
    /* 0x44 */ JAUSectionHeap* mSectionHeap;
};
#pragma cplusplus reset
