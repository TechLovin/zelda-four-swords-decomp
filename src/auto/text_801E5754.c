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

typedef struct UnkSub_8021BD18 {
    /* 0x0 */ s32 mFrame;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
} UnkSub_8021BD18;

/* A player pulled in by the actor. */
typedef struct UnkStruct_801D789C {
    /* 0x00 */ u8 mIsCaught;
    /* 0x04 */ s32 mCooldown;
    /* 0x08 */ s32 mCaughtTime;
    /* 0x0C */ UnkSub_8021BD18 mAnim;
} UnkStruct_801D789C; // size 0x18

/* See fn_801EB00C. */
typedef struct UnkStruct_801EB950 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ u8 unk_0x0C[0x14 - 0xC];
    /* 0x14 */ f32 mMaxHeight;
    /* 0x18 */ f32 mInnerRadius;
    /* 0x1C */ u8 unk_0x1C[0x60 - 0x1C];
} UnkStruct_801EB950; // size 0x60

/* Same object as the one constructed in text_801D686C.c. */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ Vec3f mPrevPos;
    /* 0x024 */ u8 unk_0x024[0x114 - 0x24];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x230 - 0x118];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x2A8 - 0x234];
    /* 0x2A8 */ UnkStruct_801D789C mPlayers[4];
    /* 0x308 */ u8 unk_0x308[0x464 - 0x308];
    /* 0x464 */ UnkStruct_801EB950 unk_0x464;
} UnkActor;

extern const f32 lbl_8053F578; /* 0.0f */

u8 fn_801D08B4(UnkActor* self, s32 player, const Vec3f* pos, f32 range); /* is the player in range */
void fn_801D789C(UnkStruct_801D789C* self);
void fn_801EB00C(UnkStruct_801EB950* self, const Vec3f* pos, Vec3f* offset);
void fn_8021BCBC(UnkSub_8021BD18* self);
void fn_8021BD18(UnkSub_8021BD18* self, s32 type);
void fn_8022CB94(s32 player);
void fn_8022CD48(s32 player);
u8 fn_8022D75C(s32 player);
u8 fn_802300EC(s32 player);
u8 fn_80230188(s32 player);
s32 fn_80230224(s32 player, s32 arg1);
s32 fn_80230498(s32 player, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 fn_80230AD4(s32 player);
void fn_80230C6C(s32 player);
s32 fn_80230CFC(s32 player); /* the player's direction */
void fn_80236074(s32 player, s32 arg1, u8 arg2);
u8 fn_80236B50(s32 player);
u8 fn_80236BEC(s32 player);
u8 fn_80238548(s32 player, s32 arg1, Vec2f* direction, s32 arg3);
s32 fn_8023DE58(s32 player); /* the player's layer */
void fn_8023DFF4(s32 player, const Vec3f* velocity);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline s32 UnkActor_getLayer(const UnkActor* self) {
    return self->mLayer;
}

static inline u8 isPlayerInLayer(s32 player, s32 layer) {
    return layer == fn_8023DE58(player);
}

/* lets go of the players who left, died or changed layer */
static inline void UnkActor_releaseLostPlayers(UnkActor* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->mPlayers[i].mIsCaught) {
            if (!fn_8023F264(i) || fn_80236B50(i) || fn_8022D75C(i) || !isPlayerInLayer(i, self->mLayer)) {
                UnkStruct_801D789C* player = &self->mPlayers[i];

                fn_801D789C(player);
                player->mIsCaught = FALSE;
                if (fn_80230188(i)) {
                    fn_80230224(i, 0);
                }
            }
        }
    }
}

static inline u8 UnkStruct_801D789C_isCoolingDown(const UnkStruct_801D789C* self) {
    return self->mCooldown > 0;
}

static inline void UnkStruct_801D789C_updateCooldown(UnkStruct_801D789C* self) {
    if (self->mCooldown > 0) {
        self->mCooldown--;
    }
}

void fn_801E5754(UnkActor* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->mPlayers[i].mIsCaught) {
            if (!fn_8023F264(i) || fn_80236B50(i) || fn_8022D75C(i) || !isPlayerInLayer(i, self->mLayer)) {
                UnkStruct_801D789C_release(&self->mPlayers[i]);
                if (fn_80230188(i)) {
                    fn_80230224(i, 0);
                }
            }
        }
    }

    for (i = 0; i < 4; i++) {
        if (self->mPlayers[i].mCooldown > 0) {
            UnkStruct_801D789C_updateCooldown(&self->mPlayers[i]);
        } else if (self->mPlayers[i].mIsCaught || fn_801D08B4(self, i, &self->mPos, self->unk_0x464.mInnerRadius)) {
            Vec3f pos;
            Vec3f drawPos;
            Vec3f pull;
            Vec2f direction;
            f32 moveX;
            f32 moveY;
            const Vec3f* playerPos;

            moveY = self->mPos.y - self->mPrevPos.y;
            moveX = self->mPos.x - self->mPrevPos.x;
            playerPos = fn_8023E724(i);
            pos.x = playerPos->x;
            pos.y = playerPos->y;
            pos.z = playerPos->z;
            if (self->mPlayers[i].mIsCaught) {
                pos.x += moveX;
                pos.y += moveY;
                if (self->mFlags & 0x4000) {
                    self->mPlayers[i].mCaughtTime++;
                    if (self->mPlayers[i].mCaughtTime % 40 == 0) {
                        fn_80236074(i, 10, 0);
                    }
                }
            }

            fn_801EB00C(&self->unk_0x464, &pos, &pull);
            if (pull.z > lbl_8053F578) {
                if ((self->mFlags & 0x4000) && !fn_80230188(i) && fn_802300EC(i) && !fn_80236BEC(i)) {
                    fn_80230C6C(i);
                    fn_80230AD4(i);
                    self->mPlayers[i].mIsCaught = TRUE;
                    fn_8021BD18(&self->mPlayers[i].mAnim, fn_80230CFC(i));
                }
                if (!fn_80230188(i)) {
                    if ((self->mFlags & 0x4000) && !fn_80236BEC(i)) {
                        pull.x += moveX;
                        pull.y += moveY;
                        fn_8023DFF4(i, &pull);
                        fn_8022CD48(i);
                    }
                } else {
                    u8 isReleased;
                    u8 isSwallowed;
                    u8 isHurt;

                    Vec3f_set(&drawPos, pos.x, pos.y, pos.z);
                    Vec3f_add(&drawPos, &pull);
                    fn_8021BCBC(&self->mPlayers[i].mAnim);
                    fn_80230498(i, &drawPos, self->mPlayers[i].mAnim.mFrame, 0xFF, -0x80, -0x80, 0);
                    fn_8022CB94(i);

                    isReleased = FALSE;
                    isSwallowed = FALSE;
                    isHurt = FALSE;
                    Vec2f_set(&direction, pos.x, pos.y);
                    direction.x -= pull.x;
                    direction.y -= pull.y;
                    if (!(self->mFlags & 0x4000)) {
                        isReleased = TRUE;
                        isHurt = fn_80238548(i, 0, &direction, 0x19);
                    } else if (drawPos.z > self->unk_0x464.mMaxHeight) {
                        isSwallowed = TRUE;
                        isHurt = fn_80238548(i, self->unk_0x114, &direction, 0x17);
                    }
                    if (isReleased || isSwallowed) {
                        fn_80230224(i, 0);
                        fn_801D789C(&self->mPlayers[i]);
                        self->mPlayers[i].mIsCaught = FALSE;
                        if (isHurt) {
                            self->mPlayers[i].mCooldown = 120;
                        } else {
                            self->mPlayers[i].mCooldown = 30;
                        }
                    }
                }
            } else if ((self->mFlags & 0x4000) && !(fn_8023E724(i)->z >= self->unk_0x464.mMaxHeight) && !fn_80236BEC(i)) {
                fn_8023DFF4(i, &pull);
                fn_8022CD48(i);
            }
        }
    }
}
