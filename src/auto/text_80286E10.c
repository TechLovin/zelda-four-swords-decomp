// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x0008[0x11EC - 0x8];
    /* 0x11EC */ s32 unk_0x11EC; /* player index */
    /* 0x11F0 */ u8 unk_0x11F0[0x1216 - 0x11F0];
    /* 0x1216 */ u8 unk_0x1216;
    /* 0x1217 */ u8 unk_0x1217[0x121E - 0x1217];
    /* 0x121E */ u8 unk_0x121E;
    /* 0x121F */ u8 unk_0x121F[0x1220 - 0x121F];
    /* 0x1220 */ s32 unk_0x1220;
    /* 0x1224 */ s32 mTurn;
} UnkPlayer;

extern void* lbl_8053AD30;     /* global instance */
extern const f32 lbl_80540410;

u8 fn_8022BC38(s32 index, s32 layer, const Vec3f* pos);
u8 fn_8022D75C(s32 index);
u8 fn_8022E438(s32 index, s32 otherIndex); /* are two players in the same group */
s32 fn_8022EA0C(s32 index);                /* the player whose turn it is in this player's group */
u8 fn_80230188(s32 index);
void fn_80230FD0(s32 index, s32 arg1);
s32 fn_8023105C(s32 index);
u8 fn_802310F8(s32 index);
u8 fn_80233DA4(s32 index);
u8 fn_80233EDC(s32 index);
u8 fn_80234134(s32 index);
u8 fn_80234C5C(s32 index);
u8 fn_80234CF8(s32 index);
u8 fn_80234E30(s32 index);
u8 fn_80234ECC(s32 index);
u8 fn_80235274(s32 index);
u8 fn_802353AC(s32 index);
u8 fn_80235744(s32 index);
u8 fn_80236B50(s32 index);
s32 fn_8023DE58(s32 index);    /* the player's layer */
Vec3f* fn_8023E724(s32 index); /* the player's position */
u8 fn_8023EA28(s32 index);
s32 fn_8023ECF0(s32 index);
u8 fn_8023ED8C(s32 index);
u8 fn_80240808(UnkPlayer* player); /* has a leader */
void fn_80248004(UnkPlayer* player, s32 arg1, u8 arg2);
s32 fn_802486A0(UnkPlayer* player);
s32 fn_80248970(UnkPlayer* player); /* number of players in the group */
u32 fn_80309D6C(void* self, s32 port, u32 mask);
s32 fn_8030AAF4(s32 player);

/* whether a player of the same group is in a state that forbids changing the turn */
static inline u8 isGroupBusy(UnkPlayer* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (fn_8022E438(self->mIndex, i) && (fn_80236B50(i) || fn_8022D75C(i))) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_80286E10(UnkPlayer* self) {
    s32 i;
    s32 player;

    if (self->unk_0x1220 > 0 || self->unk_0x1216 == 1) {
        return;
    }

    for (i = 0; i < 4; i++) {
        if (fn_8022E438(self->mIndex, i) && (fn_80236B50(i) || fn_8022D75C(i))) {
            return;
        }
    }

    if (fn_80240808(self)) {
        return;
    }

    player = self->mIndex;
    if (fn_802486A0(self) == 4) {
        player = fn_8022EA0C(self->mIndex);
    }

    if (!fn_80230188(player) && fn_8023E724(player)->z <= lbl_80540410 && !fn_8023EA28(player) &&
        !fn_80234ECC(player) && !fn_80235274(player) && !fn_80234CF8(player) && !fn_80234C5C(player) &&
        !fn_80235744(player) && !fn_802353AC(player) && !fn_80233DA4(player) && !fn_80233EDC(player) &&
        !fn_80234E30(player) && fn_80248970(self) >= 2 && self->unk_0x121E == 0 &&
        fn_80309D6C(lbl_8053AD30, fn_8030AAF4(self->unk_0x11EC), 0x400) != 0) {
        if (fn_802486A0(self) == 4) {
            s32 oldTurn = self->mTurn;
            s32 current = fn_8022EA0C(self->mIndex);
            s32 next;

            do {
                self->mTurn++;
                if (self->mTurn >= fn_80248970(self)) {
                    self->mTurn = 0;
                }
                next = fn_8022EA0C(self->mIndex);
                if (!fn_80234134(next) && !fn_8023EA28(next) &&
                    fn_8022BC38(next, fn_8023DE58(current), fn_8023E724(current))) {
                    break;
                }
            } while (oldTurn != self->mTurn);

            if (oldTurn != self->mTurn) {
                fn_80230FD0(next, 0x10010);
                if (fn_8023ED8C(current)) {
                    fn_8023105C(fn_8023ECF0(current));
                    fn_802310F8(current);
                }
            }
        } else {
            fn_80248004(self, 4, 1);
        }
    }
}
