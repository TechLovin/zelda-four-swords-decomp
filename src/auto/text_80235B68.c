// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0xCAC];
    /* 0xCAC */ u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkPlayerManager* lbl_8053AC90;

s32 fn_80240644(UnkPlayer* player); // leader of a player
u8 fn_80240808(UnkPlayer* player);  // has a leader
void fn_80270360(UnkPlayer* player, s32 id);

inline u8 fn_8023F984(UnkPlayer* player) {
    return player->unk_0xCAC;
}

inline UnkStruct_8053AAF8* fn_8023F9B0(void) {
    return lbl_8053AAF8;
}

inline u8 fn_8023F98C(UnkStruct_8053AAF8* self, s32 index) {
    return (self->unk_0x82 & (u8)(1 << index)) != 0;
}

inline u8 fn_8018A614(s32 index) {
    return fn_8023F98C(fn_8023F9B0(), index);
}

// is the player active
inline u8 fn_8023F264(s32 index) {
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
    return fn_8023F984(lbl_8053AC90->unk_0x4[index]);
}

// does the player have a leader
inline u8 fn_8022F514(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!fn_8023F264(index)) {
        return 0;
    }
    return fn_80240808(lbl_8053AC90->unk_0x4[index]);
}

// leader of a player, -1 if none
inline s32 fn_8022F3DC(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return -1;
    }
    if (!fn_8023F264(index)) {
        return -1;
    }
    return fn_80240644(lbl_8053AC90->unk_0x4[index]);
}

// only from here on: the functions above belong to other files, which have their exception tables
#pragma exceptions on

void fn_80235B68(s32 index, s32 arg1) {
    if (lbl_8053AC90 == NULL) {
        return;
    }
    if (!fn_8023F264(index)) {
        return;
    }
    if (fn_8018A614(index)) {
        fn_80270360(lbl_8053AC90->unk_0x4[index], arg1);
        return;
    }
    if (fn_8022F514(index)) {
        fn_80235B68(fn_8022F3DC(index), arg1);
    }
}
