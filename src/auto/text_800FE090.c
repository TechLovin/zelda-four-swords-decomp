/* Functions from 0x800FE090 to 0x800FE2E4, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkEntry_800FD498 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 mType;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x78];
    /* 0x90 */ u32 mFlags;
} UnkEntry_800FD498;

typedef struct UnkStruct_800FD498 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 unk_0x01;
    /* 0x02 */ u8 unk_0x02;
    /* 0x03 */ u8 unk_0x03;
    /* 0x04 */ UnkEntry_800FD498* mEntries[1];
} UnkStruct_800FD498;

extern const f32 lbl_8053C0B4; /* 0.5f */
extern const f32 lbl_8053C0B8; /* 0.0f */
extern const f32 lbl_8053C0C0; /* 3.0f */
extern const f32 lbl_8053C0D4; /* 10.0f */

static inline f32 sqrtf(f32 x) {
    f32 guess;

    if (x <= lbl_8053C0B8) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_8053C0B4 * guess * (lbl_8053C0C0 - x * (guess * guess)));
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

s32 fn_800FE090(UnkStruct_800FD498* self, const Vec3f* pos, Vec3f* target) {
    s32 result = 0;
    const UnkEntry_800FD498* entry;
    f32 dx = self->mEntries[self->unk_0x03]->mPos.x - pos->x;
    f32 dy = self->mEntries[self->unk_0x03]->mPos.y - pos->y;

    if (sqrtf(dx * dx + dy * dy) < lbl_8053C0D4) {
        u32 endType;
        u8 index = self->unk_0x03;

        endType = self->mEntries[index]->mFlags & 3;
        result = 2;
        if (index == 0) {
            result = 1;
            if ((self->mEntries[self->unk_0x02 - 1]->mFlags & 3) == 2 && self->unk_0x01 == 1) {
                self->unk_0x01 = 0;
            }
        } else if (index == self->unk_0x02 - 1) {
            result = 3;
            if (endType != 1) {
                if (endType != 2) {
                    goto end;
                }
                self->unk_0x01 ^= 1;
            }
        }

        if (self->unk_0x01 == 0) {
            self->unk_0x03++;
        } else {
            self->unk_0x03--;
        }
        if (self->unk_0x03 == self->unk_0x02) {
            self->unk_0x03 = 0;
        }
        if (self->unk_0x03 == 0xFF) {
            self->unk_0x03 = self->unk_0x02 - 1;
        }
    }

end:
    entry = self->mEntries[self->unk_0x03];
    target->x = entry->mPos.x;
    target->y = entry->mPos.y;
    target->z = entry->mPos.z;
    return result;
}

u32 fn_800FE21C(UnkStruct_800FD498* self, u8 idx) {
    if (idx == 0xFF) {
        return self->mEntries[self->unk_0x03]->mFlags >> 24;
    }
    return self->mEntries[idx]->mFlags >> 24;
}

s32 fn_800FE25C(UnkStruct_800FD498* self, u8 idx) {
    if (idx == 0xFF) {
        return self->mEntries[self->unk_0x03]->mType;
    }
    return self->mEntries[idx]->mType;
}

void fn_800FE294(Vec3f* dst, UnkStruct_800FD498* self, u8 idx) {
    if (idx == 0xFF) {
        Vec3f_copy(dst, &self->mEntries[self->unk_0x03]->mPos);
    } else {
        Vec3f_copy(dst, &self->mEntries[idx]->mPos);
    }
}

