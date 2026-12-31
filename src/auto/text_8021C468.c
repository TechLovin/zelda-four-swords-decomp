// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* Frame sequence, see text_8021C848.c */
typedef struct UnkStruct_8021CBA0 {
    /* 0x00 */ s32 unk_0x00; /* sequence type, 0-2 */
    /* 0x04 */ s32 unk_0x04; /* current value from the sequence */
    /* 0x08 */ s32 unk_0x08; /* frame index */
    /* 0x0C */ s32 unk_0x0C; /* time spent on this frame */
    /* 0x10 */ s32 unk_0x10; /* variant, 0-3 */
    /* 0x14 */ u8 unk_0x14;  /* finished */
} UnkStruct_8021CBA0;

/* One per player */
typedef struct UnkEntry_8021C468 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 unk_0x01;
    /* 0x04 */ s32 mPlayer;
    /* 0x08 */ Vec2f unk_0x08; /* the player's position */
    /* 0x10 */ Vec2f unk_0x10; /* position from fn_801C0FEC */
    /* 0x18 */ Vec3f unk_0x18; /* the player's position */
    /* 0x24 */ Vec3f unk_0x24;
    /* 0x30 */ UnkStruct_8021CBA0 mAnim;
} UnkEntry_8021C468; // size 0x48

typedef struct UnkStruct_804C7E70 UnkStruct_804C7E70;

extern f32 lbl_80534C00[]; // atan table

extern const f32 lbl_8053FCFC; /* 0.0f */
extern const f32 lbl_8053FD18; /* 32768.0f / 3.1415927f */

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
UnkStruct_804C7E70* fn_801C0D70(void);           // returns the lbl_804C7E70 singleton
u8 fn_801C0FEC(UnkStruct_804C7E70* self, const Vec3f* pos, Vec2f* out);
s32 fn_801F681C(u16 angle); // direction (0-3) of an angle
void fn_8021C9C4(UnkStruct_8021CBA0* self, s32 variant);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053FD18;
}

void fn_8021C468(UnkEntry_8021C468* entries) {
    Vec3f* pos;
    UnkEntry_8021C468* entry;
    s32 i;
    Vec2f target;

    for (i = 0, entry = entries; i < 4; i++, entry++) {
        if (fn_8023F264(i)) {
            pos = fn_8023E724(i);
            if (fn_801C0FEC(fn_801C0D70(), pos, &target)) {
                entry->unk_0x00 = 1;
                entry->unk_0x01 = 0;
                entry->mPlayer = i;
                pos = fn_8023E724(entry->mPlayer);
                entry->unk_0x08.x = pos->x;
                entry->unk_0x08.y = pos->y;
                entry->unk_0x10.x = target.x;
                entry->unk_0x10.y = target.y;
                pos = fn_8023E724(entry->mPlayer);
                entry->unk_0x18.x = pos->x;
                entry->unk_0x18.y = pos->y;
                entry->unk_0x18.z = pos->z;
                entry->unk_0x24.x = lbl_8053FCFC;
                entry->unk_0x24.y = lbl_8053FCFC;
                entry->unk_0x24.z = lbl_8053FCFC;
                fn_8021C9C4(&entry->mAnim,
                            fn_801F681C(atan2Angle(entry->unk_0x08.x - entry->unk_0x10.x, entry->unk_0x08.y - entry->unk_0x10.y)));
                continue;
            }
        }
        entry->unk_0x01 = 1;
    }
}
