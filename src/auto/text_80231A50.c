// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2i {
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
} Vec2i;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x3B4];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0xCAC - 0x3B8];
    /* 0xCAC */ u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
    /* 0x14 */ u8 unk_0x14[0x6C - 0x14];
    /* 0x6C */ u8 unk_0x6C;
    /* 0x6D */ u8 unk_0x6D;
    /* 0x6E */ u8 unk_0x6E;
    /* 0x6F */ u8 unk_0x6F;
    /* 0x70 */ u8 unk_0x70;
    /* 0x71 */ u8 unk_0x71;
    /* 0x72 */ u8 unk_0x72;
    /* 0x73 */ u8 unk_0x73;
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;
extern f32 lbl_80539D44[]; /* __float_epsilon */
extern const f32 lbl_8054000C; /* 32.0f */

u8 fn_80240670(UnkPlayer* player);                    /* player can't act */
u8 fn_802527B0(UnkPlayer* player, Vec2i* direction); /* is the player leaving the screen, and where to? */

static inline u8 getUnk6C(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x6C;
}

static inline u8 getUnk6D(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x6D;
}

static inline u8 getUnk6E(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x6E;
}

static inline u8 getUnk6F(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x6F;
}

static inline u8 getUnk70(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x70;
}

static inline u8 getUnk71(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x71;
}

static inline u8 getUnk72(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x72;
}

static inline u8 getUnk73(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x73;
}

/* same as fn_8022ADFC */
static inline u8 isAnyFlagSet(void) {
    if (lbl_8053AC90 == NULL) {
        return FALSE;
    }
    if (getUnk6C()) {
        return TRUE;
    }
    if (getUnk6D()) {
        return TRUE;
    }
    if (getUnk6E()) {
        return TRUE;
    }
    if (getUnk6F()) {
        return TRUE;
    }
    if (getUnk70()) {
        return TRUE;
    }
    if (getUnk71()) {
        return TRUE;
    }
    if (getUnk72()) {
        return TRUE;
    }
    return FALSE;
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

static inline u8 isPlayerInactive(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return FALSE;
    }
    if (!isPlayerActive(index)) {
        return TRUE;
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

static inline u8 isZeroDirection(s32 x, s32 y) {
    return x * x + y * y <= (s32)(lbl_8054000C * lbl_80539D44[0]);
}

static inline u8 isSameDirection(s32 x, s32 y, const Vec2i* other) {
    u8 result = FALSE;
    if (x == other->x && y == other->y) {
        result = TRUE;
    }
    return result;
}

s32 fn_80231A50(void) {
    Vec2i direction;
    s32 result;
    s32 i;

    if (isAnyFlagSet()) {
        return -1;
    }
    if (getUnk73()) {
        return -1;
    }

    direction.x = 0;
    direction.y = 0;
    result = -1;
    for (i = 0; i < 4; i++) {
        UnkPlayer* player = lbl_8053AC90->unk_0x4[i];

        if (player != NULL && isPlayerActive(i) && !isPlayerInactive(i)) {
            Vec2i playerDirection;

            if (!fn_802527B0(player, &playerDirection)) {
                if (result == -1) {
                    result = i;
                } else {
                    return -1;
                }
            } else if (isZeroDirection(direction.x, direction.y)) {
                direction.x = playerDirection.x;
                direction.y = playerDirection.y;
            } else if (!isSameDirection(direction.x, direction.y, &playerDirection)) {
                return -1;
            }
        }
    }

    if (result < 0) {
        return -1;
    }
    if (getPlayerLayer(result) < 8) {
        return -1;
    }
    return result;
}
