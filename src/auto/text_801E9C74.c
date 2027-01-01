// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct UnkActor;
struct UnkStruct_8053AB10;

struct GXTexObj {
    u32 dummy[8];
};

struct GXTlutObj {
    u32 dummy[3];
};

struct UnkEntry_801EA75C {
    /* 0x0 */ UnkActor* actor;
    /* 0x4 */ u8 type;
    /* 0x8 */ s32 unk_0x8;
}; /* size 0xC */

struct UnkList_801EA75C {
    /* 0x00 */ UnkEntry_801EA75C entries[8];
    /* 0x60 */ s32 count;
    /* 0x64 */ s32 mActorIds[4]; /* actors registered without a slot id */
    /* 0x74 */ s32 mActorIdCount;
}; /* size 0x78 */

/* Same object as in text_801EA384.c */
struct UnkStruct_804CA358 {
    /* 0x000 */ UnkList_801EA75C mLists[2];
    /* 0x0F0 */ u8 mCurrent;
    /* 0x0F4 */ GXTexObj mTexObjs[3];
    /* 0x154 */ GXTlutObj mTlutObjs[3];
    /* 0x178 */ f32 mAspects[3]; /* height / width of each texture */
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_8005A464(s32 attr, s32 type);                                               /* GXSetVtxDesc */
void fn_8005AD7C(void);                                                             /* GXClearVtxDesc */
void fn_8005ADB4(s32 fmt, s32 attr, s32 count, s32 type, u8 frac);                  /* GXSetVtxAttrFmt */
void fn_8005B6BC(s32 coord, s32 func, s32 src, u32 mtx, u8 normalize, u32 postMtx); /* GXSetTexCoordGen2 */
void fn_8005B93C(u8 numTexGens);                                                    /* GXSetNumTexGens */
void fn_8005C46C(s32 cullMode);                                                     /* GXSetCullMode */
void fn_8005D3C8(u8 numChans);                                                      /* GXSetNumChans */
void fn_8005DC74(GXTexObj* obj, s32 id);                                            /* GXLoadTexObj */
void fn_8005DD00(GXTlutObj* obj, u32 index);                                        /* GXLoadTlut */
void fn_8005E8B8(u8 numIndStages);                                                  /* GXSetNumIndStages */
void fn_8005E9E0(s32 stage, s32 mode);                                              /* GXSetTevOp */
void fn_8005EDE8(s32 stage, s32 rasSel, s32 texSel);                                /* GXSetTevSwapMode */
void fn_8005EEB0(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);                   /* GXSetAlphaCompare */
void fn_8005EF80(s32 stage, s32 coord, u32 map, s32 color);                         /* GXSetTevOrder */
void fn_8005F11C(u8 numTevStages);                                                  /* GXSetNumTevStages */
void fn_8005F48C(s32 type, s32 srcFactor, s32 dstFactor, s32 op);                   /* GXSetBlendMode */
void fn_8005F4E0(u8 updateEnable);                                                  /* GXSetColorUpdate */
void fn_8005F50C(u8 updateEnable);                                                  /* GXSetAlphaUpdate */
void fn_8005F538(u8 compareEnable, s32 func, u8 updateEnable);                      /* GXSetZMode */
void fn_8005F56C(u8 beforeTex);                                                     /* GXSetZCompLoc */

void fn_8013B438(UnkStruct_8053AB10* self);
void fn_801E6DE8(UnkActor* self);
void fn_801E801C(UnkActor* self);
void fn_801E8080(UnkActor* self);
UnkActor* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
void* fn_802D6A9C(void);
u8 fn_802DCD0C(void* scene);
}

static inline void drawEntryShadows(const UnkEntry_801EA75C* entries, s32 count) {
    for (s32 i = 0; i < count; i++) {
        if (entries[i].actor != NULL) {
            fn_801E8080(entries[i].actor);
        }
    }
}

static inline void drawListShadows(const UnkList_801EA75C* list) {
    for (s32 i = 0; i < list->count; i++) {
        if (list->entries[i].actor != NULL) {
            fn_801E8080(list->entries[i].actor);
        }
    }
}

static inline void drawEntries(const UnkEntry_801EA75C* entries, s32 count) {
    for (s32 i = 0; i < count; i++) {
        if (entries[i].actor != NULL) {
            fn_801E801C(entries[i].actor);
        }
    }
}

static inline void drawActorById(s32 id) {
    if (id >= 0) {
        UnkActor* actor = fn_801F666C(fn_801F856C(), id);
        if (actor != NULL) {
            fn_801E6DE8(actor);
        }
    }
}

static inline void drawActors(const s32* ids, s32 count) {
    for (s32 i = 0; i < count; i++) {
        drawActorById(ids[i]);
    }
}

static inline s32 getCount(const UnkList_801EA75C* list);

static inline void drawEntryShadows(const UnkList_801EA75C* list) {
    for (s32 i = 0, count = getCount(list); i < count; i++) {
        if (list->entries[i].actor != NULL) {
            fn_801E8080(list->entries[i].actor);
        }
    }
}

static inline void drawEntries(const UnkList_801EA75C* list) {
    for (s32 i = 0, count = getCount(list); i < count; i++) {
        if (list->entries[i].actor != NULL) {
            fn_801E801C(list->entries[i].actor);
        }
    }
}

static inline void drawActorIds(const s32* ids, s32 count) {
    for (s32 i = 0; i < count; i++) {
        s32 id = ids[i];
        if (id >= 0) {
            UnkActor* actor = fn_801F666C(fn_801F856C(), id);
            if (actor != NULL) {
                fn_801E6DE8(actor);
            }
        }
    }
}

static inline s32 getCount(const UnkList_801EA75C* list) {
    return list->count;
}

static inline s32 getActorIdCount(const UnkList_801EA75C* list) {
    return list->mActorIdCount;
}

static inline void drawAllShadows(UnkStruct_804CA358* self) {
    s32 count = self->mLists[0].count;
    for (s32 i = 0; i < count; i++) {
        if (self->mLists[0].entries[i].actor != NULL) {
            fn_801E8080(self->mLists[0].entries[i].actor);
        }
    }
    count = self->mLists[1].count;
    for (s32 i = 0; i < count; i++) {
        if (self->mLists[1].entries[i].actor != NULL) {
            fn_801E8080(self->mLists[1].entries[i].actor);
        }
    }
}

static inline void drawAll(UnkStruct_804CA358* self) {
    s32 count = self->mLists[0].count;
    for (s32 i = 0; i < count; i++) {
        if (self->mLists[0].entries[i].actor != NULL) {
            fn_801E801C(self->mLists[0].entries[i].actor);
        }
    }
    count = self->mLists[0].mActorIdCount;
    for (s32 i = 0; i < count; i++) {
        s32 id = self->mLists[0].mActorIds[i];
        if (id >= 0) {
            UnkActor* actor = fn_801F666C(fn_801F856C(), id);
            if (actor != NULL) {
                fn_801E6DE8(actor);
            }
        }
    }
    count = self->mLists[1].count;
    for (s32 i = 0; i < count; i++) {
        if (self->mLists[1].entries[i].actor != NULL) {
            fn_801E801C(self->mLists[1].entries[i].actor);
        }
    }
    count = self->mLists[1].mActorIdCount;
    for (s32 i = 0; i < count; i++) {
        s32 id = self->mLists[1].mActorIds[i];
        if (id >= 0) {
            UnkActor* actor = fn_801F666C(fn_801F856C(), id);
            if (actor != NULL) {
                fn_801E6DE8(actor);
            }
        }
    }
}

static inline void drawList(const UnkList_801EA75C* list) {
    for (s32 i = 0; i < list->count; i++) {
        if (list->entries[i].actor != NULL) {
            fn_801E801C(list->entries[i].actor);
        }
    }
    for (s32 i = 0; i < list->mActorIdCount; i++) {
        s32 id = list->mActorIds[i];
        if (id >= 0) {
            UnkActor* actor = fn_801F666C(fn_801F856C(), id);
            if (actor != NULL) {
                fn_801E6DE8(actor);
            }
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801E9C74(UnkStruct_804CA358* self) {
    u8 drawBoth = fn_802DCD0C(fn_802D6A9C());
    u8 hasEntries;
    bool hasActors;

    if (drawBoth) {
        hasEntries = (self->mLists[0].count > 0 || self->mLists[1].count > 0) ? true : false;
        hasActors = (hasEntries || self->mLists[0].mActorIdCount > 0 || self->mLists[1].mActorIdCount > 0) ? true : false;
    } else {
        UnkList_801EA75C* list = &self->mLists[self->mCurrent];
        hasEntries = list->count > 0 ? true : false;
        hasActors = (hasEntries || list->mActorIdCount > 0) ? true : false;
    }

    if (hasEntries || hasActors) {
        fn_8013B438(lbl_8053AB10);
        fn_8005AD7C();
        fn_8005A464(9, 1);
        fn_8005A464(13, 1);
        fn_8005ADB4(0, 9, 1, 4, 0);
        fn_8005ADB4(0, 13, 1, 4, 0);
        fn_8005F11C(1);
        fn_8005E8B8(0);
        fn_8005B93C(1);
        fn_8005D3C8(0);
        fn_8005EF80(0, 0, 0, 0xFF);
        fn_8005E9E0(0, 3);
        fn_8005B6BC(0, 1, 4, 0x3C, FALSE, 0x7D);
        fn_8005EDE8(0, 0, 0);
        fn_8005F538(TRUE, 3, FALSE);
        fn_8005F4E0(TRUE);
        fn_8005F50C(FALSE);
        fn_8005C46C(2);
        fn_8005F48C(0, 1, 0, 5);
        fn_8005F56C(TRUE);
        fn_8005EEB0(2, 0xFF, 0, 7, 0);

        if (hasEntries) {
            if (drawBoth) {
                drawEntryShadows(&self->mLists[0]);
                drawEntryShadows(&self->mLists[1]);
            } else {
                drawListShadows(&self->mLists[self->mCurrent]);
            }
        }

        if (hasActors) {
            fn_8005F48C(1, 4, 5, 5);
            fn_8005F56C(FALSE);
            fn_8005EEB0(4, 0, 0, 7, 0);
            fn_8005DD00(&self->mTlutObjs[2], 0);
            fn_8005DC74(&self->mTexObjs[2], 0);

            if (drawBoth) {
                drawEntries(&self->mLists[0]);
                drawActorIds(self->mLists[0].mActorIds, self->mLists[0].mActorIdCount);
                drawEntries(&self->mLists[1]);
                drawActorIds(self->mLists[1].mActorIds, self->mLists[1].mActorIdCount);
            } else {
                drawList(&self->mLists[self->mCurrent]);
            }
        }
    }
}
#pragma cplusplus reset
