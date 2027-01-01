// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkActor_801C0DCC {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x568 - 0x234];
    /* 0x568 */ s32 unk_0x568;
} UnkActor_801C0DCC;

typedef struct UnkActorGroup_801C0DCC {
    /* 0x00 */ u16 mFlags;
    /* 0x02 */ u16 unk_0x2;
    /* 0x04 */ u8 unk_0x4[0x8];
    /* 0x0C */ s32 mCount;
    /* 0x10 */ s32 mIds[16];
    /* 0x50 */ s32 unk_0x50;
} UnkActorGroup_801C0DCC;

void* fn_8011921C(void);
u8 fn_801186B0(void* self, s32 arg1);
void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
void fn_801F7AB8(void* manager, u32 type, s32 arg2);
void fn_801C186C(void* actor);
void fn_801C26FC(UnkActor_801C0DCC* actor);
void fn_801C272C(UnkActor_801C0DCC* actor);
void fn_801C27A8(UnkActor_801C0DCC* actor);

static inline UnkActor_801C0DCC* getActor(s32 id) {
    return fn_801F666C(fn_801F856C(), id);
}

static inline u32 getReadyCount(UnkActorGroup_801C0DCC* self) {
    s32 i;
    u16 readyCount = 0;

    for (i = 0; i < self->mCount; i++) {
        UnkActor_801C0DCC* actor = getActor(self->mIds[i]);
        if (actor != NULL && (actor->unk_0x230 & 0x8000)) {
            readyCount++;
        }
    }
    return readyCount;
}

static inline u32 isAllReady(UnkActorGroup_801C0DCC* self) {
    s32 i;
    u16 readyCount = 0;

    for (i = 0; i < self->mCount; i++) {
        UnkActor_801C0DCC* actor = getActor(self->mIds[i]);
        if (actor != NULL && (actor->unk_0x230 & 0x8000)) {
            readyCount++;
        }
    }
    return readyCount >= self->unk_0x2;
}

static inline void updateActors(UnkActorGroup_801C0DCC* self) {
    s32 i;
    u32 allReady = isAllReady(self);

    for (i = 0; i < self->mCount; i++) {
        UnkActor_801C0DCC* actor = getActor(self->mIds[i]);
        if (actor != NULL) {
            if (self->mFlags & 0x8) {
                fn_801C27A8(actor);
            }
            if ((self->mFlags & 0x10) && allReady) {
                fn_801C272C(actor);
            }
            if (self->mFlags & 0x20) {
                fn_801C26FC(actor);
            }
        }
    }

    self->mFlags &= ~0x28;
    if (allReady) {
        self->mFlags &= ~0x10;
    }
}

void fn_801C0DCC(UnkActorGroup_801C0DCC* self) {
    s32 i;

    if (self->mFlags & 0x100) {
        if (fn_801186B0(fn_8011921C(), 0xF)) {
            s32 id = self->unk_0x50;
            if (id >= 0) {
                UnkActor_801C0DCC* target = getActor(id);
                if (target != NULL) {
                    fn_801C186C(target);
                }
            }
            fn_801F7AB8(fn_801F856C(), 'HBMB', -1);
            for (i = 0; i < self->mCount; i++) {
                UnkActor_801C0DCC* actor = getActor(self->mIds[i]);
                if (actor != NULL) {
                    actor->unk_0x568 = 1;
                }
            }
            self->mFlags &= ~0x40;
            self->mFlags |= 0x400;
            self->mFlags &= ~0x100;
        }
    }

    if (self->mFlags & 0x200) {
        if (fn_801186B0(fn_8011921C(), 0xD)) {
            self->mFlags |= 0x80;
            self->mFlags &= ~0x200;
        }
    }

    if (self->mFlags & 0x38) {
        u32 allReady = getReadyCount(self) >= self->unk_0x2;

        for (i = 0; i < self->mCount; i++) {
            UnkActor_801C0DCC* actor = getActor(self->mIds[i]);
            if (actor != NULL) {
                if (self->mFlags & 0x8) {
                    fn_801C27A8(actor);
                }
                if ((self->mFlags & 0x10) && allReady) {
                    fn_801C272C(actor);
                }
                if (self->mFlags & 0x20) {
                    fn_801C26FC(actor);
                }
            }
        }

        self->mFlags &= ~0x28;
        if (allReady) {
            self->mFlags &= ~0x10;
        }
    }
}
