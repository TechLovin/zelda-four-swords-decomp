/* Functions from 0x80093758 to 0x80097048, found by decomp-toolkit. */
#include "common.h"

typedef struct J2DPane J2DPane;
typedef struct J2DAnmTransform J2DAnmTransform;

typedef struct JSUPtrLink {
    /* 0x00 */ void* mObject;
    /* 0x04 */ void* mList;
    /* 0x08 */ struct JSUPtrLink* mPrev;
    /* 0x0C */ struct JSUPtrLink* mNext;
} JSUPtrLink; // size 0x10

typedef struct JSUPtrList {
    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
} JSUPtrList; // size 0xC

typedef struct JSUTree {
    /* 0x00 */ JSUPtrList mList;
    /* 0x0C */ JSUPtrLink mLink;
} JSUTree; // size 0x1C

typedef struct J2DPaneVtable {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void (*setCullBack)(J2DPane* self, s32 cullMode);
    /* 0x24 */ u8 unk_0x24[0x90 - 0x24];
    /* 0x90 */ const J2DAnmTransform* (*animationTransform)(J2DPane* self, const J2DAnmTransform* transform);
} J2DPaneVtable;

struct J2DPane {
    /* 0x00 */ J2DPaneVtable* vtable;
    /* 0x04 */ u8 unk_0x04[0xB5 - 0x04];
    /* 0xB5 */ u8 mConnected;
    /* 0xB6 */ u8 unk_0xB6[0xDC - 0xB6];
    /* 0xDC */ JSUTree mPaneTree;
    /* 0xF8 */ const J2DAnmTransform* mTransform;
};

void fn_80096EE0(J2DPane* self, const J2DAnmTransform* transform);

/* The tree node that holds a link */
static inline JSUTree* JSUTree_fromLink(JSUPtrLink* link) {
    return link != 0 ? (JSUTree*)((u8*)link - 0xC) : 0;
}

s32 fn_800948D4(void) {
    return 0;
}

void fn_800948DC(void) {

}

void fn_80095BC4(void) {

}

void fn_80095BC8(void) {

}

void fn_80096B64(void) {

}

void fn_80096B68(void) {

}

void fn_80096B6C(void) {

}

void fn_80096B70(void) {

}

void fn_80096B74(void) {

}

void fn_80096B78(void) {

}

const J2DAnmTransform* fn_80096E40(J2DPane* self, const J2DAnmTransform* transform) {
    const J2DAnmTransform* anm = transform;
    JSUTree* child;

    if (self->mTransform != 0) {
        anm = self->mTransform;
    }
    for (child = JSUTree_fromLink(self->mPaneTree.mList.mHead); child != 0; child = JSUTree_fromLink(child->mLink.mNext)) {
        J2DPane* pane = child->mLink.mObject;
        pane->vtable->animationTransform(pane, anm);
    }
    fn_80096EE0(self, anm);
    return anm;
}

void fn_80096FE8(void) {

}

s32 fn_80096FEC(void) {
    return 0x10;
}

s32 fn_80097030(J2DPane* self) {
    self->mConnected = 0;
    return 0;
}

void fn_80097040(void) {

}

void fn_80097044(void) {

}

