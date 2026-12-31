// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class UnkCommandBase_80442810 {
public:
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ u8 mIsDone;
    /* 0x08 */ virtual ~UnkCommandBase_80442810();
};

/* loads a file from the disc in the background */
class UnkCommand_80442810 : public UnkCommandBase_80442810 {
public:
    /* 0x0C */ u8 mMountDirection;
    /* 0x10 */ s32 mEntryNum;
    /* 0x14 */ void* mData;
    virtual ~UnkCommand_80442810();
};

struct UnkStruct_80442810 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ u8 mIsInitialized;
};

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ void* unk_0x04; /* heap */
    /* 0x08 */ u8 unk_0x08[0xC - 0x8];
    /* 0x0C */ void* unk_0x0C;
    /* 0x10 */ u8 unk_0x10[0x254 - 0x10];
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkCommand_80442810* lbl_8053AEE8;
extern UnkCommand_80442810* lbl_8053AEEC;

void OSReport(const char* msg, ...);
void fn_800838F4(void* ptr, void* heap); /* JKRHeap::free */
UnkCommand_80442810* fn_804019A8(const char* path, u8 mountDirection, void* heap);
UnkCommand_80442810* fn_80401E10(const char* path, u8 mountDirection, void* heap);
void fn_80459AE4(void* arg0, void* heap, u32 size, void* initData, void* seqArchive);
}

const char lbl_8048FB10[] = "/GC4Sword_usa/AudioRes/JaiInit.baa";
const char lbl_8048FB34[] = "/GC4Sword_usa/AudioRes/Seqs/JaiSeqs.arc";
const char lbl_8048FB5C[] = "audio data load end!!\n";
const char lbl_8048FB74[] = "auido init end!!\n";

extern "C" void fn_80442810(UnkStruct_80442810* self) {
    if (self->mIsInitialized) {
        return;
    }
    if (lbl_8053AEE8 == NULL) {
        lbl_8053AEE8 = fn_804019A8(lbl_8048FB10, 2, lbl_80529DEC.unk_0x04);
        if (lbl_8053AEE8 == NULL) {
            return;
        }
    }
    if (lbl_8053AEEC == NULL) {
        lbl_8053AEEC = fn_80401E10(lbl_8048FB34, 1, lbl_80529DEC.unk_0x04);
        if (lbl_8053AEEC == NULL) {
            return;
        }
    }
    if (lbl_8053AEE8->mIsDone == 1 && lbl_8053AEEC->mIsDone == 1) {
        OSReport(lbl_8048FB5C);
        fn_80459AE4(lbl_80529DEC.unk_0x0C, lbl_80529DEC.unk_0x04, 0x800000, lbl_8053AEE8->mData, lbl_8053AEEC->mData);
        fn_800838F4(lbl_8053AEE8->mData, NULL);
        delete lbl_8053AEE8;
        delete lbl_8053AEEC;
        OSReport(lbl_8048FB74);
        self->mIsInitialized = 1;
    }
}
