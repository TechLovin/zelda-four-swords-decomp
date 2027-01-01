// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x1A0 - 0x18];
    /* 0x1A0 */ u32 mName; // four-character code
} UnkActor;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x2F4 - 0x14];
    /* 0x02F4 */ Vec3f unk_0x2F4; // position of the carried actor
    /* 0x0300 */ u8 unk_0x300[0xD64 - 0x300];
    /* 0x0D64 */ u8 unk_0xD64;
    /* 0x0D65 */ u8 unk_0xD65[0xD68 - 0xD65];
    /* 0x0D68 */ s32 unk_0xD68; // actor id
    /* 0x0D6C */ u32 mActorName;
    /* 0x0D70 */ s32 unk_0xD70; // player index, 0-3 when valid
    /* 0x0D74 */ s32 unk_0xD74;
    /* 0x0D78 */ u8 unk_0xD78[0xD88 - 0xD78];
    /* 0x0D88 */ s32 unk_0xD88; // actor id, negative for none
    /* 0x0D8C */ u8 unk_0xD8C[0x1174 - 0xD8C];
    /* 0x1174 */ u8 unk_0x1174;
} UnkPlayer;

extern const f32 lbl_80540150; /* 0.0f */

u8 fn_801F36D4(UnkActor* actor, s32 player);
void fn_801F3744(UnkActor* actor, s32 player);
UnkActor* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
u8 fn_80240808(UnkPlayer* player); // has a leader
u8 fn_80241230(UnkPlayer* player);
u8 fn_802412A4(UnkPlayer* player);
u8 fn_802413E8(UnkPlayer* player);
s32 fn_802486A0(UnkPlayer* player);
u8 fn_8024BBB0(UnkPlayer* player);
void fn_8024F0E8(UnkPlayer* player, u32 sound);
typedef enum UnkPlayerState {
    UNK_PLAYER_STATE_11 = 0x11,
    UNK_PLAYER_STATE_12 = 0x12
} UnkPlayerState;

u8 fn_80251AEC(UnkPlayer* player, UnkPlayerState state);
u8 fn_80270A8C(UnkPlayer* player);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline u8 UnkPlayer_isUnk0xD64Set(UnkPlayer* player) {
    return player->unk_0xD64 == 1;
}

static inline u8 UnkPlayer_checkUnk0xD64(UnkPlayer* player) {
    u8 isSet = UnkPlayer_isUnk0xD64Set(player);

    return isSet != FALSE;
}

static inline u8 UnkPlayer_isUnk0xD68Set(UnkPlayer* player) {
    if (((player->unk_0xD70 >= 0 && player->unk_0xD70 < 4) || player->unk_0xD68 >= 0) && player->unk_0xD64 == 0) {
        return TRUE;
    }
    return FALSE;
}

// fn_8025EF68
static inline BOOL UnkPlayer_setUnk0xD88(UnkPlayer* player, s32 id) {
    UnkActor* actor;

    if (player->unk_0xD88 == id) {
        return TRUE;
    }
    if (player->unk_0xD88 >= 0) {
        return FALSE;
    }
    actor = fn_801F666C(fn_801F856C(), id);
    if (actor != NULL) {
        if (fn_801F36D4(actor, player->mIndex)) {
            player->unk_0xD88 = id;
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

// fn_8025F2CC
static inline u8 UnkPlayer_canCarry(UnkPlayer* player) {
    u8 isSet;

    if (fn_80270A8C(player)) {
        return FALSE;
    }
    isSet = UnkPlayer_isUnk0xD64Set(player);
    if (isSet) {
        return FALSE;
    }
    isSet = UnkPlayer_isUnk0xD68Set(player);
    if (isSet) {
        return FALSE;
    }
    if (fn_8024BBB0(player)) {
        return FALSE;
    }
    if (fn_80241230(player)) {
        return FALSE;
    }
    if (fn_802412A4(player)) {
        return FALSE;
    }
    if (fn_802413E8(player)) {
        return FALSE;
    }
    if (player->mPos.z > lbl_80540150) {
        return FALSE;
    }
    if (player->unk_0xD88 < 0 && fn_80240808(player) && fn_802486A0(player) == 5) {
        return FALSE;
    }
    return TRUE;
}

BOOL fn_8025EFFC(UnkPlayer* self, s32 id, u8 arg2, u8 arg3) {
    UnkActor* actor;
    s32 state;
    u8 isSet;

    if (arg3) {
        if ((isSet = UnkPlayer_isUnk0xD64Set(self)) || (isSet = UnkPlayer_isUnk0xD68Set(self)) ||
            fn_80241230(self) || fn_802412A4(self)) {
            UnkPlayer_setUnk0xD88(self, id);
            return TRUE;
        }
    } else if (!UnkPlayer_canCarry(self)) {
        return FALSE;
    }

    actor = fn_801F666C(fn_801F856C(), id);
    if (actor != NULL) {
        state = 0x12;
        if (arg2) {
            state = 0x11;
        }
        if (fn_80251AEC(self, state)) {
            self->unk_0xD88 = -1;
            self->mActorName = actor->mName;
            Vec3f_copy(&self->unk_0x2F4, &actor->mPos);
            self->unk_0xD64 = 1;
            self->unk_0xD68 = id;
            fn_801F3744(actor, self->mIndex);
            self->unk_0xD74 = 3;
            self->unk_0x1174 = 1;
            fn_8024F0E8(self, 0x20022);
            return TRUE;
        }
    }
    return FALSE;
}
