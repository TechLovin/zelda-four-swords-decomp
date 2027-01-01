// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size: 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct UnkActor_802BFF30 {
    /* 0x000 */ u8 unk_0x000[0x238];
    /* 0x238 */ s32 unk_0x238; // index into lbl_8046D4F0
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x244 - 0x240];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x264 - 0x248];
    /* 0x264 */ u32 unk_0x264;
    /* 0x268 */ Vec2f unk_0x268;
    /* 0x270 */ u32 unk_0x270;
} UnkActor_802BFF30;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

extern const s32 lbl_8046D4F0[23];
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD70;
extern const f32 lbl_80540C38; /* 1.0f */
extern const f32 lbl_80540C3C; /* 12.0f */

void* fn_801F856C(void);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 player);
u8 fn_8023077C(void);
u8 fn_802308E0(s32 player);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
void* fn_802D6A9C(void);
void fn_802D6F38(void* self, u32 arg1, Vec2f pos, u32 arg3, u8 add);
void fn_8037AE30(void* self);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

/* the player itself if it has no leader */
static inline void findLeader(int player, s32* leader) {
    *leader = player;
    if (fn_8022F514(player)) {
        *leader = fn_8022F3DC(player);
    }
}

static inline void findPlayerLeader(int player, int* leader) {
    *leader = player;
    if (fn_8022F514(player)) {
        *leader = fn_8022F3DC(player);
    }
}

static inline s32 getLeader(int player) {
    int leader = player;
    if (fn_8022F514(player)) {
        leader = fn_8022F3DC(player);
    }
    return leader;
}

/* spawn parameters of 'IMUP' */
static inline s32 makeParams(s32 image, s32 owner, s32 type, s32 target) {
    return image + (owner << 26) + (type << 28) + (target << 24);
}

u8 fn_802BFF30(UnkActor_802BFF30* self, s32 player) {
    s32 index;
    s32 i;
    s32 leader;

    findLeader(player, &leader);
    if (lbl_8053AAF8->unk_0x7E == 1) {
        if (!fn_802308E0(leader)) {
            return FALSE;
        }
    } else {
        if (!fn_8023077C()) {
            return FALSE;
        }
        fn_8037AE30(lbl_8053AD70);
    }

    index = self->unk_0x238;
    if (self->unk_0x23C == 2) {
        index += 11;
    }

    for (i = 0; i < 4; i++) {
        Vec3f playerPos;
        Vec3f pos;

        Vec3f_copy(&playerPos, fn_8023E724(i));
        Vec3f_set(&pos, lbl_80540C38 + playerPos.x, playerPos.y - lbl_80540C3C, playerPos.z);

        if (lbl_8053AAF8->unk_0x7E == 1) {
            if (fn_8022F514(i) == TRUE) {
                if (leader == fn_8022F3DC(i)) {
                    if (i == player) {
                        s32 params = (i << 24) + (lbl_8046D4F0[index] + (player << 26));
                        s32 layer = fn_8023DE58(i);
                        fn_801F9484(fn_801F856C(), 'IMUP', layer, &pos, params, -1, -1);
                    } else {
                        s32 params = (i << 24) + (0x30000000 + (lbl_8046D4F0[index] + (player << 26)));
                        s32 layer = fn_8023DE58(i);
                        fn_801F9484(fn_801F856C(), 'IMUP', layer, &pos, params, -1, -1);
                    }
                }
            } else if (i == leader) {
                if (i == player) {
                    s32 params = (i << 24) + (lbl_8046D4F0[index] + (player << 26));
                    s32 layer = fn_8023DE58(i);
                    fn_801F9484(fn_801F856C(), 'IMUP', layer, &pos, params, -1, -1);
                } else {
                    s32 params = (i << 24) + (0x30000000 + (lbl_8046D4F0[index] + (player << 26)));
                    s32 layer = fn_8023DE58(i);
                    fn_801F9484(fn_801F856C(), 'IMUP', layer, &pos, params, -1, -1);
                }
            }
        } else if (i == player) {
            s32 params = (i << 24) + (lbl_8046D4F0[index] + (player << 26));
            s32 layer = fn_8023DE58(i);
            fn_801F9484(fn_801F856C(), 'IMUP', layer, &pos, params, -1, -1);
        } else {
            s32 params = (i << 24) + (0x30000000 + (lbl_8046D4F0[index] + (player << 26)));
            s32 layer = fn_8023DE58(i);
            fn_801F9484(fn_801F856C(), 'IMUP', layer, &pos, params, -1, -1);
        }
    }

    if (self->unk_0x244 >= 0) {
        fn_802D6F38(fn_802D6A9C(), self->unk_0x264, self->unk_0x268, self->unk_0x270, FALSE);
    }
    return TRUE;
}
