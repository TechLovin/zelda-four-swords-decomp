// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0xCAC];
    /* 0xCAC */ u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;

u8 fn_8022E438(s32 index, s32 otherIndex);
u8 fn_80240808(UnkPlayer* player); // has a leader
u8 fn_80240AF0(UnkPlayer* player);
s32 fn_802416C4(UnkPlayer* player);
s32 fn_802486A0(UnkPlayer* player);
u8 fn_8024B24C(UnkPlayer* player);
u8 fn_80257DB4(UnkPlayer* player);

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

static inline u8 callFn_80240AF0(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_80240AF0(lbl_8053AC90->unk_0x4[index]);
}

static inline s32 callFn_802486A0(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_802486A0(lbl_8053AC90->unk_0x4[index]);
}

static inline u8 hasLeader(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_80240808(lbl_8053AC90->unk_0x4[index]);
}

static inline s32 callFn_802416C4(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_802416C4(lbl_8053AC90->unk_0x4[index]);
}

u8 fn_8022B334(s32 index) {
    s32 i;

    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (callFn_80240AF0(index)) {
        return 0;
    }
    if (callFn_802486A0(index) == 4) {
        if (!fn_80257DB4(lbl_8053AC90->unk_0x4[index])) {
            return 0;
        }
    } else if (callFn_802486A0(index) == 5) {
        if (hasLeader(index) &&
            (callFn_802416C4(index) != 7 || !fn_8024B24C(lbl_8053AC90->unk_0x4[index]))) {
            return 0;
        }
        if (!fn_80257DB4(lbl_8053AC90->unk_0x4[index])) {
            return 0;
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (isPlayerActive(i) && (index == i || fn_8022E438(index, i))) {
                if (!callFn_80240AF0(i) && !fn_80257DB4(lbl_8053AC90->unk_0x4[i])) {
                    return 0;
                }
            }
        }
    }
    return 1;
}
