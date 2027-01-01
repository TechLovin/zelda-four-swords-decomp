// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
/* Any class whose first virtual function is its destructor */
class UnkObject {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkObject();
};

/* Class with its vtable pointer at 0x08 and its destructor at vtable offset 0x30 */
class UnkObject2 {
public:
    /* 0x00 */ u8 unk_0x00[0x8];
    /* vtable pointer at 0x08 */
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual ~UnkObject2();
};

/* JGadget::TLinkListNode */
struct TLinkListNode {
    /* 0x0 */ TLinkListNode* mNext;
    /* 0x4 */ TLinkListNode* mPrev;
};

/* JGadget::TNodeLinkList */
struct TNodeLinkList {
    struct iterator {
        explicit iterator(TLinkListNode* node) { mNode = node; }

        /* 0x0 */ TLinkListNode* mNode;
    };

    iterator begin() { return iterator(mEnd.mNext); }
    bool empty() const { return mCount == 0; }

    /* 0x0 */ u32 mCount;
    /* 0x4 */ TLinkListNode mEnd;
};

extern "C" {
TNodeLinkList::iterator fn_800878A4(TNodeLinkList* self, TNodeLinkList::iterator position); /* TNodeLinkList::erase */
}

/* JMessage::TResource */
struct TResource {
    /* 0x00 */ TLinkListNode mNode;
};

/* JGadget::TLinkList<JMessage::TResource, 0> */
struct TResourceLinkList : public TNodeLinkList {
    struct iterator : public TNodeLinkList::iterator {
        explicit iterator(TNodeLinkList::iterator iter) : TNodeLinkList::iterator(iter) {}

        TResource& operator*() const { return *(TResource*)mNode; }
    };

    iterator begin() { return iterator(TNodeLinkList::begin()); }
    TResource& front() { return *begin(); }
    void pop_front() { fn_800878A4(this, TNodeLinkList::begin()); }
};

/* JMessage::TResourceContainer::TCResource, a JGadget::TLinkList_factory */
struct TCResource : public TResourceLinkList {
    /* 0x08 */ virtual ~TCResource();
    /* 0x0C */ virtual TResource* do_create();
    /* 0x10 */ virtual void do_destroy(TResource* resource);

    void Clear_destroy() {
        while (!empty()) {
            TResource* resource = &front();

            pop_front();
            do_destroy(resource);
        }
    }
};

/* JMessage::TResourceContainer */
struct TResourceContainer {
    void destroyResource() {
        mResources.Clear_destroy();
        unk_0x18 = 0;
        unk_0x1C = 0;
    }

    /* 0x00 */ u8 mEncodingType;
    /* 0x04 */ u8 (*mIsLeadByte)(int c);
    /* 0x08 */ TCResource mResources;
    /* 0x18 */ const void* unk_0x18; /* color resource: header */
    /* 0x1C */ const void* unk_0x1C; /* color resource: 'CLT1' block */
};

class UnkClass_80396FDC {
public:
    /* 0x000 */ void* vtable;
    /* 0x004 */ TResourceContainer* mResourceContainer;
    /* 0x008 */ UnkObject* unk_0x008;
    /* 0x00C */ UnkObject* unk_0x00C;
    /* 0x010 */ UnkObject* unk_0x010;
    /* 0x014 */ UnkObject* unk_0x014;
    /* 0x018 */ u8 unk_0x018[0x20 - 0x18];
    /* 0x020 */ UnkObject* unk_0x020;
    /* 0x024 */ UnkObject* unk_0x024;
    /* 0x028 */ UnkObject* unk_0x028;
    /* 0x02C */ UnkObject* unk_0x02C;
    /* 0x030 */ UnkObject* unk_0x030[11];
    /* 0x05C */ UnkObject* unk_0x05C;
    /* 0x060 */ u8 unk_0x060[0x68 - 0x60];
    /* 0x068 */ void* unk_0x068[12]; /* buffers */
    /* 0x098 */ u8 unk_0x098[0x3BC - 0x98];
    /* 0x3BC */ UnkObject2* unk_0x3BC;
};

extern "C" {
extern u8 lbl_804AF5A0[]; /* UnkClass_80396FDC vtable */

TCResource* fn_80077134(TCResource* self, s16 shouldDelete); /* ~TCResource */
void dtor_80084580(void* ptr);                               /* operator delete */
}

static inline void TResourceContainer_delete(TResourceContainer* self) {
    if (self != NULL) {
        fn_80077134(&self->mResources, -1);
        dtor_80084580(self);
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkClass_80396FDC* fn_80396FDC(UnkClass_80396FDC* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AF5A0;
        for (s32 i = 0; i < 12; i++) {
            dtor_80084580(self->unk_0x068[i]);
            self->unk_0x068[i] = 0;
        }
        delete self->unk_0x3BC;
        self->unk_0x3BC = 0;
        delete self->unk_0x020;
        self->unk_0x020 = 0;
        delete self->unk_0x024;
        self->unk_0x024 = 0;
        delete self->unk_0x028;
        self->unk_0x028 = 0;
        delete self->unk_0x02C;
        self->unk_0x02C = 0;
        for (s32 i = 0; i < 11; i++) {
            delete self->unk_0x030[i];
            self->unk_0x030[i] = 0;
        }
        delete self->unk_0x05C;
        self->unk_0x05C = 0;
        self->mResourceContainer->destroyResource();
        TResourceContainer_delete(self->mResourceContainer);
        self->mResourceContainer = 0;
        delete self->unk_0x008;
        self->unk_0x008 = 0;
        delete self->unk_0x00C;
        self->unk_0x00C = 0;
        delete self->unk_0x010;
        self->unk_0x010 = 0;
        delete self->unk_0x014;
        self->unk_0x014 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
