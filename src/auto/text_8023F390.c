// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x3B4];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x434 - 0x3B8];
    /* 0x434 */ u8 unk_0x434;
    /* 0x435 */ u8 unk_0x435;
    /* 0x436 */ u8 unk_0x436[0xCAC - 0x436];
    /* 0xCAC */ u8 unk_0xCAC;
} UnkPlayer; // size unknown here

typedef struct UnkPlayerManager {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
} UnkPlayerManager; // size unknown here

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x7F];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0x94 - 0x80];
    /* 0x94 */ u8 unk_0x94;
} UnkStruct_8053AAF8; // size unknown here

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkPlayerManager* lbl_8053AC90;
extern void* lbl_8053AF80; /* sound manager */

void fn_80231DE4(void);
void fn_80232A0C(void);
u8 fn_80240670(UnkPlayer* player);
void fn_80252FBC(UnkPlayer* player);
void fn_80252FC0(UnkPlayer* player);
void fn_80253E6C(UnkPlayer* player);
void fn_80457DFC(void* soundManager, u8 arg1);

static inline UnkPlayer* getPlayer(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return NULL;
    }
    return lbl_8053AC90->unk_0x4[index];
}

static inline u8 isPlayerActive(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if (index >= 4) {
        return 0;
    }
    if (lbl_8053AC90->unk_0x4[index] == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x4[index]->unk_0xCAC;
}

static inline u8 callPlayer_80240670(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 1;
    }
    return fn_80240670(lbl_8053AC90->unk_0x4[index]);
}

static inline s32 getPlayerLayer(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return lbl_8053AC90->unk_0x4[index]->mLayer;
}
