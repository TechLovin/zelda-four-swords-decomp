// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Rect {
    /* 0x0 */ Vec2f min;
    /* 0x8 */ Vec2f max;
} Rect; // size 0x10

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x24F];
    /* 0x24F */ u8 unk_0x24F; // at most 99
} UnkStruct_80529DEC;

/* same actor as in text_80315460.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x234 - 0x19C];
    /* 0x234 */ s32 mState;
    /* 0x238 */ s32 mStep; // of the conversation
    /* 0x23C */ u8 unk_0x23C[0x244 - 0x23C];
    /* 0x244 */ s32 mRanking[4]; // players, best score first
    /* 0x254 */ s32 mPlayerIndex;
    /* 0x258 */ Rect mTalkRect; // relative to mPos
    /* 0x268 */ s32 mMessage;
} UnkActor;

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AF80;

void fn_8013665C(UnkStruct_8053AAF8* self, s32 arg1, s32 arg2);
s32 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */
void fn_8022FF8C(s32 player, Rect* rect, s32 layer, s32 id, u8 arg4, u8 arg5);
s32 fn_80236228(s32 player); /* the player's score */
u8 fn_8038470C(s32 player, s32 message);
u8 fn_80384C58(s32 player, s32 id);
u8 fn_803865B8(s32 player);
void fn_8038911C(s32 index, s32 value);
void fn_80389254(s32 index, s32 value);
void fn_8038938C(s32 index, s32 value);
void fn_803894BC(s32 index, s32 value);
void fn_803B8C74(u8 value);
void fn_80458F04(void* self, u32 soundId);

static inline void Rect_move(Rect* rect, const Vec3f* offset) {
    rect->min.x += offset->x;
    rect->min.y += offset->y;
    rect->max.x += offset->x;
    rect->max.y += offset->y;
}

/* goes on talking to the same player */
static inline u8 UnkActor_nextMessage(UnkActor* self, s32 message) {
    if (fn_8038470C(self->mPlayerIndex, message)) {
        self->mMessage = message;
        self->mState = 1;
        return TRUE;
    }
    return FALSE;
}

/* sorts the players by score, best first */
static inline void UnkActor_sortRanking(UnkActor* self) {
    s32 i;
    s32 last;

    for (last = fn_80138A30(lbl_8053AAF8) - 1; last > 0; last--) {
        for (i = 0; i < last; i++) {
            if (fn_80236228(self->mRanking[i]) < fn_80236228(self->mRanking[i + 1])) {
                s32 player = self->mRanking[i];

                self->mRanking[i] = self->mRanking[i + 1];
                self->mRanking[i + 1] = player;
            }
        }
    }
}

/* number of players with a better score */
static inline s32 countBetterPlayers(s32 player) {
    s32 score = fn_80236228(player);
    s32 i;
    s32 better = 0;

    for (i = 0; i < 4; i++) {
        if (i != player && (lbl_8053AAF8->unk_0x82 & (u8)(1 << i)) && score < fn_80236228(i)) {
            better++;
        }
    }
    return better;
}

void fn_80315864(UnkActor* self) {
    Rect rect;

    rect.min.x = self->mTalkRect.min.x;
    rect.min.y = self->mTalkRect.min.y;
    rect.max.x = self->mTalkRect.max.x;
    rect.max.y = self->mTalkRect.max.y;
    Rect_move(&rect, &self->mPos);
    fn_8022FF8C(self->mPlayerIndex, &rect, self->mLayer, self->mId, 1, 0);

    if (self->mState == 0) {
        switch (self->mStep) {
            case 0:
                if (UnkActor_nextMessage(self, 0x486)) {
                    s32 last;
                    s32 i;

                    for (last = fn_80138A30(lbl_8053AAF8) - 1; last > 0; last--) {
                        for (i = 0; i < last; i++) {
                            if (fn_80236228(self->mRanking[i]) < fn_80236228(self->mRanking[i + 1])) {
                                s32 player = self->mRanking[i];

                                self->mRanking[i] = self->mRanking[i + 1];
                                self->mRanking[i + 1] = player;
                            }
                        }
                    }
                }
                break;
            case 1:
            case 2:
            case 3:
            case 4: {
                s32 player = self->mRanking[4 - self->mStep];
                s32 score = fn_80236228(player);
                s32 better = 0;
                s32 i;

                for (i = 0; i < 4; i++) {
                    if (i != player && (lbl_8053AAF8->unk_0x82 & (u8)(1 << i)) && score < fn_80236228(i)) {
                        better++;
                    }
                }
                fn_803894BC(self->mPlayerIndex, better + 1);
                fn_8038938C(self->mPlayerIndex, fn_80236228(self->mRanking[4 - self->mStep]));
                if (better != 0) {
                    UnkActor_nextMessage(self, self->mRanking[4 - self->mStep] + 0x48B);
                } else if (UnkActor_nextMessage(self, self->mRanking[4 - self->mStep] + 0x48F)) {
                    fn_80458F04(lbl_8053AF80, 0x01000027);
                }
                break;
            }
            case 5:
            default: {
                s32 count = fn_80138A30(lbl_8053AAF8);
                s32 total = 0;
                s32 bonus;
                s32 i;

                for (i = 0; i < count; i++) {
                    total += fn_80236228(i);
                }
                fn_80389254(self->mPlayerIndex, total);

                bonus = total / 999;
                if (bonus != 0) {
                    for (i = 0; i < bonus; i++) {
                        if (lbl_80529DEC.unk_0x24F < 99) {
                            lbl_80529DEC.unk_0x24F++;
                        } else {
                            lbl_80529DEC.unk_0x24F = 99;
                        }
                    }
                    fn_8038911C(self->mPlayerIndex, bonus);
                    UnkActor_nextMessage(self, 0x493);
                } else {
                    UnkActor_nextMessage(self, 0x495);
                }
                break;
            }
        }
    } else if (self->mState == 1) {
        fn_8022FF8C(self->mPlayerIndex, &rect, self->mLayer, self->mId, 1, 0);
        if (fn_803865B8(self->mPlayerIndex)) {
            if (self->mStep < 5) {
                if (self->mStep == 0) {
                    self->mStep = 5 - fn_80138A30(lbl_8053AAF8);
                } else {
                    self->mStep++;
                }
                self->mState = 0;
            } else {
                fn_80384C58(self->mPlayerIndex, self->mId);
                fn_803B8C74(lbl_80529DEC.unk_0x24F);
                fn_8013665C(lbl_8053AAF8, 10, 2);
                self->mState = 2;
            }
        }
    }
}
