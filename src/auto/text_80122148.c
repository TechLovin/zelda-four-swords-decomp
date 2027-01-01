// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ s32 unk_0x8; /* current animation */
    /* 0x0C */ u8 unk_0xC[0x38 - 0xC];
} AnimPlayer; /* size = 0x38 */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x98 - 0x18];
    /* 0x098 */ s32 unk_0x98; /* direction */
    /* 0x09C */ u8 unk_0x09C[0x11D - 0x9C];
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E[0x230 - 0x11E];
    /* 0x230 */ AnimPlayer mAnim;
    /* 0x268 */ u8 unk_0x268[0x331 - 0x268];
    /* 0x331 */ u8 unk_0x331;
    /* 0x332 */ u8 unk_0x332[0x344 - 0x332];
    /* 0x344 */ s32 unk_0x344;
    /* 0x348 */ u8 unk_0x348[0x374 - 0x348];
    /* 0x374 */ s32 unk_0x374; /* frames until the direction changes */
    /* 0x378 */ s32 unk_0x378;
    /* 0x37C */ f32 unk_0x37C;
} UnkActor;

extern const f32 lbl_8053C9B4; /* 0.0f */
extern const f32 lbl_8053C9BC; /* 16.0f */
extern const f32 lbl_8053C9C4; /* 0.5f */
extern const f32 lbl_8053C9FC; /* 5.0f */

s32 fn_801CD950(f32* value, f32 target, f32 step);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
u8 fn_8022D75C(s32 index);
s32 fn_8022EA0C(s32 index);
s32 fn_80230CFC(s32 index); /* the player's direction */
u8 fn_80234E30(s32 index);
u8 fn_80235448(s32 index);
u8 fn_8023BCD4(s32 index);
s32 fn_8023DE58(s32 index); /* the player's layer */
s32 fn_8023E10C(s32 index);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023E98C(s32 index);
s32 fn_8023ECF0(s32 index);
u8 fn_8023ED8C(s32 index);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

// Same as fn_8012285C, inlined here.
static inline s32 getPlayerIndex(UnkActor* self) {
    s32 index = self->unk_0x344;

    if (index < 0 || index >= 4) {
        return -1;
    }
    return fn_8022EA0C(index);
}

// The player that points at this one, or the player itself.
static inline s32 findLinkedPlayer(s32 player) {
    s32 result = player;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (player == fn_8023ECF0(i)) {
            result = i;
            break;
        }
    }
    return result;
}

static inline u8 isPlayerBusy(s32 player) {
    if (fn_80234E30(findLinkedPlayer(player)) || fn_80235448(player)) {
        return TRUE;
    }
    return FALSE;
}

static inline u8 isPairBusy(s32 linked, s32 player) {
    if (fn_80234E30(linked) || fn_80235448(player)) {
        return TRUE;
    }
    return FALSE;
}

// Same as fn_801216D0, inlined here.
static inline s32 findCarrier(UnkActor* self, s32 player) {
    s32 i;

    if (!fn_8023E98C(player)) {
        return -1;
    }
    for (i = 0; i < 4; i++) {
        if (fn_8023ED8C(i) && player == fn_8023ECF0(i) && fn_8022D75C(i)) {
            return i;
        }
    }
    return -1;
}

static inline s32 findOwnCarrier(UnkActor* self) {
    s32 i;
    s32 player = getPlayerIndex(self);

    if (!fn_8023E98C(player)) {
        return -1;
    }
    for (i = 0; i < 4; i++) {
        if (fn_8023ED8C(i) && player == fn_8023ECF0(i) && fn_8022D75C(i)) {
            return i;
        }
    }
    return -1;
}

/* fn_80122730 with useAltAnim = FALSE, delayed = TRUE */
static inline void setDirection(UnkActor* self, s32 direction) {
    if (direction < 0) {
        return;
    }
    self->unk_0x374++;
    if (self->unk_0x374 >= 10) {
        self->unk_0x374 = 10;
    }
    if (self->unk_0x374 < 10) {
        return;
    }
    self->unk_0x374 = 0;
    self->unk_0x98 = direction;
    if (direction != self->mAnim.unk_0x8) {
        fn_801D22DC(&self->mAnim, direction, 2, 0);
        fn_801D1F14(&self->mAnim, lbl_8053C9B4);
    }
}

void fn_80122148(UnkActor* self) {
    Vec3f pos;
    s32 carrier;
    s32 linked;
    s32 i;
    s32 player;

    if (getPlayerIndex(self) < 0) {
        return;
    }

    player = getPlayerIndex(self);
    linked = player;
    for (i = 0; i < 4; i++) {
        if (player == fn_8023ECF0(i)) {
            linked = i;
            break;
        }
    }
    if (isPairBusy(linked, player) || !fn_8023BCD4(getPlayerIndex(self))) {
        self->unk_0x11D = 0;
    } else {
        self->unk_0x11D = 1;
    }

    self->unk_0x331 = 0;
    Vec3f_copy(&pos, fn_8023E724(getPlayerIndex(self)));
    carrier = findCarrier(self, getPlayerIndex(self));
    if (carrier >= 0 && carrier != getPlayerIndex(self)) {
        pos.z = fn_8023E724(carrier)->z;
    }

    self->unk_0x98 = fn_80230CFC(getPlayerIndex(self));
    switch (self->unk_0x98) {
        case 0:
            pos.x -= lbl_8053C9BC;
            break;
        case 1:
            pos.x += lbl_8053C9BC;
            break;
        case 2:
            pos.y -= lbl_8053C9BC;
            break;
        case 3:
            pos.y += lbl_8053C9BC;
            break;
    }
    self->unk_0x37C = lbl_8053C9C4;
    if (fn_8023DE58(getPlayerIndex(self)) == fn_8023E10C(getPlayerIndex(self))) {
        self->mPos.x = pos.x;
        self->mPos.y = pos.y;
        self->mPos.z = pos.z;
    } else {
        fn_801CD950(&self->mPos.x, pos.x, lbl_8053C9FC);
        fn_801CD950(&self->mPos.y, pos.y, lbl_8053C9FC);
    }
    setDirection(self, fn_80230CFC(getPlayerIndex(self)));
}
