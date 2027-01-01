// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct RingIndex RingIndex;

typedef struct UnkRoute {
    /* 0x000 */ u8 unk_0x0[0x190];
    /* 0x190 */ u8 current;
} UnkRoute;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x108 - 0x94];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x244 - 0x10C];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248; // state, set by fn_801C3B7C
    /* 0x24C */ u8 unk_0x24C[0x32C - 0x24C];
    /* 0x32C */ Vec3f unk_0x32C;
    /* 0x338 */ u8 unk_0x338[0x358 - 0x338];
    /* 0x358 */ UnkRoute route;
    /* 0x4E9 */ u8 unk_0x4E9[0x564 - 0x4E9];
    /* 0x564 */ s32 unk_0x564; // step, set by fn_8021CDE4
    /* 0x568 */ s32 unk_0x568;
    /* 0x56C */ s32 unk_0x56C; // layer of unk_0x570
    /* 0x570 */ Vec3f unk_0x570;
    /* 0x57C */ s32 unk_0x57C; // layer of unk_0x580
    /* 0x580 */ Vec3f unk_0x580;
    /* 0x58C */ s32 unk_0x58C;
    /* 0x590 */ u8 unk_0x590[0x59E - 0x590];
    /* 0x59E */ u16 unk_0x59E;
} UnkActor;

extern const u16 lbl_8046A748[4][5];
extern const f32 lbl_8053FD30; /* 24.0f */
extern const f32 lbl_8053FD34;

/* Position of entry idx (0xFF: the current one). */
void fn_800FE294(Vec3f* dst, RingIndex* index, u8 idx);
void fn_801C3B7C(void* arg0, u32 arg1); // sets the actor's state
void fn_801CD0D0(const Vec3f* pos, Vec3f* result);
void fn_801CD150(const Vec3f* src, Vec3f* dst);
u8 fn_801CD2F8(s32 layer);
RingIndex* fn_80214244(UnkRoute* route);
void fn_80214254(UnkRoute* route, u8 current);
s32 fn_8021425C(UnkRoute* route, u8 index, s32 arg2, const Vec3f* pos, s32 layer);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_8021CDE4(UnkActor* self, s32 arg1) {
    self->unk_0x108 = self->unk_0x244;
    self->unk_0x568 = lbl_8046A748[arg1][0];
    switch (arg1) {
        case 1: {
            Vec3f target;

            if (fn_801CD2F8(self->mLayer)) {
                Vec3f pos;

                self->unk_0x58C = 2;
                Vec3f_set(&pos, self->unk_0x570.x, lbl_8053FD30 + self->unk_0x570.y, lbl_8053FD34);
                fn_801CD150(&pos, &self->unk_0x580);
            } else {
                self->unk_0x58C = 0;
                fn_801CD150(&self->mPos, &self->unk_0x580);
            }
            self->unk_0x57C = 8;
            self->unk_0x56C = self->mLayer;
            self->unk_0x570.x = self->mPos.x;
            self->unk_0x570.y = self->mPos.y;
            self->unk_0x570.z = self->mPos.z;
            fn_8021425C(&self->route, 1, (self->unk_0x090 >> 12) & 0xF, &self->unk_0x580, self->unk_0x57C);
            fn_80214254(&self->route, 1);
            fn_800FE294(&target, fn_80214244(&self->route), 0xFF);
            self->unk_0x32C.x = target.x;
            self->unk_0x32C.y = target.y;
            self->unk_0x32C.z = target.z;
            fn_801C3B7C(self, 0x19);
            break;
        }
        case 2:
            if (self->unk_0x564 == 0) {
                fn_801C3B7C(self, 0x2B);
            } else if (self->unk_0x564 == 1) {
                self->unk_0x58C = 1;
                self->unk_0x57C = 0;
                fn_801CD0D0(&self->mPos, &self->unk_0x580);
                self->unk_0x56C = self->mLayer;
                self->unk_0x570.x = self->mPos.x;
                self->unk_0x570.y = self->mPos.y;
                self->unk_0x570.z = self->mPos.z;
                fn_80214254(&self->route, 0);
                fn_801C3B7C(self, 0x1A);
            } else if (self->unk_0x564 == 3) {
                self->unk_0x568 = 1;
                if (self->unk_0x248 != 0x2A) {
                    fn_801C3B7C(self, 0x1B);
                }
            }
            break;
        case 3:
            self->unk_0x59E = 600;
            fn_801C3B7C(self, 0x2E);
            break;
    }
    self->unk_0x564 = arg1;
}
