// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_801B2000 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x8];
    /* 0x010 */ f32 unk_0x010;
    /* 0x014 */ u8 unk_0x014[0x244];
    /* 0x258 */ u8 unk_0x258;
    /* 0x259 */ u8 unk_0x259[0x2F];
    /* 0x288 */ Vec3f unk_0x288[4]; /* one position per player */
} UnkStruct_801B2000;

extern const f32 lbl_8053E8E0; /* 1.0f */
extern const f32 lbl_8053E908; /* 0.3f */

void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);
s32 fn_802303FC(s32 index, const Vec3f* pos, u8 arg2);
void fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void fn_80230BF4(s32 index, s32 value);
s32 fn_8023DE58(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);

static inline s32 UnkStruct_801B2000_GetUnk4(UnkStruct_801B2000* self) {
    return self->unk_0x004;
}

static inline f32 fabsf(f32 x) {
    return (f32)__fabs(x);
}

void fn_801B2000(UnkStruct_801B2000* self, s32 arg1, f32 height) {
    f32 targetY = self->unk_0x010;
    s32 i;

    targetY -= height;
    for (i = 0; i < 4; i++) {
        if (fn_8023F264(i) && UnkStruct_801B2000_GetUnk4(self) == fn_8023DE58(i)) {
            Vec3f* pos = fn_8023E724(i);

            self->unk_0x288[i].x = pos->x;
            self->unk_0x288[i].y = pos->y;
            self->unk_0x288[i].z = pos->z;
            if (arg1 == 0) {
                if (self->unk_0x258 == 1) {
                    self->unk_0x288[i].y = targetY;
                }
                fn_80230498(i, &self->unk_0x288[i], 0x3E, 0xFF, -0x80, -0x80, 1);
            } else {
                fn_801F71A4(&self->unk_0x288[i].y, targetY, lbl_8053E908, lbl_8053E8E0);
                fn_80230BF4(i, 2);
                fn_802303FC(i, &self->unk_0x288[i], 0xFF);
                if (fabsf(fn_8023E724(i)->y - targetY) < lbl_8053E8E0) {
                    self->unk_0x258 = 1;
                }
            }
        }
    }
}
