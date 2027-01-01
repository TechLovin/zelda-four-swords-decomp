/* Functions from 0x80067A8C to 0x80079E64, found by decomp-toolkit. */
#include "common.h"
#include "stdarg.h"

/* printf family (MSL) */
typedef struct __OutStrCtrl {
    /* 0x0 */ char* CharStr;
    /* 0x4 */ u32 MaxCharCount;
    /* 0x8 */ u32 CharsWritten;
} __OutStrCtrl;

void* fn_8006B6D4(void* ctrl, const char* buffer, u32 count); /* __StringWrite */
int __pformatter(void* (*writeProc)(void*, const char*, u32), void* writeArg, const char* format, va_list args);

/* vsnprintf */
static inline int __vsnprintf(char* str, u32 size, const char* format, va_list args) {
    int end;
    __OutStrCtrl osc;

    osc.CharStr = str;
    osc.MaxCharCount = size;
    osc.CharsWritten = 0;
    end = __pformatter(fn_8006B6D4, &osc, format, args);
    if (str != NULL) {
        str[((u32)end < size) ? end : size - 1] = '\0';
    }
    return end;
}

/* decimal floating point (MSL) */
typedef struct decimal {
    /* 0x00 */ char sign;
    /* 0x01 */ char unk1;
    /* 0x02 */ s16 exponent;
    struct {
        /* 0x04 */ u8 length;
        /* 0x05 */ u8 text[36];
        /* 0x29 */ u8 unk41;
    } sig;
} decimal;

typedef struct decform {
    /* 0x0 */ char style;
    /* 0x1 */ char unk1;
    /* 0x2 */ s16 digits;
} decform;

void fn_800684A8(decimal* dec, f64 x); /* __num2dec_internal */

static inline int __must_round(const decimal* dec, int digits) {
    const u8* i = dec->sig.text + digits;

    if (*i > 5) {
        return 1;
    }
    if (*i < 5) {
        return -1;
    }
    {
        const u8* end = dec->sig.text + dec->sig.length;

        for (i++; i < end; i++) {
            if (*i != 0) {
                return 1;
            }
        }
    }
    if (dec->sig.text[digits - 1] & 1) {
        return 1;
    }
    return -1;
}

static inline void __dorounddecup(decimal* dec, int digits) {
    u8* first = dec->sig.text;
    u8* i = first + digits - 1;

    while (TRUE) {
        if (*i < 9) {
            (*i)++;
            break;
        }
        if (i == first) {
            *i = 1;
            dec->exponent++;
            break;
        }
        *i-- = 0;
    }
}

static inline void __rounddec(decimal* dec, int digits) {
    if (digits > 0 && digits < dec->sig.length) {
        int round = __must_round(dec, digits);

        dec->sig.length = digits;
        if (round >= 0) {
            __dorounddecup(dec, digits);
        }
    }
}

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

static inline int __fpclassify(f64 x) {
    switch (*(s32*)&x & 0x7ff00000) {
        case 0x7ff00000:
            if ((*(s32*)&x & 0x000fffff) || (*(1 + (s32*)&x) & 0xffffffff)) {
                return FP_NAN;
            } else {
                return FP_INFINITE;
            }
            break;
        case 0:
            if ((*(s32*)&x & 0x000fffff) || (*(1 + (s32*)&x) & 0xffffffff)) {
                return FP_SUBNORMAL;
            } else {
                return FP_ZERO;
            }
            break;
    }
    return FP_NORMAL;
}

#define fpclassify(x) __fpclassify(x)
#define isfinite(x) (fpclassify(x) > FP_INFINITE)
#define signbit(x) (*(s32*)&(x) & 0x80000000)

f64 fn_8006FEF0(f64 x, s32* eptr); /* frexp */
f64 fn_8006FF7C(f64 x, s32 n);     /* ldexp */
f64 fn_80070140(f64 x, f64* iptr); /* modf */
s64 fn_80067944(f64 x);            /* __cvt_dbl_usll */

void fn_8006885C(decimal* result, s32 exp);                              /* __two_exp */
void fn_80069FE0(decimal* result, const decimal* x, const decimal* y); /* __timesdec */

static inline int __count_trailing_zerol(u32 x) {
    int result = 0;
    int bits_not_checked = sizeof(u32) * 8;
    int n = bits_not_checked / 2;
    int mask_size = n;
    u32 mask = ~0UL >> (bits_not_checked - n);

    while (bits_not_checked) {
        if (!(x & mask)) {
            result += mask_size;
            x >>= mask_size;
            bits_not_checked -= mask_size;
        } else if (mask == 1) {
            break;
        }
        if (n > 1) {
            n /= 2;
        }
        if (mask > 1) {
            mask >>= n;
            mask_size -= n;
        }
    }
    return result;
}

static inline int __count_trailing_zero(f64 n) {
    u32* l = (u32*)&n;

    if (l[1] != 0) {
        return __count_trailing_zerol(l[1]);
    }
    return 32 + __count_trailing_zerol(l[0] | 0x100000);
}

static inline void __ull2dec(decimal* result, u64 val) {
    result->sign = 0;
    if (val == 0) {
        result->exponent = 0;
        result->sig.length = 1;
        result->sig.text[0] = 0;
        return;
    }
    result->sig.length = 0;
    for (; val != 0; val /= 10) {
        result->sig.text[result->sig.length++] = val % 10;
    }
    {
        u8* i = result->sig.text;
        u8* j = &result->sig.text[result->sig.length];

        for (; i < --j; ++i) {
            u8 t = *i;

            *i = *j;
            *j = t;
        }
    }
    result->exponent = result->sig.length - 1;
}

extern const f64 lbl_8053B418; /* 0.0 */

extern void (*__stdio_exit)(void);
void __close_all(void);

typedef struct Handler {
    /* 0x00 */ void* vtable;
} Handler;
typedef struct HandlerTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ Handler* handlers[240];
} HandlerTable;


/* JGadget::TLinkListNode */
typedef struct TLinkListNode {
    /* 0x0 */ struct TLinkListNode* mNext;
    /* 0x4 */ struct TLinkListNode* mPrev;
} TLinkListNode;

/* JMessage::TResource (member names after JSystem's, only the size is certain) */
typedef struct TResource {
    /* 0x00 */ TLinkListNode mNode;
    /* 0x08 */ const void* mHeader;
    /* 0x0C */ const void* mInfo;
    /* 0x10 */ const void* mData;
    /* 0x14 */ const void* mStringAttribute;
    /* 0x18 */ const void* mMessageID;
} TResource;

/* JMessage::TResourceContainer::TCResource, a JGadget::TLinkList_factory */
typedef struct TCResource {
    /* 0x0 */ u32 mCount;
    /* 0x4 */ TLinkListNode mNode;
    /* 0xC */ void** vtable;
} TCResource;

/* JMessage::TResourceContainer */
typedef struct TResourceContainer {
    /* 0x00 */ u8 mEncodingType;
    /* 0x04 */ u8 (*mIsLeadByte)(int c); /* a C++ bool */
    /* 0x08 */ TCResource mResources;
    /* 0x18 */ const void* unk_0x18; /* color resource: header */
    /* 0x1C */ const void* unk_0x1C; /* color resource: 'CLT1' block */
} TResourceContainer;

/* file header of the message resources ("MGCL" "bmc1": colors) */
typedef struct TResourceHeader {
    /* 0x00 */ char mSignature[4];
    /* 0x04 */ u32 mType;
    /* 0x08 */ u32 mSize;
    /* 0x0C */ u32 mBlockNum;
    /* 0x10 */ u8 unk_0x10[0x10];
} TResourceHeader; // size 0x20

typedef struct TResourceBlock {
    /* 0x0 */ s32 mType;
    /* 0x4 */ u32 mSize;
} TResourceBlock;

/* 'INF1' block of a message resource */
typedef struct TResourceInfoBlock {
    /* 0x0 */ TResourceBlock mBlock;
    /* 0x8 */ u16 mEntryNum;
    /* 0xA */ u16 mEntrySize;
    /* 0xC */ u16 mGroupID;
} TResourceInfoBlock;

/* JMessage's resource parser, a JGadget::binary::TParse_header_block */
typedef struct TParseResource {
    /* 0x0 */ void* vtable;
    /* 0x4 */ TResourceContainer* mContainer;
    /* 0x8 */ TResource* mResource;
} TParseResource;

extern void* lbl_804989BC[]; /* TParseResource vtable */

#pragma cplusplus on
/* JGadget::TNodeLinkList */
struct TNodeLinkList {
    struct iterator {
        explicit iterator(TLinkListNode* node) { mNode = node; }

        iterator& operator++() {
            mNode = mNode->mNext;
            return *this;
        }
        friend bool operator==(iterator a, iterator b) { return a.mNode == b.mNode; }

        /* 0x0 */ TLinkListNode* mNode;
    };

    iterator begin() { return iterator(mEnd.mNext); }
    iterator end() { return iterator(&mEnd); }

    /* 0x0 */ u32 mCount;
    /* 0x4 */ TLinkListNode mEnd;
};

/* TNodeLinkList::Insert */
extern "C" TNodeLinkList::iterator fn_80087950(TNodeLinkList* self, TNodeLinkList::iterator pos, TLinkListNode* node);

/* JGadget::TLinkList<JMessage::TResource, 0> */
struct TResourceLinkList : public TNodeLinkList {
    struct iterator : public TNodeLinkList::iterator {
        explicit iterator(TNodeLinkList::iterator iter) : TNodeLinkList::iterator(iter) {}

        iterator& operator++() {
            TNodeLinkList::iterator::operator++();
            return *this;
        }
        TResource& operator*() const { return *(TResource*)mNode; }
        friend bool operator==(iterator a, iterator b) {
            return (TNodeLinkList::iterator&)a == (TNodeLinkList::iterator&)b;
        }
        friend bool operator!=(iterator a, iterator b) { return !(a == b); }
    };

    iterator begin() { return iterator(TNodeLinkList::begin()); }
    iterator end() { return iterator(TNodeLinkList::end()); }

    iterator Insert(iterator pos, TResource* resource) {
        return iterator(fn_80087950(this, pos, &resource->mNode));
    }
    void Push_back(TResource* resource) { Insert(end(), resource); }
};

typedef u8 (*IsLeadByteFunc)(int c);
extern "C" const IsLeadByteFunc lbl_80498998[4]; /* lead byte checks by encoding type */
extern "C" const char lbl_8053B6B8[4];           /* "MESG" */

/* JGadget::toValueFromIndex */
static inline const IsLeadByteFunc& toIsLeadByteFromIndex(u32 index, const IsLeadByteFunc* values, u32 count,
                                                          const IsLeadByteFunc& fallback) {
    const IsLeadByteFunc* value = &values[index];

    if (index >= count) {
        value = &fallback;
    }
    return *value;
}

static inline IsLeadByteFunc TResourceContainer_toIsLeadByte(u8 encoding) {
    return toIsLeadByteFromIndex(encoding, lbl_80498998, 4, 0);
}

static inline bool TResourceContainer_isEncodingSettable(const TResourceContainer* self, u8 encoding) {
    return self->mEncodingType == encoding || self->mEncodingType == 0;
}

static inline void TResourceContainer_setEncoding(TResourceContainer* self, u8 encoding) {
    if (encoding == 0) {
        self->mEncodingType = encoding;
        self->mIsLeadByte = 0;
    } else {
        self->mEncodingType = encoding;
        self->mIsLeadByte = TResourceContainer_toIsLeadByte(encoding);
    }
}

static inline u16 TResource_getGroupID(const TResource* self) {
    return ((TResourceInfoBlock*)self->mInfo)->mGroupID;
}

extern "C" TNodeLinkList::iterator fn_8008797C(TNodeLinkList* self, TLinkListNode* node); /* TNodeLinkList::Erase */

/* JGadget::TLinkList_factory<JMessage::TResource, 0>, the C++ view of TCResource */
struct TResourceLinkList_factory : public TResourceLinkList {
    /* 0x08 */ virtual ~TResourceLinkList_factory();
    /* 0x0C */ virtual TResource* do_create();
    /* 0x10 */ virtual void do_destroy(TResource* resource);

    iterator Erase_destroy(TResource* resource) {
        iterator next(fn_8008797C(this, &resource->mNode));
        do_destroy(resource);
        return next;
    }
};

/* JGadget::TEnumerator over a TLinkList */
struct TResourceEnumerator {
    TResourceEnumerator(TResourceLinkList::iterator current, TResourceLinkList::iterator end)
        : mCurrent(current), mEnd(end) {}

    bool isEnd() const { return mCurrent != mEnd; }
    operator bool() const { return isEnd(); }
    TResource& operator*() {
        TResource& resource = *mCurrent;
        ++mCurrent;
        return resource;
    }

    /* 0x0 */ TResourceLinkList::iterator mCurrent;
    /* 0x4 */ TResourceLinkList::iterator mEnd;
};

/* JGadget::TContainerEnumerator */
struct TResourceContainerEnumerator : public TResourceEnumerator {
    TResourceContainerEnumerator(TResourceLinkList& list) : TResourceEnumerator(list.begin(), list.end()) {}
};
#pragma cplusplus reset

/* JMessage::TResourceContainer's color parser, a JGadget::binary::TParse_header_block */
typedef struct TParseColor {
    /* 0x0 */ void* vtable;
    /* 0x4 */ TResourceContainer* mContainer;
} TParseColor;

static inline void TResourceContainer_setColorHeader(TResourceContainer* self, const void* header) {
    self->unk_0x18 = NULL;
    self->unk_0x1C = NULL;
    self->unk_0x18 = header;
}

extern int fn_8006AEE4(const void* s1, const void* s2, u32 n); /* memcmp */
extern const char lbl_8053B6BC[4]; /* "MGCL" */
extern void* lbl_804989A8[]; /* TParseColor vtable */
extern void* lbl_804989D0[]; /* TParse_header_block vtable */

/* JMessage::TProcessor and its derived processors (member names after JSystem's) */
#pragma cplusplus on
/* JMessage::TReference */
class TReference {
public:
    /* 0x08 */ virtual ~TReference();
    /* 0x0C */ virtual const char* do_word(u32 index) const;

    /* 0x04 */ TResourceContainer* mContainer;
};

extern "C" TResource* fn_800771A8(TResourceLinkList* self, u16 groupID); /* Get_groupID */

static inline const u8* TResourceInfoBlock_getContent(const void* self) {
    return (const u8*)self + 0x10;
}

/* entry of a message in the resource's 'INF1' block: starts with the text's offset */
static inline const u32* TResource_getMessageEntry(const TResource* self, u16 index) {
    if (index < ((const TResourceInfoBlock*)self->mInfo)->mEntryNum) {
        return (const u32*)(TResourceInfoBlock_getContent(self->mInfo)
                            + index * ((const TResourceInfoBlock*)self->mInfo)->mEntrySize);
    }
    return 0;
}

static inline const char* TResource_getMessageText(const TResource* self, const u32* entry) {
    return (const char*)self->mData + *entry;
}

typedef bool TProcessResult; /* false: processing stops */

/* std::copy and the helper it forwards to */
template <typename Iterator, typename Output>
inline Output copy_(Iterator first, Iterator last, Output result) {
    for (; first < last; ++first, ++result) {
        *result = *first;
    }
    return result;
}

template <typename Iterator, typename Output>
inline Output copy(Iterator first, Iterator last, Output result) {
    return copy_(first, last, result);
}

/* texts to return to */
struct TStack_ {
    TStack_& operator=(const TStack_& other) {
        mSize = other.mSize;
        copy(other.mTexts, other.mTexts + other.mSize, mTexts);
        return *this;
    }

    /* 0x00 */ u32 mSize;
    /* 0x04 */ const char* mTexts[4];
}; // size 0x14

class TProcessor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10(const void* entry, const char* text);
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void do_character(int character);
    /* 0x1C */ virtual bool do_tag(u32 tag, const void* data, u32 size); /* true: handled */
    /* 0x20 */ virtual bool do_systemTagCode(u16 code, const void* data, u32 size); /* true: handled */
    /* 0x24 */ virtual void do_select_begin(u32 num);
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void do_reset(const char* text);
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38(const void* entry, const char* text);
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void do_tag_(u32 tag, const void* data, u32 size);
    /* 0x44 */ virtual void do_systemTagCode_(u16 code, const void* data, u32 size);
    /* 0x48 */ virtual bool do_isReady();
    /* 0x4C */ virtual bool do_jump_isReady();
    /* 0x50 */ virtual void do_begin(const void* entry, const char* text);
    /* 0x54 */ virtual void do_branchQuery(u16 code); /* TSequenceProcessor's */
    /* 0x58 */ virtual u32 do_branch_queryResult(); /* choice, -1: not yet, -2: none */

    bool isStackEmpty() const { return getStack().mSize == 0; }
    void clearStack() { getStack().mSize = 0; }

    void pushCurrent(const char* text) {
        getStack().mTexts[getStack().mSize] = mCurrent;
        getStack().mSize++;
        mCurrent = text;
    }

    void popCurrent() {
        mCurrent = getStack().mTexts[getStack().mSize - 1];
        getStack().mSize--;
    }

    /* continues with another text, then returns to the current one */
    void callText(const char* text) {
        if (text != 0 && getStack().mSize < 4) {
            pushCurrent(text);
        }
    }

    /* 0x1A, size, 24-bit tag code, data */
    void processTag() {
        const u8* tagText = (const u8*)mCurrent;
        const void* data;
        u32 tag;
        u32 size = tagText[1];

        mCurrent = (const char*)tagText + size;
        tag = toTagCode(tagText[2], tagText[3]);
        tag |= tagText[4];
        data = tagText + 5;
        if (!do_tag(tag, data, size - 5)) {
            do_tag_(tag, data, size - 5);
        }
    }

    /* the upper two bytes of a tag code */
    static u32 toTagCode(u8 group, u8 codeHigh) {
        return (group << 16) | (codeHigh << 8);
    }

    /* handles the next character or tag */
    TProcessResult processCharacter() {
        int character = *(const u8*)mCurrent;

        switch (character) {
            case 0:
                if (!mOnEnd(this)) {
                    return false;
                }
                break;
            case 0x1A:
                processTag();
                break;
            default:
                if (mReference->mContainer->mIsLeadByte(character)) {
                    mCurrent++;
                    character <<= 8;
                    character |= *(const u8*)mCurrent;
                }
                mCurrent++;
                do_character(character);
                break;
        }
        return true;
    }

    const TReference* getReference() const { return mReference; }
    TResource* getResourceCache() const { return mResourceCache; }
    void setReference(const TReference* reference) {
        mReference = reference;
        mResourceCache = 0;
    }

    bool isResourceCache_groupID(u16 groupID) const {
        return mResourceCache != 0 && groupID == ((const TResourceInfoBlock*)mResourceCache->mInfo)->mGroupID;
    }

    TResource* getResource_groupID(u16 groupID) {
        if (isResourceCache_groupID(groupID)) {
            return mResourceCache;
        }
        TResourceContainer* container = mReference->mContainer;
        TResource* resource = container == 0 ? 0 : fn_800771A8((TResourceLinkList*)&container->mResources, groupID);
        mResourceCache = resource;
        return resource;
    }

    const u32* getMessageEntry(u16 groupID, u16 index) {
        const TResource* resource = getResource_groupID(groupID);
        if (resource == 0) {
            return 0;
        }
        return TResource_getMessageEntry(resource, index);
    }

    /* 0x04 */ const TReference* mReference;
    /* 0x08 */ TResource* mResourceCache;
    /* 0x0C */ const char* mCurrent;
    TStack_& getStack() { return mStack; }
    const TStack_& getStack() const { return mStack; }

    /* 0x10 */ TStack_ mStack;
    /* 0x24 */ TProcessResult (*mOnEnd)(TProcessor* self);
    /* 0x28 */ const char* (*mSelectNext)(TProcessor* self); /* text of the next choice */
    /* 0x2C */ const char* mSelectBase;
    /* 0x30 */ const void* mSelectOffset; /* u16 or u32 offsets from mSelectBase */
    /* 0x34 */ u32 mSelectRest;
};

/* JMessage::TSequenceProcessor */
class TSequenceProcessor : public TProcessor {
public:
    /* 0x5C */ virtual void do_begin_sequence(const void* entry, const char* text);

    void setJump(const char* (*jump)(TSequenceProcessor* self), u32 target) {
        mJump = jump;
        mJumpTarget = target;
    }

    /* targets: table of message indices or codes, one per choice */
    void setBranch(const char* (*branch)(TSequenceProcessor* self, u32 index), const void* targets, u32 num) {
        mBranch = branch;
        mJumpTarget = (u32)targets;
        mBranchNum = num;
    }

    void branchQuery(u16 code) {
        mStatus = 4;
        do_branchQuery(code);
    }

    /* 0x38 */ void* mControl;
    /* 0x3C */ s32 mStatus; /* 0: normal, 2: selecting, 3: jumping, 4: branching */
    union {
        /* 0x40 */ const char* (*mJump)(TSequenceProcessor* self);
        /* 0x40 */ const char* (*mBranch)(TSequenceProcessor* self, u32 index);
    };
    /* 0x44 */ u32 mJumpTarget; /* the branch's table when branching */
    /* 0x48 */ u32 mBranchNum;
};

extern "C" TProcessResult fn_80077E68(TProcessor* self); /* end of string: pops mStack */
extern "C" void fn_80077C8C(TProcessor* self, u16 code, const void* data, u32 size); /* do_systemTagCode */
extern "C" const char* fn_80078744(TSequenceProcessor* self);
extern "C" void fn_800779FC(TProcessor* self, u32 tag, const void* data, u32 size); /* do_tag */
extern "C" const char* fn_80077C3C(TProcessor* self, u16 index); /* getMessageText_messageIndex */
extern "C" TProcessResult fn_80077EE8(TProcessor* self);         /* a choice's text has ended */
extern "C" const char* fn_80077FD4(TProcessor* self);            /* next choice, 16-bit offsets */
extern "C" const char* fn_80077FF0(TProcessor* self);            /* next choice, 32-bit offsets */

/* starts going through the texts of num choices */
static inline void TProcessor_selectBegin(TProcessor* self, const char* (*selectNext)(TProcessor* self),
                                          const void* offsets, const char* base, u32 num) {
    if (self->getStack().mSize < 4) {
        self->mOnEnd = fn_80077EE8;
        self->mSelectNext = selectNext;
        self->mSelectBase = base;
        self->mSelectOffset = offsets;
        self->mSelectRest = num;
        self->pushCurrent(selectNext(self));
        self->do_select_begin(num);
    }
}

/* JMessage::TControl */
struct TControl {
    void clearStack() { unk_0x24.mSize = 0; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ TProcessor* mSequenceProcessor;
    /* 0x08 */ TProcessor* mRenderingProcessor;
    /* 0x0C */ u16 mMessageCode;
    /* 0x0E */ u16 mMessageIndex;
    /* 0x10 */ void* unk_0x10;
    /* 0x14 */ void* unk_0x14;
    /* 0x18 */ const char* unk_0x18; // text for the sequence processor
    /* 0x1C */ void* unk_0x1C;
    /* 0x20 */ const char* unk_0x20; // text for the rendering processor
    /* 0x24 */ TStack_ unk_0x24; // the rendering processor's stack when it starts
}; // size 0x38

extern "C" u8 lbl_80498A10[]; /* TRenderingProcessor vtable */

/* setMessageCode_inSequence_ */
extern "C" bool fn_80078F4C(TControl* self, const TProcessor* processor, u16 groupID, u16 index);

/* entry of a message, NULL when there is none */
static inline const char* TSequenceProcessor_getEntry(const TSequenceProcessor* self, u16 groupID, u16 index) {
    TControl* control;

    if (index >= 0xFF00) {
        return 0;
    }
    control = (TControl*)self->mControl;
    if (!fn_80078F4C(control, self, groupID, index)) {
        return 0;
    }
    return (const char*)control->unk_0x14;
}

/* the same for a message code: group ID << 16 | index */
static inline const char* TSequenceProcessor_getEntry_code(const TSequenceProcessor* self, u32 code) {
    return TSequenceProcessor_getEntry(self, code >> 16, code);
}

extern "C" const char* fn_800780AC(TSequenceProcessor* self, const char* end); /* TSequenceProcessor: process */
extern "C" bool fn_80078340(TProcessor* self);                                 /* isReady */
extern "C" bool fn_8007836C(TProcessor* self);                                 /* on_jump_isReady */
extern "C" void fn_80078398(TProcessor* self, const void* entry, const char* text); /* on_jump */
extern "C" u32 fn_80078420(TProcessor* self);                                  /* on_branch_queryResult */
extern "C" void fn_8007844C(TSequenceProcessor* self, const void* entry, const char* text); /* on_branch */
extern "C" TResource* fn_80077944(const TProcessor* self, u16 groupID); /* getResource_groupID */

static inline bool TControl_isReady_update(const TControl* self) {
    return self->unk_0x18 != 0 && self->mSequenceProcessor != 0;
}

static inline TProcessor* TControl_getProcessor(const TControl* self) {
    return self->mSequenceProcessor != 0 ? self->mSequenceProcessor : self->mRenderingProcessor;
}

/* starts a message: its resource, its entry and its text */
static inline void TProcessor_setBegin(TProcessor* self, TResource* resource, const void* entry, const char* text) {
    self->mResourceCache = resource;
    self->mCurrent = text;
    self->clearStack();
    self->mOnEnd = fn_80077E68;
    self->do_reset(text);
    self->unkVirtual_0x38(entry, text);
    self->unkVirtual_0x10(entry, text);
}

static inline const u32* TProcessor_getMessageEntry(const TProcessor* self, u16 groupID, u16 index) {
    const TResource* resource = fn_80077944(self, groupID);

    if (resource == 0) {
        return 0;
    }
    return TResource_getMessageEntry(resource, index);
}
#pragma cplusplus reset

/* JSystem's JKRAram (names from JSystem, inferred) */
typedef struct JKRHeap JKRHeap;
#pragma cplusplus on
struct JKRAramHeap {
    /* 0x08 */ virtual ~JKRAramHeap();

    u8 getGroupID() const { return mGroupID; }

    /* 0x04 */ u8 unk_0x04[0x3C];
    /* 0x40 */ u8 mGroupID;
}; // size 0x44

struct JKRAramBlock {
    /* 0x08 */ virtual ~JKRAramBlock();

    u32 getAddress() const { return mAddress; }
    void newGroupID(u8 groupID) { mGroupID = groupID; }

    /* 0x04 */ u8 unk_0x04[0x10];
    /* 0x14 */ u32 mAddress;
    /* 0x18 */ u32 mSize;
    /* 0x1C */ u32 mFreeSize;
    /* 0x20 */ u8 mGroupID;
    /* 0x21 */ u8 mIsTempMemory;
}; // size 0x24
#pragma cplusplus reset
typedef struct JKRAramBlock JKRAramBlock;
typedef struct JKRAramHeap JKRAramHeap;
typedef struct JKRAramStream JKRAramStream;
typedef struct JKRDecomp JKRDecomp;
struct OSThread;

typedef struct JKRThread {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x28];
    /* 0x2C */ struct OSThread* mThreadRecord;
    /* 0x30 */ u8 unk_0x30[0x4C];
} JKRThread; // size 0x7C

typedef struct JKRAram {
    /* 0x00 */ JKRThread mThread;
    /* 0x7C */ u32 mAudioMemoryPtr;
    /* 0x80 */ u32 mAudioMemorySize;
    /* 0x84 */ u32 mGraphMemoryPtr;
    /* 0x88 */ u32 mGraphMemorySize;
    /* 0x8C */ u32 mUserMemoryPtr;
    /* 0x90 */ u32 mUserMemorySize;
    /* 0x94 */ JKRAramHeap* mAramHeap;
    /* 0x98 */ u32 mStackArray[3];
} JKRAram; // size 0xA4

extern JKRAram* lbl_8053A7A0; /* JKRAram::sAramObject */
extern JKRHeap* lbl_8053A8A8; /* sSystemHeap */

s32 fn_80045D44(struct OSThread* thread);                                               /* OSResumeThread */
JKRAram* fn_8007913C(JKRAram* self, u32 audioSize, u32 graphSize, s32 priority);        /* JKRAram's constructor */
JKRAramStream* fn_8007B694(s32 priority);                                               /* JKRAramStream::create */
JKRDecomp* fn_8007E034(s32 priority);                                                   /* JKRDecomp::create */
void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);                              /* operator new */

extern void* lbl_804989E4[]; /* TCResource vtable */
extern void* lbl_804989F8[]; /* TLinkList_factory vtable */

void* fn_80087868(void* self, s16 shouldDelete); /* ~TNodeLinkList */
void* fn_80084370(u32 size);    /* operator new */
void dtor_80084580(void* ptr);  /* operator delete */

typedef void* OSMessage;

typedef struct OSMessageQueue {
    /* 0x00 */ u8 unk_0x0[0x20];
} OSMessageQueue; // size 0x20

typedef struct JKRAMCommand JKRAMCommand;

/* message to JKRAram's thread */
typedef struct JKRAramCommand {
    /* 0x0 */ s32 mType; /* 1: start a DMA */
    /* 0x4 */ JKRAMCommand* mCommand;
} JKRAramCommand;

extern u8 lbl_80498B80[];           /* JKRAram's vtable */
extern OSMessage lbl_80498B50[4];   /* JKRAram::sMessageBuffer */
extern OSMessageQueue lbl_80498B60; /* JKRAram::sMessageQueue */

/* state of JKRDecompressFromAramToMainRam */
extern u8* lbl_8053A7A4; /* szpBuf */
extern u8* lbl_8053A7A8; /* szpEnd */
extern u32 lbl_8053A7B8; /* srcOffset */
extern u32 lbl_8053A7BC; /* transLeft */
extern u8* lbl_8053A7C0; /* srcLimit */
extern u32 lbl_8053A7C4; /* srcAddress */

typedef struct OSMutex {
    /* 0x00 */ u8 unk_0x00[0x18];
} OSMutex; // size 0x18

extern OSMutex lbl_804B9FAC; /* decompMutex */
extern u32 lbl_80539D60;     /* sSZSBufferSize */
extern u8* lbl_8053A7AC;     /* refBuf */
extern u8* lbl_8053A7B0;     /* refEnd */
extern u8* lbl_8053A7B4;     /* refCurrent */
extern u32 lbl_8053A7C8;     /* fileOffset */
extern u32 lbl_8053A7CC;     /* readCount */
extern u32 lbl_8053A7D0;     /* maxDest */
extern u8 lbl_8053A7D4;      /* isInitMutex */
extern u32* lbl_8053A7D8;    /* tsPtr */
extern u32 lbl_8053A7DC;     /* tsArea */

void fn_80040FEC(u8* addr, u32 nBytes);                    /* DCStoreRangeNoSync */
void fn_80043530(OSMutex* mutex);                          /* OSInitMutex */
void fn_80043568(OSMutex* mutex);                          /* OSLockMutex */
void fn_80043644(OSMutex* mutex);                          /* OSUnlockMutex */
void* fn_800838C8(JKRHeap* heap, u32 size, int alignment); /* JKRHeap::alloc */
void fn_800838F4(void* ptr, JKRHeap* heap);                /* JKRHeap::free */
s32 fn_80079A40(u8* src, u8* dst);                         /* decompSZS_subroutine */
u8* fn_80079CE8(void);                                     /* firstSrcData */
u8* fn_80079D8C(u8* src);                                  /* nextSrcData */

void* fn_80085674(void* self, s16 shouldDelete);                       /* ~JKRThread */
void fn_80042EBC(OSMessageQueue* queue, OSMessage* buffer, s32 count); /* OSInitMessageQueue */
s32 fn_80042FE4(OSMessageQueue* queue, OSMessage* message, s32 flags); /* OSReceiveMessage */
BOOL fn_8007B268(s32 direction, u32 source, u32 destination, u32 length, void* block); /* JKRAramPiece::orderSync */
void fn_8007B418(JKRAMCommand* command);                               /* JKRAramPiece::startDMA */

extern JKRHeap* lbl_8053A8AC;       /* sCurrentHeap */
extern const char lbl_8045E0C8[];   /* "JKRAram.cpp" */
extern const char lbl_8045E0D4[];   /* ":::address not 32Byte aligned." */
extern const char lbl_8053B6C8[3];  /* "%s" */

void* fn_80083868(u32 size, int alignment, JKRHeap* heap);             /* JKRHeap::alloc */
s32 fn_8007E5F0(u8* src);                                              /* JKRDecomp::checkCompressed */
s32 fn_8007E23C(u8* src, u8* dst, u32 srcLength, u32 dstLength);       /* JKRDecomp::orderSync */
void fn_8008A324(const char* file, int line, const char* format, ...); /* JUTException::panic_f */
s32 fn_800798D8(u32 srcAddress, u8* dst, u32 srcLength, u32 maxDest, u32 fileOffset,
                u32* resultSize); /* JKRDecompressFromAramToMainRam */

#pragma cplusplus on
/* JKRHeap's virtual functions, for calls through the vtable */
class JKRHeapBase {
public:
    /* 0x08 */ virtual ~JKRHeapBase();
    /* 0x0C */ virtual void callAllDisposer();
    /* 0x10 */ virtual u32 getHeapType();
};

/* header in front of each block of a JKRExpHeap */
struct JKRExpHeapBlock {
    /* 0x0 */ u16 mMagic;
    /* 0x2 */ u8 mFlags;
    /* 0x3 */ u8 mGroupId;
    /* 0x4 */ u32 mSize;
    /* 0x8 */ JKRExpHeapBlock* mPrev;
    /* 0xC */ JKRExpHeapBlock* mNext;
}; // size 0x10

static inline void* JKRAllocFromHeap(JKRHeap* heap, u32 size, int alignment) {
    return fn_80083868(size, alignment, heap);
}

static inline void JKRFreeToHeap(JKRHeap* heap, void* ptr) {
    fn_800838F4(ptr, heap);
}

/* JKRDecomp::checkCompressed, with ASR archives treated as uncompressed */
static inline s32 checkCompressed_noASR(u8* src) {
    s32 compression = fn_8007E5F0(src);
    if (compression == 3) {
        compression = 0;
    }
    return compression;
}

/* size of the expanded data, from an SZP / SZS header */
static inline u32 getExpandSize(u8* src) {
    return (src[4] << 24) | (src[5] << 16) | (src[6] << 8) | src[7];
}

extern "C" JKRAramBlock* fn_8007B030(JKRAramHeap* self, u32 size, s32 allocMode); /* JKRAramHeap::alloc */

static inline JKRAramBlock* JKRAllocFromAram(u32 size, s32 allocMode) {
    return fn_8007B030(lbl_8053A7A0->mAramHeap, size, allocMode);
}

static inline BOOL JKRAramPcs(s32 direction, u32 source, u32 destination, u32 length, JKRAramBlock* block) {
    return fn_8007B268(direction, source, destination, length, block);
}

/* JKRAram::decideAramGroupId */
static inline u8 decideAramGroupId(s32 groupId) {
    if (groupId < 0) {
        return lbl_8053A7A0->mAramHeap->getGroupID();
    }
    return groupId;
}

/* JKRAram::checkOkAddress */
static inline void checkOkAddress(u8* buffer, u32 address, JKRAramBlock* block, u32 offset) {
    if (((u32)buffer & 0x1F) && (address & 0x1F)) {
        fn_8008A324(lbl_8045E0C8, 219, lbl_8053B6C8, lbl_8045E0D4);
    }
    if (block != 0 && ((block->getAddress() + offset) & 0x1F)) {
        fn_8008A324(lbl_8045E0C8, 227, lbl_8053B6C8, lbl_8045E0D4);
    }
}

/* JKRAram::changeGroupIdIfNeed */
static inline void JKRAram_changeGroupIdIfNeed(u8* data, s32 groupId) {
    JKRHeapBase* heap = (JKRHeapBase*)lbl_8053A8AC;
    if (heap->getHeapType() == 'EXPH' && groupId >= 0) {
        JKRExpHeapBlock* block = (JKRExpHeapBlock*)(data - sizeof(JKRExpHeapBlock));
        block->mGroupId = groupId;
    }
}
#pragma cplusplus reset

/* MSL's FILE (member names after MSL's) */
typedef void* __file_handle;
typedef s32 (*__pos_proc)(__file_handle file, u32* position, s32 mode, void* ref_con);
typedef s32 (*__io_proc)(__file_handle file, u8* buff, u32* count, void* ref_con);
typedef s32 (*__close_proc)(__file_handle file);

typedef struct __file_modes {
    u32 open_mode : 2;
    u32 io_mode : 3;
    u32 buffer_mode : 2;
    u32 file_kind : 3;
    u32 file_orientation : 2;
    u32 binary_io : 1;
} __file_modes;

typedef struct __file_state {
    /* 0x0 */ u32 io_state : 3;
    u32 free_buffer : 1;
    /* 0x1 */ u8 eof;
    /* 0x2 */ u8 error;
} __file_state;

typedef struct FILE {
    /* 0x00 */ __file_handle handle;
    /* 0x04 */ __file_modes file_mode;
    /* 0x08 */ __file_state file_state;
    /* 0x0C */ u8 is_dynamically_allocated;
    /* 0x0D */ u8 char_buffer;
    /* 0x0E */ u8 char_buffer_overflow;
    /* 0x0F */ u8 ungetc_buffer[2];
    /* 0x12 */ u16 ungetwc_buffer[2];
    /* 0x18 */ u32 position;
    /* 0x1C */ u8* buffer;
    /* 0x20 */ u32 buffer_size;
    /* 0x24 */ u8* buffer_ptr;
    /* 0x28 */ u32 buffer_len;
    /* 0x2C */ u32 buffer_alignment;
    /* 0x30 */ u32 saved_buffer_len;
    /* 0x34 */ u32 buffer_pos;
    /* 0x38 */ __pos_proc position_proc;
    /* 0x3C */ __io_proc read_proc;
    /* 0x40 */ __io_proc write_proc;
    /* 0x44 */ __close_proc close_proc;
    /* 0x48 */ void* ref_con;
    /* 0x4C */ struct FILE* next_file_struct;
} FILE;

void __prep_buffer(FILE* file);

extern FILE __files[]; /* stdin, stdout, stderr, ... */
#define stdout (&__files[1])

u32 fwrite(const void* buffer, u32 size, u32 count, FILE* file);
u32 __fwrite(const void* buffer, u32 size, u32 count, FILE* file);
int fn_8006AA78(FILE* file, u32 offset, int whence); /* _fseek */
int fwide(FILE* file, int mode);
int fseek(FILE* file, s32 offset, int whence);
void* __memrchr(const void* src, int val, u32 n);
void __stdio_atexit(void);
void* __FileWrite(void* file, const char* buffer, u32 count);

extern u8 lbl_80497DF0[]; /* __lower_map */

/* GBA (Dolphin SDK; names after the SDK's) */
typedef void (*GBACallback)(s32 chan, s32 ret);

typedef void (*DSPCallback)(void* task);

typedef struct DSPTaskInfo {
    /* 0x00 */ volatile u32 state;
    /* 0x04 */ volatile u32 priority;
    /* 0x08 */ volatile u32 flags;
    /* 0x0C */ u16* iram_mmem_addr;
    /* 0x10 */ u32 iram_length;
    /* 0x14 */ u32 iram_addr;
    /* 0x18 */ u16* dram_mmem_addr;
    /* 0x1C */ u32 dram_length;
    /* 0x20 */ u32 dram_addr;
    /* 0x24 */ u16 dsp_init_vector;
    /* 0x26 */ u16 dsp_resume_vector;
    /* 0x28 */ DSPCallback init_cb;
    /* 0x2C */ DSPCallback res_cb;
    /* 0x30 */ DSPCallback done_cb;
    /* 0x34 */ DSPCallback req_cb;
    /* 0x38 */ struct DSPTaskInfo* next;
    /* 0x3C */ struct DSPTaskInfo* prev;
} DSPTaskInfo;

typedef struct GBABootInfo {
    /* 0x00 */ s32 paletteColor;
    /* 0x04 */ s32 paletteSpeed;
    /* 0x08 */ u8* programp;
    /* 0x0C */ s32 length;
    /* 0x10 */ u8* status;
    /* 0x14 */ GBACallback callback;
    /* 0x18 */ u8 readbuf[4];
    /* 0x1C */ u8 unk_0x1C[4];
    /* 0x20 */ s32 i;
    /* 0x24 */ u32 start; /* OSGetTick() */
    /* 0x28 */ s64 begin;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 unk_0x38;
    /* 0x3C */ u32 dummyWord[7];
    /* 0x58 */ u32 keyA;
    /* 0x5C */ s32 keyB;
    /* 0x60 */ u32 initialCode;
    /* 0x64 */ s32 unk_0x64;
} GBABootInfo; /* size 0x68 */

/* parameters of the DSP key task */
typedef struct GBASecParam {
    /* 0x00 */ u8 readbuf[4];
    /* 0x04 */ s32 paletteColor;
    /* 0x08 */ s32 paletteSpeed;
    /* 0x0C */ s32 length;
    /* 0x10 */ u32* out;
    /* 0x14 */ u8 padding0[0xC];
    /* 0x20 */ u32 keyA;
    /* 0x24 */ s32 keyB;
    /* 0x28 */ u8 padding1[0x18];
} GBASecParam; /* size 0x40 */

extern u16 lbl_804985D0[]; /* DSP program of the key task */
void* memcpy(void* dst, const void* src, u32 n);
void DCInvalidateRange(void* addr, u32 length);
void DCFlushRange(void* addr, u32 length);
DSPTaskInfo* fn_8003A040(DSPTaskInfo* task); /* DSPAddTask */
void fn_80076EBC(void* task);                /* DSPInitCallback */
void fn_80076F98(void* task);                /* DSPDoneCallback */

/* Dolphin SDK OSContext.c / OSThread.c */
typedef struct OSContext {
    /* 0x000 */ u32 gpr[32];
    /* 0x080 */ u32 cr;
    /* 0x084 */ u32 lr;
    /* 0x088 */ u32 ctr;
    /* 0x08C */ u32 xer;
    /* 0x090 */ f64 fpr[32];
    /* 0x190 */ u32 fpscr_pad;
    /* 0x194 */ u32 fpscr;
    /* 0x198 */ u32 srr0;
    /* 0x19C */ u32 srr1;
    /* 0x1A0 */ u16 mode;
    /* 0x1A2 */ u16 state;
    /* 0x1A4 */ u32 gqr[8];
    /* 0x1C4 */ u32 psf_pad;
    /* 0x1C8 */ f64 psf[32];
} OSContext; /* size 0x2C8 */

typedef struct OSThread OSThread;
typedef struct OSThreadQueue {
    /* 0x00 */ OSThread* head;
    /* 0x04 */ OSThread* tail;
} OSThreadQueue; /* size 0x8 */

void OSClearContext(OSContext* context);
void OSSetCurrentContext(OSContext* context);
void fn_8004613C(OSThreadQueue* queue); /* OSSleepThread */
void fn_80046228(OSThreadQueue* queue); /* OSWakeupThread */

typedef struct GBAControlBlock {
    /* 0x00 */ u8 output[5];
    /* 0x05 */ u8 input[5];
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ u8* status;
    /* 0x18 */ u8* ptr;
    /* 0x1C */ GBACallback callback;
    /* 0x20 */ s32 ret;
    /* 0x24 */ OSThreadQueue threadQueue;
    /* 0x30 */ s64 delay;
    /* 0x38 */ void (*proc)(s32 chan);
    /* 0x3C */ u8 unk_0x3C[0x4];
    /* 0x40 */ GBABootInfo bootInfo;
    /* 0xA8 */ u8 task[0x50]; /* DSPTaskInfo */
    /* 0xF8 */ void* param;   /* DSP parameter block */
    /* 0xFC */ u8 unk_0xFC[0x4];
} GBAControlBlock; /* size 0x100 */

extern void fn_80041FB4(const char* file, int line, const char* msg, ...); /* OSPanic */
extern u32 fn_80051CB4(void);                                              /* DSPCheckMailToDSP */
extern void fn_80051CEC(u32 mail);                                         /* DSPSendMailToDSP */
extern u32 fn_80075178(s32 chan, void (*callback)(s32 chan, u32 type));    /* SIGetTypeAsync */
void fn_80076D00(s32 chan, u32 type);                                      /* TypeAndStatusCallback */
void fn_80075D94(s32 chan, s32 ret);

extern GBAControlBlock lbl_804B9BA0[4]; /* __GBA */
extern BOOL lbl_8053A798;               /* __GBAReset */

/* channel whose DSP task this is */
static inline s32 GBATaskToChan(void* task) {
    s32 chan;

    for (chan = 0; chan < 4; chan++) {
        if (lbl_804B9BA0[chan].task == task) {
            return chan;
        }
    }
    fn_80041FB4("GBAKey.c", 169, "GBA - unexpected dsp call");
    return -1;
}

void fn_8007552C(s32 chan);          /* ShortCommandProc */
void fn_80076C60(s32 chan, s32 ret); /* __GBASyncCallback */
s32 fn_80076C94(s32 chan);           /* __GBASync */
s32 fn_80076E24(s32 chan, s32 outputBytes, s32 inputBytes, void (*proc)(s32 chan)); /* __GBATransfer */
void fn_8007689C(s32 chan);          /* ReadProc */
void fn_800769FC(s32 chan);          /* WriteProc */
s32 fn_80076A2C(s32 chan, u8* src, u8* status, GBACallback callback); /* GBAWriteAsync */
s32 fn_80075990(s32 chan, s32 paletteColor, s32 paletteSpeed, u8* programp, s32 length, u8* status,
                GBACallback callback); /* GBAJoyBootAsync */
void fn_800767D4(s32 chan, s32 ret);   /* last callback of the joy boot */
void fn_80075B74(s32 chan, s32 ret);   /* joy boot callbacks, in the order they run */
void fn_80075C44(s32 chan, s32 ret);
void fn_80075D14(s32 chan, s32 ret);
s32 fn_800768FC(s32 chan, u8* dst, u8* status, GBACallback callback); /* GBAReadAsync */
void fn_80077040(s32 chan, u8* readbuf);                              /* starts the DSP key task */

u32 OSGetTick(void);
void fn_80076408(s32 chan, s32 ret); /* joy boot: checks the bytes read back */
void fn_8007657C(s32 chan, s32 ret); /* joy boot: polls the status */

extern volatile u8 lbl_804985A0[]; /* joy boot constants; expected status bytes at 0 and 0x25 */

/* body of fn_800768FC (GBAReadAsync) */
static inline s32 GBAReadAsync(s32 chan, u8* dst, u8* status, GBACallback callback) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];

    if (gba->callback != NULL) {
        return 2;
    }
    gba->output[0] = 0x14;
    gba->ptr = dst;
    gba->status = status;
    gba->callback = callback;
    return fn_80076E24(chan, 1, 5, fn_8007689C);
}

/* SI sampling rate (names after the Dolphin SDK's SISamplingRate.c) */
typedef struct XY {
    /* 0x0 */ u16 line;
    /* 0x2 */ u8 count;
} XY;

XY XYNTSC_804984F8[12] = {
    { 246, 2 }, { 15, 18 }, { 30, 9 }, { 44, 6 }, { 52, 5 }, { 65, 4 },
    { 87, 3 }, { 87, 3 }, { 87, 3 }, { 131, 2 }, { 131, 2 }, { 131, 2 },
};

/* XYPAL */
XY lbl_80498528[12] = {
    { 296, 2 }, { 15, 21 }, { 29, 11 }, { 45, 7 }, { 52, 6 }, { 63, 5 },
    { 78, 4 }, { 104, 3 }, { 104, 3 }, { 104, 3 }, { 104, 3 }, { 156, 2 },
};

extern u32 SamplingRate_8053A790;

void OSReport(const char* msg, ...);
u32 VIGetTvFormat(void);
u32 SIGetType(s32 chan);
u32 fn_800752B4(u32 type); /* SIDecodeType */
u32 SISetXY(u32 x, u32 y);
void SISetSamplingRate(u32 msec);

/* EXI driver (names after the Dolphin SDK's EXIBios.c) */
typedef void (*EXICallback)(s32 chan, OSContext* context);

typedef struct EXIControl {
    /* 0x00 */ EXICallback exiCallback;
    /* 0x04 */ EXICallback tcCallback;
    /* 0x08 */ EXICallback extCallback;
    /* 0x0C */ volatile u32 state;
    /* 0x10 */ s32 immLen;
    /* 0x14 */ u8* immBuf;
    /* 0x18 */ u32 dev;
    /* 0x1C */ u32 id;
    /* 0x20 */ s32 idTime;
    /* 0x24 */ s32 items;
    /* 0x28 */ struct {
        u32 dev;
        EXICallback callback;
    } queue[3];
} EXIControl;

#define EXI_STATE_DMA 0x01
#define EXI_STATE_IMM 0x02
#define EXI_STATE_BUSY (EXI_STATE_DMA | EXI_STATE_IMM)
#define EXI_STATE_SELECTED 0x04
#define EXI_STATE_ATTACHED 0x08
#define EXI_STATE_LOCKED 0x10

extern EXIControl Ecb_804B97D8[3];

BOOL EXIImm(s32 chan, void* buf, s32 len, u32 type, EXICallback callback);
BOOL EXISync(s32 chan);
u32 EXIClearInterrupts(s32 chan, BOOL exi, BOOL tc, BOOL ext);
extern void* fn_800426A0(s16 interrupt); /* __OSGetInterruptHandler */
extern u32 fn_800402BC(void);            /* __OSGetDIConfig */
#define __OSDeviceCode (*(u16*)0x800030E6)

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void* memmove(void* dst, const void* src, u32 n);
s32 EXIGetID(s32 chan, u32 dev, u32* id);
void SetExiInterruptMask(s32 chan, EXIControl* exi);

/* SI polling handlers (names after the Dolphin SDK's SISamplingRate.c / SIBios.c) */
typedef void (*OSInterruptHandler)(s16 interrupt, OSContext* context);
extern OSInterruptHandler lbl_804B9A38[4]; /* RDSTHandler */
BOOL fn_80074260(BOOL enable);             /* SIEnablePollingInterrupt */

/* fdlibm (MSL) */
extern s32 fn_8006E5C8(f64 x, f64* y);        /* __ieee754_rem_pio2 */
extern f64 fn_8006E968(f64 x, f64 y);         /* __kernel_cos */
extern f64 fn_8006F8B0(f64 x, f64 y, s32 iy); /* __kernel_sin */
extern f64 fn_8007023C(f64 x);                /* sin */
extern const f64 lbl_8053B568;                /* 1.0 */
extern const f64 lbl_8053B570;                /* __kernel_cos C1 */
extern const f64 lbl_8053B578;                /* __kernel_cos C2 */
extern const f64 lbl_8053B580;                /* __kernel_cos C3 */
extern const f64 lbl_8053B588;                /* __kernel_cos C4 */
extern const f64 lbl_8053B590;                /* __kernel_cos C5 */
extern const f64 lbl_8053B598;                /* __kernel_cos C6 */
extern const f64 lbl_8053B5A0;                /* 0.5 */
extern const f64 lbl_8053B5A8;                /* 0.28125 */
extern const f64 lbl_8053B5F0;                /* __kernel_sin S2 */
extern const f64 lbl_8053B5F8;                /* __kernel_sin S3 */
extern const f64 lbl_8053B600;                /* __kernel_sin S4 */
extern const f64 lbl_8053B608;                /* __kernel_sin S5 */
extern const f64 lbl_8053B610;                /* __kernel_sin S6 */
extern const f64 lbl_8053B618;                /* __kernel_sin S1 */
extern const f64 lbl_8053B620;                /* 0.5 */
extern const f64 lbl_8053B660;                /* 0.0 */
extern const f64 lbl_8053B6A8;                /* 0.0 */

/* strtoul (MSL) */
typedef struct __InStrCtrl {
    /* 0x0 */ char* NextChar;
    /* 0x4 */ int NullCharDetected;
} __InStrCtrl;

int fn_8006D668(void* ctrl, int ch, int action); /* __StringRead */
/* __strtoul */
u32 fn_8006DC30(int base, int max_width, int (*readProc)(void*, int, int), void* readProcArg, int* chars_scanned,
                int* negative, int* overflow);

enum strtoul_scan_states {
    start = 0x01,
    check_for_zero = 0x02,
    leading_zero = 0x04,
    need_digit = 0x08,
    digit_loop = 0x10,
    finished = 0x20,
    failure = 0x40
};

#define final_state(scan_state) ((scan_state) & (finished | failure))
#define success(scan_state) ((scan_state) & (leading_zero | digit_loop | finished))

#define fetch() (count++, (*readProc)(readProcArg, 0, 0)) /* __GetAChar */
#define unget(c) (*readProc)(readProcArg, (c), 1)         /* __UngetAChar */

/* ctype (MSL) */
extern u8 lbl_80497CF0[0x100]; /* __ctype_map */
extern u8 lbl_80497EF0[0x100]; /* __upper_map */

static inline int isspace(int c) {
    return lbl_80497CF0[(u8)c] & 0x06; /* motion or space character */
}

static inline int isdigit(int c) {
    return lbl_80497CF0[(u8)c] & 0x10;
}

static inline int isalpha(int c) {
    return lbl_80497CF0[(u8)c] & 0xC0; /* lower or upper case letter */
}

static inline int toupper(int c) {
    return c == -1 ? -1 : (int)lbl_80497EF0[(u8)c];
}

extern int lbl_8053A738; /* errno */

extern f32 lbl_80539D38[]; /* __float_nan */

#define EDOM 0x21
#define ERANGE 0x22
#define LONG_MAX 0x7FFFFFFFL
#define LONG_MIN (-LONG_MAX - 1)

/* printf (MSL) */
#define CONVERSION_BUFF_SIZE 512

enum justification_options { left_justification, right_justification, zero_fill };
enum sign_options { only_minus, sign_always, space_holder };

typedef struct print_format {
    /* 0x0 */ u8 justification_options;
    /* 0x1 */ u8 sign_options;
    /* 0x2 */ u8 precision_specified;
    /* 0x3 */ u8 alternate_form;
    /* 0x4 */ u8 argument_options;
    /* 0x5 */ u8 conversion_char;
    /* 0x8 */ int field_width;
    /* 0xC */ int precision;
} print_format;

char* long2str_8006CDA0(s32 num, char* buff, print_format format);
char* fn_8006D9C0(char* dst, const char* src); /* strcpy */

/* exception table fragments (Metrowerks runtime) */
#define MAXFRAGMENTS 1

typedef struct FragmentInfo {
    /* 0x0 */ void* exception_info;
    /* 0x4 */ void* TOC;
    /* 0x8 */ int active;
} FragmentInfo;

extern FragmentInfo fragmentinfo_804B9378[MAXFRAGMENTS];

/* GCN_Mem_Alloc.c (Metrowerks runtime) */
extern volatile s32 lbl_80539C00; /* __OSCurrHeap */

void* OSGetArenaHi(void);
void* OSGetArenaLo(void);
void OSSetArenaLo(void* newLo);
void fn_80040B04(s32 heap, void* ptr);                             /* OSFreeToHeap */
s32 fn_80040B80(s32 heap);                                         /* OSSetCurrentHeap */
void* fn_80040B90(void* arenaStart, void* arenaEnd, s32 maxHeaps); /* OSInitAlloc */
s32 fn_80040C00(void* start, void* end);                           /* OSCreateHeap */

static inline void InitDefaultHeap(void) {
    void* arenaLo;
    void* arenaHi;

    OSReport("GCN_Mem_Alloc.c : InitDefaultHeap. No Heap Available\n");
    OSReport("Metrowerks CW runtime library initializing default heap\n");

    arenaLo = OSGetArenaLo();
    arenaHi = OSGetArenaHi();

    arenaLo = fn_80040B90(arenaLo, arenaHi, 1);
    OSSetArenaLo(arenaLo);

    arenaLo = (void*)(((u32)arenaLo + 0x1F) & ~0x1F);
    arenaHi = (void*)((u32)arenaHi & ~0x1F);

    fn_80040B80(fn_80040C00(arenaLo, arenaHi));
    OSSetArenaLo(arenaLo = arenaHi);
}

/* abort_exit.c (MSL) */
extern int __aborting;
extern int __atexit_curr_func;
extern void (*__atexit_funcs[64])(void);
extern void (*__console_exit)(void);
extern void (*_dtors[])(void);

void __begin_critical_region(int region);
void __end_critical_region(int region);
void __kill_critical_regions(void);
void __destroy_global_chain(void);
void _ExitProcess(void);

#define SIGABRT 1
int fn_8006D6F8(int sig); /* raise */

/* signal.c (MSL) */
typedef void (*__signal_func_ptr)(int sig);

#define SIG_DFL ((__signal_func_ptr)0)
#define SIG_IGN ((__signal_func_ptr)1)
#define __signal_max 6

extern __signal_func_ptr lbl_804B97C0[__signal_max]; /* signal_funcs */

/* uart_console_io (MSL) */
#define OS_CONSOLE_DEVELOPMENT 0x20000000

extern u32 fn_8003F938(void);                                                /* OSGetConsoleType */
extern s32 fn_80073938(u32 baudRate);                                        /* InitializeUART */
extern s32 fn_800739A8(void* buffer, u32 count);                             /* WriteUARTN */
extern s32 fn_80066280(u32 handle, u8* buffer, u32* count, void* ref_con); /* __TRK_write_console */
extern int lbl_8053A740;                                                     /* initialized */

static inline int __init_uart_console(void) {
    int err = 0;

    if (lbl_8053A740 == 0) {
        err = fn_80073938(57600);
        if (err == 0) {
            lbl_8053A740 = 1;
        }
    }
    return err;
}

/* alloc.c (MSL; names after MSL's) */
typedef struct Block {
    /* 0x0 */ struct Block* prev_;
    /* 0x4 */ struct Block* next_;
    /* 0x8 */ u32 max_size_;
    /* 0xC */ u32 size_;
} Block; /* its SubBlocks follow, the last word is a pointer to the first free one */

typedef struct SubBlock {
    /* 0x0 */ u32 size_;    /* bit 1: allocated, bit 2: the previous one is allocated */
    /* 0x4 */ Block* block_; /* bit 0 set */
    /* 0x8 */ struct SubBlock* prev_;
    /* 0xC */ struct SubBlock* next_;
} SubBlock;

typedef struct FixSubBlock {
    /* 0x0 */ struct FixBlock* block_;
    /* 0x4 */ struct FixSubBlock* next_;
} FixSubBlock;

typedef struct FixBlock {
    /* 0x00 */ struct FixBlock* prev_;
    /* 0x04 */ struct FixBlock* next_;
    /* 0x08 */ u32 client_size_;
    /* 0x0C */ FixSubBlock* start_;
    /* 0x10 */ u32 n_allocated_;
} FixBlock;

typedef struct FixStart {
    /* 0x0 */ FixBlock* tail_;
    /* 0x4 */ FixBlock* head_;
} FixStart;

typedef struct __mem_pool_obj {
    /* 0x00 */ Block* start_;
    /* 0x04 */ FixStart fix_start[6];
} __mem_pool_obj; /* size 0x34 */

#define max_fix_size 0x44
/* the word before the client's memory: its FixBlock, or a Block with bit 0 set */
#define Block_tag(ptr) (*(u32*)((char*)(ptr) - 4))

#define Block_size(ths) ((ths)->size_ & ~7)
#define Block_start(ths) (*(SubBlock**)((char*)(ths) + Block_size(ths) - sizeof(u32)))

#define SubBlock_from_pointer(ptr) ((SubBlock*)((char*)(ptr) - 8))
#define SubBlock_size(ths) ((ths)->size_ & ~7)
#define SubBlock_block(ths) ((Block*)((u32)(ths)->block_ & ~1))
#define SubBlock_is_free(ths) (!((ths)->size_ & 2))

extern __mem_pool_obj lbl_804B9488; /* get_malloc_pool's protopool */
extern u8 lbl_8053A730;             /* get_malloc_pool's init */

void* memset(void* dst, int val, u32 n);
void fn_80067AF4(void* ptr);                                 /* __sys_free */
void fn_80067DA8(__mem_pool_obj* pool, void* ptr);           /* __pool_free */
void fn_80067E00(__mem_pool_obj* pool, void* ptr, u32 size); /* deallocate_from_fixed_pools */
void fn_80067F58(__mem_pool_obj* pool, void* ptr);           /* deallocate_from_var_pools */

static inline void SubBlock_set_free(SubBlock* ths) {
    u32 this_size = SubBlock_size(ths);

    ths->size_ &= ~2;
    *(u32*)((char*)ths + this_size) &= ~4;
    *(u32*)((char*)ths + this_size - sizeof(u32)) = this_size;
}

/* a free SubBlock has its size in its last word too */
#define SubBlock_set_size(ths, sz)                                                                                     \
    (ths)->size_ &= 7;                                                                                                 \
    (ths)->size_ |= (sz) & ~7;                                                                                         \
    if (SubBlock_is_free(ths)) {                                                                                       \
        *(u32*)((char*)(ths) + (sz) - sizeof(u32)) = (sz);                                                             \
    }

static inline SubBlock* SubBlock_merge_prev(SubBlock* ths, SubBlock** start) {
    u32 prevsz;
    SubBlock* p;

    if (!(ths->size_ & 4)) {
        prevsz = *(u32*)((char*)ths - sizeof(u32));
        if (prevsz & 2) {
            return ths;
        }
        p = (SubBlock*)((char*)ths - prevsz);
        SubBlock_set_size(p, prevsz + SubBlock_size(ths));
        if (*start == ths) {
            *start = (*start)->next_;
        }
        ths->next_->prev_ = ths->prev_;
        ths->next_->prev_->next_ = ths->next_;
        return p;
    }
    return ths;
}

static inline void SubBlock_merge_next(SubBlock* ths, SubBlock** start) {
    SubBlock* next = (SubBlock*)((char*)ths + SubBlock_size(ths));
    u32 this_size;

    if (SubBlock_is_free(next)) {
        this_size = SubBlock_size(ths) + SubBlock_size(next);
        SubBlock_set_size(ths, this_size);
        if (SubBlock_is_free(ths)) {
            *(u32*)((char*)ths + this_size) &= ~4;
        } else {
            *(u32*)((char*)ths + this_size) |= 4;
        }
        if (*start == next) {
            *start = (*start)->next_;
        }
        if (*start == next) {
            *start = NULL;
        }
        next->next_->prev_ = next->prev_;
        next->prev_->next_ = next->next_;
    }
}

static inline void Block_link(Block* ths, SubBlock* sb) {
    SubBlock** st;

    SubBlock_set_free(sb);
    st = &Block_start(ths);
    if (*st != NULL) {
        sb->prev_ = (*st)->prev_;
        sb->prev_->next_ = sb;
        sb->next_ = *st;
        (*st)->prev_ = sb;
        *st = sb;
        *st = SubBlock_merge_prev(*st, st);
        SubBlock_merge_next(*st, st);
    } else {
        *st = sb;
        sb->prev_ = sb;
        sb->next_ = sb;
    }
    if (ths->max_size_ < SubBlock_size(*st)) {
        ths->max_size_ = SubBlock_size(*st);
    }
}

/* one free SubBlock fills the whole Block */
static inline int Block_empty(Block* ths) {
    SubBlock* sb = (SubBlock*)((char*)ths + sizeof(Block));

    return SubBlock_is_free(sb) && SubBlock_size(sb) == Block_size(ths) - sizeof(Block) - 8;
}

static inline Block* __unlink(__mem_pool_obj* pool, Block* b) {
    Block* result = b->next_;

    if (result == b) {
        result = NULL;
    }
    if (pool->start_ == b) {
        pool->start_ = result;
    }
    if (result != NULL) {
        result->prev_ = b->prev_;
        result->prev_->next_ = result;
    }
    b->next_ = NULL;
    b->prev_ = NULL;
    return result;
}

static inline __mem_pool_obj* get_malloc_pool(void) {
    if (!lbl_8053A730) {
        memset(&lbl_804B9488, 0, sizeof(__mem_pool_obj));
        lbl_8053A730 = 1;
    }
    return &lbl_804B9488;
}

static inline u32 __msize_inline(void* ptr) {
    u32 size;

    if ((Block_tag(ptr) & 1) == 0) {
        size = ((FixBlock*)Block_tag(ptr))->client_size_;
    } else {
        size = SubBlock_size(SubBlock_from_pointer(ptr)) - 8;
    }
    return size;
}

extern FILE __files[];
int fn_8006A718(FILE* file); /* fflush */
int fn_8006A850(FILE* file); /* fclose */

void __unregister_fragment(int fragmentID) {
    FragmentInfo* f;

    if (fragmentID >= 0 && fragmentID < MAXFRAGMENTS) {
        f = &fragmentinfo_804B9378[fragmentID];
        f->exception_info = 0;
        f->TOC = 0;
        f->active = 0;
    }
}

int __register_fragment(void* info, void* TOC) {
    FragmentInfo* f;
    int i;

    for (i = 0, f = fragmentinfo_804B9378; i < MAXFRAGMENTS; ++i, ++f) {
        if (f->active == 0) {
            f->exception_info = info;
            f->TOC = TOC;
            f->active = 1;
            return i;
        }
    }
    return -1;
}

#pragma auto_inline off /* alloc.c, a separate file, calls it */
void fn_80067AF4(void* ptr) {
    if (lbl_80539C00 == -1) {
        InitDefaultHeap();
    }
    fn_80040B04(lbl_80539C00, ptr);
}
#pragma auto_inline reset

#pragma auto_inline off /* raise, a separate file, calls it */
void exit(int status) {
    void (**dtor)(void);

    if (!__aborting) {
        __begin_critical_region(0);
        __end_critical_region(0);
        __destroy_global_chain();

        dtor = _dtors;
        while (*dtor != NULL) {
            (*dtor)();
            dtor++;
        }

        if (__stdio_exit != NULL) {
            __stdio_exit();
            __stdio_exit = NULL;
        }
    }

    __begin_critical_region(0);
    while (__atexit_curr_func > 0) {
        __atexit_funcs[--__atexit_curr_func]();
    }
    __end_critical_region(0);
    __kill_critical_regions();

    if (__console_exit != NULL) {
        __console_exit();
        __console_exit = NULL;
    }
    _ExitProcess();
}
#pragma auto_inline reset

void fn_80067C9C(void) {
    fn_8006D6F8(SIGABRT);
    __aborting = 1;

    __begin_critical_region(0);
    while (__atexit_curr_func > 0) {
        __atexit_funcs[--__atexit_curr_func]();
    }
    __end_critical_region(0);
    __kill_critical_regions();

    if (__console_exit != NULL) {
        __console_exit();
        __console_exit = NULL;
    }
    _ExitProcess();
}

#pragma auto_inline off /* __close_all, a separate file, calls it */
void fn_80067D38(void* ptr) {
    __begin_critical_region(1);
    fn_80067DA8(get_malloc_pool(), ptr);
    __end_critical_region(1);
}
#pragma auto_inline reset

void fn_80067DA8(__mem_pool_obj* pool, void* ptr) {
    u32 size;

    if (ptr == NULL) {
        return;
    }

    size = __msize_inline(ptr);
    if (size <= max_fix_size) {
        fn_80067E00(pool, ptr, size);
    } else {
        fn_80067F58(pool, ptr);
    }
}

extern const u32 lbl_8045DD38[6]; /* fix_pool_sizes */
void fn_80067E00(__mem_pool_obj* pool, void* ptr, u32 size) {
    u32 i = 0;
    FixSubBlock* p;
    FixBlock* b;
    FixStart* fs;

    while (size > lbl_8045DD38[i]) {
        ++i;
    }

    p = (FixSubBlock*)((char*)ptr - 4);
    b = p->block_;
    fs = &pool->fix_start[i];

    /* a full block gets room again: make it the head */
    if (b->start_ == NULL && fs->head_ != b) {
        if (fs->tail_ == b) {
            fs->head_ = fs->head_->prev_;
            fs->tail_ = fs->tail_->prev_;
        } else {
            b->prev_->next_ = b->next_;
            b->next_->prev_ = b->prev_;
            b->next_ = fs->head_;
            b->prev_ = b->next_->prev_;
            b->prev_->next_ = b;
            b->next_->prev_ = b;
            fs->head_ = b;
        }
    }

    p->next_ = b->start_;
    b->start_ = p;

    /* nothing left in use: give the block back */
    if (--b->n_allocated_ == 0) {
        if (fs->head_ == b) {
            fs->head_ = b->next_;
        }
        if (fs->tail_ == b) {
            fs->tail_ = b->prev_;
        }
        b->prev_->next_ = b->next_;
        b->next_->prev_ = b->prev_;
        if (fs->head_ == b) {
            fs->head_ = NULL;
        }
        if (fs->tail_ == b) {
            fs->tail_ = NULL;
        }
        fn_80067F58(pool, b);
    }
}

void fn_80067F58(__mem_pool_obj* pool, void* ptr) {
    SubBlock* sb = SubBlock_from_pointer(ptr);
    Block* b = SubBlock_block(sb);

    Block_link(b, sb);
    if (Block_empty(b)) {
        __unlink(pool, b);
        fn_80067AF4(b);
    }
}

#pragma auto_inline off
int fn_800681EC(void) {
    int result = 0;
    FILE* file = &__files[0];

    while (file != NULL) {
        if (file->file_mode.file_kind != 0 && fn_8006A718(file) != 0) {
            result = -1;
        }
        file = file->next_file_struct;
    }
    return result;
}
#pragma auto_inline reset

void __close_all(void) {
    FILE* file = &__files[0];
    FILE* last;

    __begin_critical_region(2);
    while (file != NULL) {
        if (file->file_mode.file_kind != 0) {
            fn_8006A850(file);
        }
        last = file;
        file = file->next_file_struct;
        if (last->is_dynamically_allocated) {
            fn_80067D38(last);
        } else {
            last->file_mode.file_kind = 3;
            if (file != NULL && file->is_dynamically_allocated) {
                last->next_file_struct = NULL;
            }
        }
    }
    __end_critical_region(2);
}

#pragma auto_inline off /* printf.c, a separate file, calls it */
void fn_80068304(const decform* form, f64 x, decimal* dec) {
    s16 digits = form->digits;
    int i;

    fn_800684A8(dec, x);
    if (dec->sig.text[0] > 9) {
        return;
    }
    if (digits > 36) {
        digits = 36;
    }
    __rounddec(dec, digits);
    while (dec->sig.length < digits) {
        dec->sig.text[dec->sig.length++] = 0;
    }
    dec->exponent -= dec->sig.length - 1;
    for (i = 0; i < dec->sig.length; i++) {
        dec->sig.text[i] += '0';
    }
}

#pragma use_lmw_stmw on
void fn_800684A8(decimal* dec, f64 x) {
    char sign = signbit(x) != 0;

    if (lbl_8053B418 == x) {
        dec->sign = sign;
        dec->exponent = 0;
        dec->sig.length = 1;
        dec->sig.text[0] = 0;
        return;
    }
    if (!isfinite(x)) {
        dec->sign = sign;
        dec->exponent = 0;
        dec->sig.length = 1;
        dec->sig.text[0] = fpclassify(x) == FP_NAN ? 'N' : 'I';
        return;
    }
    if (sign != 0) {
        x = -x;
    }
    {
        decimal int_d, pow2_d;
        f64 integer;
        s32 exp;
        f64 frac = fn_8006FEF0(x, &exp);
        s32 num_bits_extract = 53 - __count_trailing_zero(frac);

        fn_8006885C(&pow2_d, exp - num_bits_extract);
        fn_80070140(fn_8006FF7C(frac, num_bits_extract), &integer);
        __ull2dec(&int_d, fn_80067944(integer));
        fn_80069FE0(dec, &int_d, &pow2_d);
        dec->sign = sign;
    }
}
#pragma use_lmw_stmw reset

#pragma auto_inline reset

#pragma use_lmw_stmw on
void fn_80069FE0(decimal* result, const decimal* x, const decimal* y) {
    int yLength = y->sig.length;
    int xLength = x->sig.length;
    u32 accumulator = 0;
    u8 mantissa[36 * 2];
    int i = xLength + yLength - 1;
    u8* ip = mantissa + i + 1;
    u8* ep = ip;

    result->sign = 0;

    for (; i > 0; i--) {
        int k = yLength - 1;
        int j = i - k - 1;
        int l;
        int t;
        const u8* jp;
        const u8* kp;

        if (j < 0) {
            j = 0;
            k = i - 1;
        }

        jp = x->sig.text + j;
        kp = y->sig.text + k;
        l = k + 1;
        t = xLength - j;

        if (l > t) {
            l = t;
        }

        for (; l > 0; l--, jp++, kp--) {
            accumulator += *jp * *kp;
        }

        *--ip = accumulator % 10;
        accumulator /= 10;
    }

    result->exponent = x->exponent + y->exponent;

    if (accumulator) {
        *--ip = accumulator;
        result->exponent++;
    }

    for (i = 0; i < 36 && ip < ep; i++, ip++) {
        result->sig.text[i] = *ip;
    }
    result->sig.length = i;

    if (ip < ep && *ip >= 5) {
        if (*ip == 5) {
            u8* jp = ip + 1;

            for (; jp < ep; jp++) {
                if (*jp != 0) {
                    goto round;
                }
            }
            if ((ip[-1] & 1) == 0) {
                return;
            }
        }
    round:
        __dorounddecup(result, result->sig.length);
    }
}
#pragma use_lmw_stmw reset

s32 fn_8006A258(s32 n) {
    s32 sign = n >> 31;

    return (sign ^ n) - sign;
}

#pragma push
#pragma defer_codegen on
#pragma auto_inline off
s32 __flush_buffer(FILE* file, u32* bytes_flushed) {
    u32 buffer_len;
    s32 ioresult;

    buffer_len = file->buffer_ptr - file->buffer;
    if (buffer_len) {
        file->buffer_len = buffer_len;
        ioresult = file->write_proc(file->handle, file->buffer, &file->buffer_len, file->ref_con);
        if (bytes_flushed) {
            *bytes_flushed = file->buffer_len;
        }
        if (ioresult) {
            return ioresult;
        }
        file->position += file->buffer_len;
    }
    __prep_buffer(file);
    return 0;
}
#pragma pop
void __prep_buffer(FILE* file) {
    file->buffer_ptr = file->buffer;
    file->buffer_len = file->buffer_size;
    file->buffer_len -= file->position & file->buffer_alignment;
    file->buffer_pos = file->position;
}

#pragma auto_inline off
void __end_critical_region(int region) {

}

void __begin_critical_region(int region) {

}
#pragma auto_inline reset

void __kill_critical_regions(void) {

}

s32 fn_8006A36C(s32 c) {
    return c == -1 ? -1 : lbl_80497DF0[(u8)c];
}

#pragma push
#pragma use_lmw_stmw on
#pragma dont_inline on /* a separate file in the original: __prep_buffer stays a call */
u32 __fwrite(const void* buffer, u32 size, u32 count, FILE* file) {
    u8* write_ptr;
    u32 num_bytes;
    u32 bytes_to_go;
    u32 bytes_written;
    int ioresult;
    int always_buffer;

    if (fwide(file, 0) == 0) {
        fwide(file, -1);
    }

    bytes_to_go = size * count;
    if (!bytes_to_go || file->file_state.error || file->file_mode.file_kind == 0) {
        return 0;
    }
    if (file->file_mode.file_kind == 2) {
        __stdio_atexit();
    }

    always_buffer = !file->file_mode.binary_io || file->file_mode.buffer_mode == 2 || file->file_mode.buffer_mode == 1;

    if (file->file_state.io_state == 0) {
        if (file->file_mode.io_mode & 2) {
            if (file->file_mode.io_mode & 4) {
                if (fseek(file, 0, 2)) {
                    return 0;
                }
            }
            file->file_state.io_state = 1;
            __prep_buffer(file);
        }
    }
    if (file->file_state.io_state != 1) {
        file->file_state.error = 1;
        file->buffer_len = 0;
        return 0;
    }

    write_ptr = (u8*)buffer;
    bytes_written = 0;
    if (bytes_to_go && (file->buffer_ptr != file->buffer || always_buffer)) {
        file->buffer_len = file->buffer_size - (file->buffer_ptr - file->buffer);
        do {
            u8* newline = NULL;

            num_bytes = file->buffer_len;
            if (num_bytes > bytes_to_go) {
                num_bytes = bytes_to_go;
            }
            if (file->file_mode.buffer_mode == 1 && num_bytes) {
                if ((newline = __memrchr(write_ptr, '\n', num_bytes)) != NULL) {
                    num_bytes = newline + 1 - write_ptr;
                }
            }
            if (num_bytes) {
                memcpy(file->buffer_ptr, write_ptr, num_bytes);
                write_ptr += num_bytes;
                bytes_written += num_bytes;
                bytes_to_go -= num_bytes;
                file->buffer_ptr += num_bytes;
                file->buffer_len -= num_bytes;
            }
            if (!file->buffer_len || newline != NULL || file->file_mode.buffer_mode == 0) {
                ioresult = __flush_buffer(file, NULL);
                if (ioresult) {
                    file->file_state.error = 1;
                    file->buffer_len = 0;
                    bytes_to_go = 0;
                    break;
                }
            }
        } while (bytes_to_go && always_buffer);
    }

    if (bytes_to_go && !always_buffer) {
        u8* save_buffer = file->buffer;
        u32 save_size = file->buffer_size;

        file->buffer = write_ptr;
        file->buffer_size = bytes_to_go;
        file->buffer_ptr = write_ptr + bytes_to_go;
        if (__flush_buffer(file, &num_bytes) != 0) {
            file->file_state.error = 1;
            file->buffer_len = 0;
        }
        bytes_written += num_bytes;
        file->buffer = save_buffer;
        file->buffer_size = save_size;
        __prep_buffer(file);
        file->buffer_len = 0;
    }

    if (file->file_mode.buffer_mode != 2) {
        file->buffer_len = 0;
    }
    return (bytes_written + size - 1) / size;
}
#pragma pop

#pragma auto_inline off
u32 fwrite(const void* buffer, u32 size, u32 count, FILE* file) {
    u32 ret;

    __begin_critical_region(2);
    ret = __fwrite(buffer, size, count, file);
    __end_critical_region(2);
    return ret;
}

#pragma auto_inline reset

s32 fn_8006ACE8(FILE* file); /* ftell */
int fn_8006A718(FILE* file) {
    s32 position;

    if (file == NULL) {
        return fn_800681EC();
    }
    if (file->file_state.error || file->file_mode.file_kind == 0) {
        return -1;
    }
    if (file->file_mode.io_mode == 1) {
        return 0;
    }
    if (file->file_state.io_state >= 3) {
        file->file_state.io_state = 2;
    }
    if (file->file_state.io_state == 2) {
        file->buffer_len = 0;
    }
    if (file->file_state.io_state != 1) {
        file->file_state.io_state = 0;
        return 0;
    }
    if (file->file_mode.file_kind != 1) {
        position = 0;
    } else {
        position = fn_8006ACE8(file);
    }
    if (__flush_buffer(file, NULL)) {
        file->file_state.error = 1;
        file->buffer_len = 0;
        return -1;
    }
    file->file_state.io_state = 0;
    file->position = position;
    file->buffer_len = 0;
    return 0;
}

int fn_8006A850(FILE* file) {
    int flush_result;
    int close_result;

    if (file == NULL) {
        return -1;
    }
    if (file->file_mode.file_kind == 0) {
        return 0;
    }
    flush_result = fn_8006A718(file);
    close_result = file->close_proc(file->handle);
    file->file_mode.file_kind = 0;
    file->handle = NULL;
    if (file->file_state.free_buffer) {
        fn_80067D38(file->buffer);
    }
    return (flush_result || close_result) ? -1 : 0;
}

static inline s32 _ftell(FILE* file) {
    s32 undoCount = 0;
    s32 position;

    if ((file->file_mode.file_kind != 1 && file->file_mode.file_kind != 2) || file->file_state.error) {
        lbl_8053A738 = 0x28;
        return -1;
    }
    if (file->file_state.io_state == 0) {
        return file->position;
    }

    position = file->buffer_pos + (file->buffer_ptr - file->buffer);
    if (file->file_state.io_state >= 3) {
        undoCount = file->file_state.io_state - 2;
        position -= undoCount;
    }
    if (!file->file_mode.binary_io) {
        s32 count = file->buffer_ptr - file->buffer - undoCount;
        u8* p = file->buffer;

        while (count--) {
            if (*p++ == '\n') {
                position++;
            }
        }
    }
    return position;
}

int fseek(FILE* file, s32 offset, int whence) {
    int ret;

    __begin_critical_region(2);
    ret = fn_8006AA78(file, offset, whence);
    __end_critical_region(2);
    return ret;
}

int fn_8006AA78(FILE* file, u32 offset, int whence) {
    if (file->file_mode.file_kind != 1 || file->file_state.error) {
        lbl_8053A738 = 0x28;
        return -1;
    }
    if (file->file_state.io_state == 1) {
        if (__flush_buffer(file, NULL)) {
            file->file_state.error = 1;
            file->buffer_len = 0;
            lbl_8053A738 = 0x28;
            return -1;
        }
    }
    if (whence == 1) {
        whence = 0;
        offset += _ftell(file);
    }
    if (whence != 2 && file->file_mode.io_mode != 3 &&
        (file->file_state.io_state == 2 || file->file_state.io_state == 3)) {
        if (offset >= file->position || offset < file->buffer_pos) {
            file->file_state.io_state = 0;
        } else {
            file->buffer_ptr = file->buffer + (offset - file->buffer_pos);
            file->buffer_len = file->position - offset;
            file->file_state.io_state = 2;
        }
    } else {
        file->file_state.io_state = 0;
    }
    if (file->file_state.io_state == 0) {
        if (file->position_proc != NULL && file->position_proc(file->handle, &offset, whence, file->ref_con)) {
            file->file_state.error = 1;
            file->buffer_len = 0;
            lbl_8053A738 = 0x28;
            return -1;
        }
        file->file_state.eof = 0;
        file->position = offset;
        file->buffer_len = 0;
    }
    return 0;
}

static int unicode_to_UTF8(char* s, u16 wchar) {
    int number_of_bytes;
    char* target_ptr;
    char first_byte_mark[4] = { 0x00, 0x00, 0xc0, 0xe0 };

    if (!s) {
        return 0;
    }

    if (wchar < 0x0080) {
        number_of_bytes = 1;
    } else if (wchar < 0x0800) {
        number_of_bytes = 2;
    } else {
        number_of_bytes = 3;
    }

    target_ptr = s + number_of_bytes;

    switch (number_of_bytes) {
        case 3:
            *--target_ptr = (wchar & 0x003f) | 0x80;
            wchar >>= 6;
        case 2:
            *--target_ptr = (wchar & 0x003f) | 0x80;
            wchar >>= 6;
        case 1:
            *--target_ptr = wchar | first_byte_mark[number_of_bytes];
    }

    return number_of_bytes;
}

/* ftell */
s32 fn_8006ACE8(FILE* file) {
    s32 ret;

    __begin_critical_region(2);
    ret = _ftell(file);
    __end_critical_region(2);
    return ret;
}

char* fn_8006D97C(char* dst, const char* src, u32 n);
#pragma push
#pragma use_lmw_stmw on
u32 wcstombs(char* s, const u16* pwcs, u32 n) {
    int chars_written = 0;
    int result;
    char temp[3];
    u16* source;

    if (!s || !pwcs) {
        return 0;
    }

    source = (u16*)pwcs;
    while (chars_written <= n) {
        if (!*source) {
            *(s + chars_written) = '\0';
            break;
        } else {
            result = unicode_to_UTF8(temp, *source++);
            if ((chars_written + result) <= n) {
                fn_8006D97C(s + chars_written, temp, result);
                chars_written += result;
            } else {
                break;
            }
        }
    }

    return chars_written;
}
#pragma pop

#pragma auto_inline off
int fn_8006AEE4(const void* s1, const void* s2, u32 n) {
    const u8* p1;
    const u8* p2;

    for (p1 = (const u8*)s1 - 1, p2 = (const u8*)s2 - 1, n++; --n;) {
        if (*++p1 != *++p2) {
            return (*p1 < *p2) ? -1 : 1;
        }
    }
    return 0;
}
#pragma auto_inline reset

void fn_8006B054(void* dst, const void* src, u32 n); /* __copy_longs_rev_unaligned */
void fn_8006B100(void* dst, const void* src, u32 n); /* __copy_longs_unaligned */
void fn_8006B1C0(void* dst, const void* src, u32 n); /* __copy_longs_rev_aligned */
void fn_8006B268(void* __restrict dst, const void* __restrict src, u32 n); /* __copy_longs_aligned */
void* __memrchr(const void* src, int val, u32 n) {
    const u8* p;
    u32 v = (u8)val;

    for (p = (const u8*)src + n, n++; --n;) {
        if (*--p == v) {
            return (void*)p;
        }
    }
    return NULL;
}

void fn_8006B054(void* dst, const void* src, u32 n); /* __copy_longs_rev_unaligned */
void fn_8006B100(void* dst, const void* src, u32 n); /* __copy_longs_unaligned */
void fn_8006B1C0(void* dst, const void* src, u32 n); /* __copy_longs_rev_aligned */
void fn_8006B268(void* __restrict dst, const void* __restrict src, u32 n); /* __copy_longs_aligned */
void* memchr(const void* src, int val, u32 n) {
    const u8* p;
    u32 v = (u8)val;

    for (p = (const u8*)src - 1, n++; --n;) {
        if (*++p == v) {
            return (void*)p;
        }
    }
    return NULL;
}

void* memmove(void* dst, const void* src, u32 n) {
    const u8* p;
    u8* q;
    int rev = (u32)src < (u32)dst;

    if (n >= 32) {
        if (((u32)dst ^ (u32)src) & 3) {
            if (!rev) {
                fn_8006B100(dst, src, n);
            } else {
                fn_8006B054(dst, src, n);
            }
        } else {
            if (!rev) {
                fn_8006B268(dst, src, n);
            } else {
                fn_8006B1C0(dst, src, n);
            }
        }
        return dst;
    }

    if (!rev) {
        for (p = (const u8*)src - 1, q = (u8*)dst - 1, n++; --n;) {
            *++q = *++p;
        }
    } else {
        for (p = (const u8*)src + n, q = (u8*)dst + n, n++; --n;) {
            *--q = *--p;
        }
    }
    return dst;
}

void fn_8006B054(void* dst, const void* src, u32 n) {
    u32 i;
    u32 v1;
    u32 v2;
    u32 src_offset;
    u32 left_shift;
    u32 right_shift;

    ((u8*)src) += n;
    ((u8*)dst) += n;

    i = (u32)dst & 3;
    if (i) {
        n -= i;
        do {
            *--((u8*)dst) = *--((u8*)src);
        } while (--i);
    }

    src_offset = (u32)src & 3;
    left_shift = src_offset << 3;
    right_shift = 32 - left_shift;

    ((u8*)src) += 4 - src_offset;

    i = n >> 3;
    v1 = *--((u32*)src);
    do {
        v2 = *--((u32*)src);
        *--((u32*)dst) = (v2 << left_shift) | (v1 >> right_shift);
        v1 = *--((u32*)src);
        *--((u32*)dst) = (v1 << left_shift) | (v2 >> right_shift);
    } while (--i);

    if (n & 4) {
        v2 = *--((u32*)src);
        *--((u32*)dst) = (v2 << left_shift) | (v1 >> right_shift);
    }

    n &= 3;
    if (n) {
        ((u8*)src) += src_offset;
        do {
            *--((u8*)dst) = *--((u8*)src);
        } while (--n);
    }
}

void fn_8006B100(void* dst, const void* src, u32 n) {
    u32 i;
    u32 v1;
    u32 v2;
    u32 src_offset;
    u32 left_shift;
    u32 right_shift;

    i = (-(u32)dst) & 3;

    src = (u8*)src - 1;
    dst = (u8*)dst - 1;

    if (i) {
        n -= i;
        do {
            *++((u8*)dst) = *++((u8*)src);
        } while (--i);
    }

    src_offset = (u32)((u8*)src + 1) & 3;
    left_shift = src_offset << 3;
    right_shift = 32 - left_shift;

    ((u8*)src) -= src_offset;

    ((u32*)src) = (u32*)((u8*)src + 1) - 1;
    ((u32*)dst) = (u32*)((u8*)dst + 1) - 1;

    i = n >> 3;
    v1 = *++((u32*)src);
    do {
        v2 = *++((u32*)src);
        *++((u32*)dst) = (v1 << left_shift) | (v2 >> right_shift);
        v1 = *++((u32*)src);
        *++((u32*)dst) = (v2 << left_shift) | (v1 >> right_shift);
    } while (--i);

    if (n & 4) {
        v2 = *++((u32*)src);
        *++((u32*)dst) = (v1 << left_shift) | (v2 >> right_shift);
    }

    ((u8*)src) = (u8*)((u32*)src + 1) - 1;
    ((u8*)dst) = (u8*)((u32*)dst + 1) - 1;

    n &= 3;
    if (n) {
        ((u8*)src) -= 4 - src_offset;
        do {
            *++((u8*)dst) = *++((u8*)src);
        } while (--n);
    }
}

void fn_8006B1C0(void* __restrict dst, const void* __restrict src, u32 n) {
    u32 i;

    src = (u8*)src + n;
    dst = (u8*)dst + n;

    i = (u32)dst & 3;
    if (i) {
        n -= i;
        do {
            *--((u8*)dst) = *--((u8*)src);
        } while (--i);
    }

    i = n >> 5;
    if (i) {
        do {
            *--((u32*)dst) = *--((u32*)src);
            *--((u32*)dst) = *--((u32*)src);
            *--((u32*)dst) = *--((u32*)src);
            *--((u32*)dst) = *--((u32*)src);
            *--((u32*)dst) = *--((u32*)src);
            *--((u32*)dst) = *--((u32*)src);
            *--((u32*)dst) = *--((u32*)src);
            *--((u32*)dst) = *--((u32*)src);
        } while (--i);
    }

    i = (n & 31) >> 2;
    if (i) {
        do {
            *--((u32*)dst) = *--((u32*)src);
        } while (--i);
    }

    n &= 3;
    if (n) {
        do {
            *--((u8*)dst) = *--((u8*)src);
        } while (--n);
    }
}

void fn_8006B268(void* __restrict dst, const void* __restrict src, u32 n) {
    u32 i;

    i = (-(u32)dst) & 3;

    src = (u8*)src - 1;
    dst = (u8*)dst - 1;

    if (i) {
        n -= i;
        do {
            *++((u8*)dst) = *++((u8*)src);
        } while (--i);
    }

    src = (u32*)((u8*)src + 1) - 1;
    dst = (u32*)((u8*)dst + 1) - 1;

    i = n >> 5;
    if (i) {
        do {
            *++((u32*)dst) = *++((u32*)src);
            *++((u32*)dst) = *++((u32*)src);
            *++((u32*)dst) = *++((u32*)src);
            *++((u32*)dst) = *++((u32*)src);
            *++((u32*)dst) = *++((u32*)src);
            *++((u32*)dst) = *++((u32*)src);
            *++((u32*)dst) = *++((u32*)src);
            *++((u32*)dst) = *++((u32*)src);
        } while (--i);
    }

    i = (n & 31) >> 2;
    if (i) {
        do {
            *++((u32*)dst) = *++((u32*)src);
        } while (--i);
    }

    src = (u8*)((u32*)src + 1) - 1;
    dst = (u8*)((u32*)dst + 1) - 1;

    n &= 3;
    if (n) {
        do {
            *++((u8*)dst) = *++((u8*)src);
        } while (--n);
    }
}

void __stdio_atexit(void) {
    __stdio_exit = __close_all;
}

#pragma use_lmw_stmw on
int fn_8006B334(char* str, const char* format, ...) {
    va_list args;

    va_start(args, format);
    return __vsnprintf(str, 0xFFFFFFFF, format, args);
}

/* snprintf */
int fn_8006B414(char* str, u32 size, const char* format, ...) {
    va_list args;

    va_start(args, format);
    return __vsnprintf(str, size, format, args);
}

int fn_8006B4E8(char* str, u32 size, const char* format, va_list args) {
    return __vsnprintf(str, size, format, args);
}

int vprintf(const char* format, va_list args) {
    int ret;

    if (fwide(stdout, -1) >= 0) {
        return -1;
    }

    __begin_critical_region(2);
    ret = __pformatter(__FileWrite, stdout, format, args);
    __end_critical_region(2);
    return ret;
}

int fn_8006B5F4(FILE* file, const char* format, ...) {
    int ret;
    va_list args;

    if (fwide(file, -1) >= 0) {
        return -1;
    }

    __begin_critical_region(2);
    va_start(args, format);
    ret = __pformatter(__FileWrite, file, format, args);
    __end_critical_region(2);
    return ret;
}

void* fn_8006B6D4(void* ctrl, const char* buffer, u32 count) {
    __OutStrCtrl* osc = ctrl;
    u32 chars;

    chars = (osc->CharsWritten + count <= osc->MaxCharCount) ? count : osc->MaxCharCount - osc->CharsWritten;
    memcpy(osc->CharStr + osc->CharsWritten, buffer, chars);
    osc->CharsWritten += chars;
    return (void*)1;
}

void* __FileWrite(void* file, const char* buffer, u32 count) {
    return count == fwrite(buffer, 1, count, (FILE*)file) ? file : NULL;
}

#define table_ptr(i) (((char*)table_base) + (member_size * ((i) - 1)))

#define swap(dst, src, cnt)                                       \
    do {                                                          \
        char* p;                                                  \
        char* q;                                                  \
        u32 n = cnt;                                              \
        for (p = (char*)src - 1, q = (char*)dst - 1, n++; --n;) { \
            long tmp = *++q;                                      \
            *q = *++p;                                            \
            *p = tmp;                                             \
        }                                                         \
    } while (0)

void fn_8006C628(decimal* dec, int new_length) {
    char c;
    char* p;
    int carry;

    if (new_length < 0) {
    return_zero:
        dec->exponent = 0;
        dec->sig.length = 1;
        *dec->sig.text = '0';
        return;
    }

    if (new_length >= dec->sig.length) {
        return;
    }

    p = (char*)dec->sig.text + new_length + 1;
    c = *--p - '0';

    if (c == 5) {
        char* q = &((char*)dec->sig.text)[dec->sig.length];

        while (--q > p && *q == '0') {
        }
        carry = (q == p) ? p[-1] & 1 : 1;
    } else {
        carry = (c > 5);
    }

    while (new_length != 0) {
        c = *--p - '0' + carry;

        if ((carry = (c > 9)) != 0 || c == 0) {
            --new_length;
        } else {
            *p = c + '0';
            break;
        }
    }

    if (carry != 0) {
        dec->exponent += 1;
        dec->sig.length = 1;
        *dec->sig.text = '1';
        return;
    } else if (new_length == 0) {
        goto return_zero;
    }

    dec->sig.length = new_length;
}

/* printf.c's strings are one pool in .rodata */
#pragma readonly_strings on
#pragma pool_strings on
char* double2hex(f64 num, char* buff, print_format format) {
    decform form;
    f64 ld;
    print_format exp_format;
    decimal dec;
    char* p;
    u8* q;
    int i;
    s16 exp;
    u8 working_byte;
    char hex_digit;

    ld = num;

    if (format.precision > CONVERSION_BUFF_SIZE - 3) {
        return NULL;
    }

    form.style = 0;
    form.digits = 32;
    fn_80068304(&form, num, &dec);

    if (*dec.sig.text == 'I') {
        if (*(s16*)&ld & 0x8000) {
            buff -= 5;
            if (format.conversion_char == 'A') {
                fn_8006D9C0(buff, "\0-INF" + 1);
            } else {
                fn_8006D9C0(buff, "-inf");
            }
        } else {
            buff -= 4;
            if (format.conversion_char == 'A') {
                fn_8006D9C0(buff, "INF");
            } else {
                fn_8006D9C0(buff, "inf");
            }
        }
        return buff;
    } else if (*dec.sig.text == 'N') {
        if (*(u8*)&num & 0x80) {
            buff -= 5;
            if (format.conversion_char == 'A') {
                fn_8006D9C0(buff, "-NAN");
            } else {
                fn_8006D9C0(buff, "-nan");
            }
        } else {
            buff -= 4;
            if (format.conversion_char == 'A') {
                fn_8006D9C0(buff, "NAN");
            } else {
                fn_8006D9C0(buff, "nan");
            }
        }
        return buff;
    }

    exp_format.justification_options = right_justification;
    exp_format.sign_options = sign_always;
    exp_format.precision_specified = 0;
    exp_format.alternate_form = 0;
    exp_format.argument_options = 0;
    exp_format.conversion_char = 'd';
    exp_format.field_width = 0;
    exp_format.precision = 1;

    exp = (*(s16*)&ld >> 4) & 0x7FF;
    p = long2str_8006CDA0(exp - 0x3FF, buff, exp_format);

    if (format.conversion_char == 'a') {
        *--p = 'p';
    } else {
        *--p = 'P';
    }

    q = (u8*)&num;
    for (i = format.precision; i >= 1; i--) {
        working_byte = q[i / 2 + 1];
        if (i % 2) {
            hex_digit = working_byte & 0xF;
        } else {
            hex_digit = (working_byte >> 4) & 0xF;
        }

        if (hex_digit < 10) {
            hex_digit += '0';
        } else if (format.conversion_char == 'a') {
            hex_digit += 'a' - 10;
        } else {
            hex_digit += 'A' - 10;
        }
        *--p = hex_digit;
    }

    if (format.precision || format.alternate_form) {
        *--p = '.';
    }
    *--p = '1';

    if (format.conversion_char == 'a') {
        *--p = 'x';
    } else {
        *--p = 'X';
    }
    *--p = '0';

    if (*(s16*)&ld & 0x8000) {
        *--p = '-';
    } else if (format.sign_options == sign_always) {
        *--p = '+';
    } else if (format.sign_options == space_holder) {
        *--p = ' ';
    }

    return p;
}

#pragma pool_strings reset
#pragma readonly_strings reset

#pragma push
#pragma use_lmw_stmw on
char* longlong2str_8006CA8C(s64 num, char* buff, print_format format) {
    int precision;
    u64 unsigned_num, base;
    char* p;
    int n, digits;
    int minus = 0;

    unsigned_num = num;
    p = buff;
    *--p = 0;
    digits = 0;

    if (!num && !format.precision && !(format.alternate_form && format.conversion_char == 'o')) {
        return p;
    }

    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            unsigned_num = -unsigned_num;
            minus = 1;
        }
        break;
    case 'o':
        base = 8;
        format.sign_options = only_minus;
        break;
    case 'u':
        base = 10;
        format.sign_options = only_minus;
        break;
    case 'x':
    case 'X':
        base = 16;
        format.sign_options = only_minus;
        break;
    }

    do {
        n = unsigned_num % base;
        unsigned_num /= base;
        if (n < 10) {
            n += '0';
        } else {
            n -= 10;
            if (format.conversion_char == 'x') {
                n += 'a';
            } else {
                n += 'A';
            }
        }
        *--p = n;
        ++digits;
    } while (unsigned_num != 0);

    if (base == 8 && format.alternate_form && *p != '0') {
        *--p = '0';
        ++digits;
    }

    if (format.justification_options == zero_fill) {
        format.precision = format.field_width;
        if (minus || format.sign_options != only_minus) {
            --format.precision;
        }
        if (base == 16 && format.alternate_form) {
            format.precision -= 2;
        }
    }

    precision = format.precision;
    if (buff - p + precision > CONVERSION_BUFF_SIZE - 3) {
        return NULL;
    }

    while (digits < precision) {
        *--p = '0';
        ++digits;
    }

    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = '0';
    }

    if (minus) {
        *--p = '-';
    } else if (format.sign_options == sign_always) {
        *--p = '+';
    } else if (format.sign_options == space_holder) {
        *--p = ' ';
    }

    return p;
}
#pragma pop

char* long2str_8006CDA0(s32 num, char* buff, print_format format) {
    u8 conversion_char;
    int precision;
    u32 unsigned_num, base;
    char* p;
    int digits;
    int minus = 0;

    unsigned_num = num;
    p = buff;
    *--p = 0;
    digits = 0;

    if (!num && !format.precision && !(format.alternate_form && format.conversion_char == 'o')) {
        return p;
    }

    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            unsigned_num = -unsigned_num;
            minus = 1;
        }
        break;
    case 'o':
        base = 8;
        format.sign_options = only_minus;
        break;
    case 'u':
        base = 10;
        format.sign_options = only_minus;
        break;
    case 'x':
    case 'X':
        base = 16;
        format.sign_options = only_minus;
        break;
    }

    conversion_char = format.conversion_char;
    do {
        int n = unsigned_num % base;
        unsigned_num /= base;
        if (n < 10) {
            n += '0';
        } else {
            n -= 10;
            if (conversion_char == 'x') {
                n += 'a';
            } else {
                n += 'A';
            }
        }
        *--p = n;
        ++digits;
    } while (unsigned_num != 0);

    if (base == 8 && format.alternate_form && *p != '0') {
        *--p = '0';
        ++digits;
    }

    if (format.justification_options == zero_fill) {
        format.precision = format.field_width;
        if (minus || format.sign_options != only_minus) {
            --format.precision;
        }
        if (base == 16 && format.alternate_form) {
            format.precision -= 2;
        }
    }

    precision = format.precision;
    if (buff - p + precision > CONVERSION_BUFF_SIZE - 3) {
        return NULL;
    }

    while (digits < precision) {
        *--p = '0';
        ++digits;
    }

    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = '0';
    }

    if (minus) {
        *--p = '-';
    } else if (format.sign_options == sign_always) {
        *--p = '+';
    } else if (format.sign_options == space_holder) {
        *--p = ' ';
    }

    return p;
}

void fn_8006D4FC(void* table_base, u32 num_members, u32 member_size, int (*compare_members)(const void*, const void*)) {
    u32 l, r, j;
    char* lp;
    char* rp;
    char* ip;
    char* jp;
    char* kp;

    if (num_members < 2) {
        return;
    }

    r = num_members;
    l = (r / 2) + 1;

    lp = table_ptr(l);
    rp = table_ptr(r);

    for (;;) {
        if (l > 1) {
            l--;
            lp -= member_size;
        } else {
            swap(lp, rp, member_size);

            if (--r == 1) {
                return;
            }

            rp -= member_size;
        }

        j = l;
        jp = table_ptr(j);

        while (j * 2 <= r) {
            j *= 2;

            ip = jp;
            jp = table_ptr(j);

            if (j < r) {
                kp = jp + member_size;

                if (compare_members(jp, kp) < 0) {
                    j++;
                    jp = kp;
                }
            }

            if (compare_members(ip, jp) < 0) {
                swap(ip, jp, member_size);
            } else {
                break;
            }
        }
    }
}

int fn_8006D668(void* ctrl, int ch, int action) {
    __InStrCtrl* isc = ctrl;
    char ret;

    switch (action) {
    case 0: /* __GetAChar */
        ret = *isc->NextChar;
        if (ret == '\0') {
            isc->NullCharDetected = 1;
            return -1;
        }
        isc->NextChar++;
        return (u8)ret;
    case 1: /* __UngetAChar */
        if (!isc->NullCharDetected) {
            isc->NextChar--;
        } else {
            isc->NullCharDetected = 0;
        }
        return ch;
    case 2: /* __TestForError */
        return isc->NullCharDetected;
    }
    return 0;
}

/* raise */
int fn_8006D6F8(int sig) {
    __signal_func_ptr signal_func;

    if (sig < 1 || sig > __signal_max) {
        return -1;
    }

    __begin_critical_region(4);
    signal_func = lbl_804B97C0[sig - 1];
    if (signal_func != SIG_IGN) {
        lbl_804B97C0[sig - 1] = SIG_DFL;
    }
    __end_critical_region(4);

    if (signal_func == SIG_IGN || (signal_func == SIG_DFL && sig == 1)) {
        return 0;
    }
    if (signal_func == SIG_DFL) {
        exit(0);
    }
    (*signal_func)(sig);
    return 0;
}

char* strchr(const char* str, int chr) {
    const u8* p = (u8*)str - 1;
    u32 c = chr & 0xFF;
    u32 ch;

    while (ch = *++p) {
        if (ch == c) {
            return (char*)p;
        }
    }
    return c ? NULL : (char*)p;
}

int fn_8006D7E8(const char* str1, const char* str2, u32 n) {
    const u8* p1 = (u8*)str1 - 1;
    const u8* p2 = (u8*)str2 - 1;
    u32 c1, c2;

    n++;
    while (--n) {
        if ((c1 = *++p1) != (c2 = *++p2)) {
            return c1 - c2;
        } else if (!c1) {
            break;
        }
    }
    return 0;
}

int fn_8006D828(const char* str1, const char* str2) {
    u8* left = (u8*)str1;
    u8* right = (u8*)str2;
    u32 align;
    u32 l1;
    u32 r1;
    u32 x;

    l1 = *left;
    r1 = *right;
    if (l1 - r1) {
        return l1 - r1;
    }

    if ((align = ((int)left & 3)) != ((int)right & 3)) {
        goto bytecopy;
    }

    if (align) {
        if (l1 == 0) {
            return 0;
        }
        for (align = 3 - align; align; align--) {
            l1 = *(++left);
            r1 = *(++right);
            if (l1 - r1) {
                return l1 - r1;
            }
            if (l1 == 0) {
                return 0;
            }
        }
        left++;
        right++;
    }

    l1 = *(u32*)left;
    r1 = *(u32*)right;
    x = l1 + 0xFEFEFEFF;
    if (x & 0x80808080) {
        goto adjust;
    }

    while (l1 == r1) {
        left += 4;
        l1 = *(u32*)left;
        right += 4;
        r1 = *(u32*)right;
        x = l1 + 0xFEFEFEFF;
        if (x & 0x80808080) {
            goto adjust;
        }
    }

    if (l1 > r1) {
        return 1;
    }
    return -1;

adjust:
    l1 = *left;
    r1 = *right;
    if (l1 - r1) {
        return l1 - r1;
    }

bytecopy:
    if (l1 == 0) {
        return 0;
    }

    do {
        l1 = *(++left);
        r1 = *(++right);
        if (l1 - r1) {
            return l1 - r1;
        }
        if (l1 == 0) {
            return 0;
        }
    } while (1);
}

char* fn_8006D950(char* dst, const char* src) {
    const u8* p = (u8*)src - 1;
    u8* q = (u8*)dst - 1;

    while (*++q) {
    }
    q--;
    while (*++q = *++p) {
    }
    return dst;
}

char* fn_8006D97C(char* dst, const char* src, u32 n) {
    const u8* p = (const u8*)src - 1;
    u8* q = (u8*)dst - 1;

    n++;
    while (--n) {
        if (!(*++q = *++p)) {
            while (--n) {
                *++q = 0;
            }
            break;
        }
    }
    return dst;
}

char* fn_8006D9C0(char* dst, const char* src) {
    u8* destb;
    u8* fromb;
    u32 w;
    u32 t;
    u32 align;

    fromb = (u8*)src;
    destb = (u8*)dst;

    if ((align = ((int)fromb & 3)) != ((int)destb & 3)) {
        goto bytecopy;
    }

    if (align) {
        if ((*destb = *fromb) == 0) {
            return dst;
        }
        for (align = 3 - align; align; align--) {
            if ((*(++destb) = *(++fromb)) == 0) {
                return dst;
            }
        }
        ++destb;
        ++fromb;
    }

    w = *((u32*)(fromb));
    t = w + 0xFEFEFEFF;
    t &= 0x80808080;
    if (t) {
        goto bytecopy;
    }
    --((u32*)(destb));

    do {
        *(++((u32*)(destb))) = w;
        w = *(++((u32*)(fromb)));
        t = w + 0xFEFEFEFF;
        t &= 0x80808080;
        if (t) {
            goto adjust;
        }
    } while (1);

adjust:
    ++((u32*)(destb));

bytecopy:
    if ((*destb = *fromb) == 0) {
        return dst;
    }
    do {
        if ((*(++destb) = *(++fromb)) == 0) {
            return dst;
        }
    } while (1);
}

u32 strlen(const char* str) {
    u32 len = -1;
    u8* p = (u8*)str - 1;

    do {
        len++;
    } while (*++p);
    return len;
}

s32 fn_8006DA94(const char* str, char** end, int base) {
    u32 uvalue;
    s32 svalue;
    int count, negative, overflow;
    __InStrCtrl isc;

    isc.NextChar = (char*)str;
    isc.NullCharDetected = 0;

    uvalue = fn_8006DC30(base, LONG_MAX, fn_8006D668, &isc, &count, &negative, &overflow);
    if (end) {
        *end = (char*)str + count;
    }
    if (overflow || (!negative && uvalue > LONG_MAX) || (negative && uvalue > -LONG_MIN)) {
        svalue = negative ? -LONG_MIN : LONG_MAX;
        lbl_8053A738 = ERANGE;
    } else {
        svalue = negative ? (s32)-uvalue : (s32)uvalue;
    }
    return svalue;
}

u32 fn_8006DB84(const char* str, char** end, int base) {
    u32 uvalue;
    int count, negative, overflow;
    __InStrCtrl isc;

    isc.NextChar = (char*)str;
    isc.NullCharDetected = 0;

    uvalue = fn_8006DC30(base, LONG_MAX, fn_8006D668, &isc, &count, &negative, &overflow);
    if (end) {
        *end = (char*)str + count;
    }
    if (overflow) {
        uvalue = 0xFFFFFFFF;
        lbl_8053A738 = ERANGE;
    } else if (negative) {
        uvalue = -uvalue;
    }
    return uvalue;
}

u32 fn_8006DC30(int base, int max_width, int (*readProc)(void*, int, int), void* readProcArg, int* chars_scanned,
                int* negative, int* overflow) {
    int scan_state = start;
    int count = 0;
    int spaces = 0;
    u32 value = 0;
    u32 value_max = 0;
    int c;

    *negative = *overflow = 0;

    if (base < 0 || base == 1 || base > 36 || max_width < 1) {
        scan_state = failure;
    } else {
        c = fetch();
    }

    if (base != 0) {
        value_max = 0xFFFFFFFF / base;
    }

    while (count <= max_width && c != -1 && !final_state(scan_state)) {
        switch (scan_state) {
        case start:
            if (isspace(c)) {
                c = fetch();
                count--;
                spaces++;
                break;
            }
            if (c == '+') {
                c = fetch();
            } else if (c == '-') {
                c = fetch();
                *negative = 1;
            }
            scan_state = check_for_zero;
            break;

        case check_for_zero:
            if (base == 0 || base == 16) {
                if (c == '0') {
                    scan_state = leading_zero;
                    c = fetch();
                    break;
                }
            }
            scan_state = need_digit;
            break;

        case leading_zero:
            if (c == 'X' || c == 'x') {
                base = 16;
                scan_state = need_digit;
                c = fetch();
                break;
            }
            if (base == 0) {
                base = 8;
            }
            scan_state = digit_loop;
            break;

        case need_digit:
        case digit_loop:
            if (base == 0) {
                base = 10;
            }
            if (!value_max) {
                value_max = 0xFFFFFFFF / base;
            }

            if (isdigit(c)) {
                if ((c -= '0') >= base) {
                    if (scan_state == digit_loop) {
                        scan_state = finished;
                    } else {
                        scan_state = failure;
                    }
                    c += '0';
                    break;
                }
            } else if (!isalpha(c) || toupper(c) - 'A' + 10 >= base) {
                if (scan_state == digit_loop) {
                    scan_state = finished;
                } else {
                    scan_state = failure;
                }
                break;
            } else {
                c = toupper(c) - 'A' + 10;
            }

            if (value > value_max) {
                *overflow = 1;
            }
            value *= base;
            if (c > 0xFFFFFFFF - value) {
                *overflow = 1;
            }
            value += c;
            scan_state = digit_loop;
            c = fetch();
            break;
        }
    }

    if (!success(scan_state)) {
        value = 0;
        *chars_scanned = 0;
    } else {
        *chars_scanned = count - 1 + spaces;
    }

    unget(c);
    return value;
}

int fwide(FILE* file, int mode) {
    int orientation;
    int result;

    if (file == NULL || file->file_mode.file_kind == 0) {
        return 0;
    }

    orientation = file->file_mode.file_orientation;
    switch (orientation) {
    case 0: /* __unoriented */
        if (mode > 0) {
            file->file_mode.file_orientation = 2;
        } else if (mode < 0) {
            file->file_mode.file_orientation = 1;
        }
        result = mode;
        break;
    case 2: /* __wide_oriented */
        result = 1;
        break;
    case 1: /* __char_oriented */
        result = -1;
        break;
    }
    return result;
}

static inline f64 fabs(f64 x) {
    return __fabs(x);
}

extern f64 fn_800705C0(f64 x); /* sqrt */

/* e_asin.c */
static const f64 one = 1.00000000000000000000e+00;
static const f64 huge = 1.000e+300;
static const f64 pio2_hi = 1.57079632679489655800e+00;
static const f64 pio2_lo = 6.12323399573676603587e-17;
static const f64 pio4_hi = 7.85398163397448278999e-01;
static const f64 pS0 = 1.66666666666666657415e-01;
static const f64 pS1 = -3.25565818622400915405e-01;
static const f64 pS2 = 2.01212532134862925881e-01;
static const f64 pS3 = -4.00555345006794114027e-02;
static const f64 pS4 = 7.91534994289814532176e-04;
static const f64 pS5 = 3.47933107596021167570e-05;
static const f64 qS1 = -2.40339491173441421878e+00;
static const f64 qS2 = 2.02094576023350569471e+00;
static const f64 qS3 = -6.88283971605453293030e-01;
static const f64 qS4 = 7.70381505559019352791e-02;

/* e_atan2.c */
static const f64 tiny = 1.0e-300;
static const f64 zero = 0.0;
static const f64 pi_o_4 = 7.8539816339744827900E-01;
static const f64 pi_o_2 = 1.5707963267948965580E+00;
static const f64 pi = 3.1415926535897931160E+00;
static const f64 pi_lo = 1.2246467991473531772E-16;

extern f64 fn_8006F950(f64 x); /* atan */

/* e_rem_pio2.c */
extern const s32 lbl_8045DE58[66]; /* two_over_pi */
extern const s32 lbl_8045DF60[32]; /* npio2_hw */

static const f64 half = 5.00000000000000000000e-01;
static const f64 two24 = 1.67772160000000000000e+07;
static const f64 invpio2 = 6.36619772367581382433e-01; /* 53 bits of 2/pi */
static const f64 pio2_1 = 1.57079632673412561417e+00;  /* first 33 bits of pi/2 */
static const f64 pio2_1t = 6.07710050650619224932e-11; /* pi/2 - pio2_1 */
static const f64 pio2_2 = 6.07710050630396597660e-11;  /* second 33 bits of pi/2 */
static const f64 pio2_2t = 2.02226624879595063154e-21; /* pi/2 - (pio2_1 + pio2_2) */
static const f64 pio2_3 = 2.02226624871116645580e-21;  /* third 33 bits of pi/2 */
static const f64 pio2_3t = 8.47842766036889956997e-32; /* pi/2 - (pio2_1 + pio2_2 + pio2_3) */

/* __kernel_rem_pio2 */
s32 fn_8006EA5C(f64* x, f64* y, s32 e0, s32 nx, s32 prec, const s32* ipio2);

/* __write_console */
s32 fn_8006E030(__file_handle handle, u8* buffer, u32* count, void* ref_con) {
    if ((fn_8003F938() & OS_CONSOLE_DEVELOPMENT) == 0) {
        if (__init_uart_console() != 0) {
            return 1;
        }
        if (fn_800739A8(buffer, *count) != 0) {
            *count = 0;
            return 1;
        }
    }
    fn_80066280((u32)handle, buffer, count, ref_con);
    return 0;
}

#pragma auto_inline off
f64 fn_8006E100(f64 x) {
    f64 t, w, p, q, c, r, s;
    s32 hx, ix;

    hx = *(s32*)&x;
    ix = hx & 0x7fffffff;
    if (ix >= 0x3ff00000) { /* |x| >= 1 */
        if (((ix - 0x3ff00000) | *(1 + (s32*)&x)) == 0) {
            return x * pio2_hi + x * pio2_lo; /* asin(1) = +-pi/2 */
        }
        return lbl_80539D38[0];
    } else if (ix < 0x3fe00000) { /* |x| < 0.5 */
        if (ix < 0x3e400000) {    /* |x| < 2^-27 */
            if (huge + x > one) {
                return x;
            }
        } else {
            t = x * x;
        }
        p = t * (pS0 + t * (pS1 + t * (pS2 + t * (pS3 + t * (pS4 + t * pS5)))));
        q = one + t * (qS1 + t * (qS2 + t * (qS3 + t * qS4)));
        w = p / q;
        return x + x * w;
    }
    /* 1 > |x| >= 0.5 */
    w = one - fabs(x);
    t = w * 0.5;
    p = t * (pS0 + t * (pS1 + t * (pS2 + t * (pS3 + t * (pS4 + t * pS5)))));
    q = one + t * (qS1 + t * (qS2 + t * (qS3 + t * qS4)));
    s = fn_800705C0(t);
    if (ix >= 0x3fef3333) { /* |x| > 0.975 */
        w = p / q;
        t = pio2_hi - (2.0 * (s + s * w) - pio2_lo);
    } else {
        w = s;
        *(1 + (s32*)&w) = 0;
        c = (t - w * w) / (s + w);
        r = p / q;
        p = 2.0 * s * r - (pio2_lo - 2.0 * c);
        q = pio4_hi - 2.0 * w;
        t = pio4_hi - (p - q);
    }
    if (hx > 0) {
        return t;
    } else {
        return -t;
    }
}

#pragma auto_inline off
f64 fn_8006E338(f64 y, f64 x) {
    f64 z;
    s32 k, m, hx, hy, ix, iy;
    u32 lx, ly;

    hx = *(s32*)&x;
    ix = hx & 0x7fffffff;
    lx = *(1 + (s32*)&x);
    hy = *(s32*)&y;
    iy = hy & 0x7fffffff;
    ly = *(1 + (s32*)&y);
    if (((ix | ((lx | -lx) >> 31)) > 0x7ff00000) || ((iy | ((ly | -ly) >> 31)) > 0x7ff00000)) {
        return x + y; /* x or y is NaN */
    }
    if (((hx - 0x3ff00000) | lx) == 0) {
        return fn_8006F950(y); /* x = 1.0 */
    }
    m = ((hy >> 31) & 1) | ((hx >> 30) & 2); /* 2 * sign(x) + sign(y) */

    /* when y = 0 */
    if ((iy | ly) == 0) {
        switch (m) {
            case 0:
            case 1:
                return y; /* atan(+-0, +anything) = +-0 */
            case 2:
                return pi + tiny; /* atan(+0, -anything) = pi */
            case 3:
                return -pi - tiny; /* atan(-0, -anything) = -pi */
        }
    }
    /* when x = 0 */
    if ((ix | lx) == 0) {
        return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;
    }

    /* when x is INF */
    if (ix == 0x7ff00000) {
        if (iy == 0x7ff00000) {
            switch (m) {
                case 0:
                    return pi_o_4 + tiny; /* atan(+INF, +INF) */
                case 1:
                    return -pi_o_4 - tiny; /* atan(-INF, +INF) */
                case 2:
                    return 3.0 * pi_o_4 + tiny; /* atan(+INF, -INF) */
                case 3:
                    return -3.0 * pi_o_4 - tiny; /* atan(-INF, -INF) */
            }
        } else {
            switch (m) {
                case 0:
                    return zero; /* atan(+..., +INF) */
                case 1:
                    return -zero; /* atan(-..., +INF) */
                case 2:
                    return pi + tiny; /* atan(+..., -INF) */
                case 3:
                    return -pi - tiny; /* atan(-..., -INF) */
            }
        }
    }
    /* when y is INF */
    if (iy == 0x7ff00000) {
        return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;
    }

    /* compute y / x */
    k = (iy - ix) >> 20;
    if (k > 60) {
        z = pi_o_2 + 0.5 * pi_lo; /* |y / x| > 2^60 */
    } else if (hx < 0 && k < -60) {
        z = 0.0; /* |y| / x < -2^60 */
    } else {
        z = fn_8006F950(fabs(y / x)); /* safe to do y / x */
    }
    switch (m) {
        case 0:
            return z; /* atan(+, +) */
        case 1:
            *(s32*)&z ^= 0x80000000;
            return z; /* atan(-, +) */
        case 2:
            return pi - (z - pi_lo); /* atan(+, -) */
        default:
            return (z - pi_lo) - pi; /* atan(-, -) */
    }
}

s32 fn_8006E5C8(f64 x, f64* y) {
    f64 z, w, t, r, fn;
    f64 tx[3];
    s32 e0, i, j, nx, n, ix, hx;

    hx = *(s32*)&x;
    ix = hx & 0x7fffffff;
    if (ix <= 0x3fe921fb) { /* |x| <= pi/4, no reduction needed */
        y[0] = x;
        y[1] = 0;
        return 0;
    }
    if (ix < 0x4002d97c) { /* |x| < 3pi/4, n = +-1 */
        if (hx > 0) {
            z = x - pio2_1;
            if (ix != 0x3ff921fb) { /* 33 + 53 bits of pi are enough */
                y[0] = z - pio2_1t;
                y[1] = (z - y[0]) - pio2_1t;
            } else { /* near pi/2, use 33 + 33 + 53 bits of pi */
                z -= pio2_2;
                y[0] = z - pio2_2t;
                y[1] = (z - y[0]) - pio2_2t;
            }
            return 1;
        } else {
            z = x + pio2_1;
            if (ix != 0x3ff921fb) {
                y[0] = z + pio2_1t;
                y[1] = (z - y[0]) + pio2_1t;
            } else {
                z += pio2_2;
                y[0] = z + pio2_2t;
                y[1] = (z - y[0]) + pio2_2t;
            }
            return -1;
        }
    }
    if (ix <= 0x413921fb) { /* |x| <= 2^19 * (pi/2), medium size */
        t = fabs(x);
        n = (s32)(t * invpio2 + half);
        fn = (f64)n;
        r = t - fn * pio2_1;
        w = fn * pio2_1t; /* 1st round, good to 85 bits */
        if (n < 32 && ix != lbl_8045DF60[n - 1]) {
            y[0] = r - w;
        } else {
            j = ix >> 20;
            y[0] = r - w;
            i = j - ((*(s32*)&y[0] >> 20) & 0x7ff);
            if (i > 16) { /* 2nd round, good to 118 bits */
                t = r;
                w = fn * pio2_2;
                r = t - w;
                w = fn * pio2_2t - ((t - r) - w);
                y[0] = r - w;
                i = j - ((*(s32*)&y[0] >> 20) & 0x7ff);
                if (i > 49) { /* 3rd round, 151 bits */
                    t = r;
                    w = fn * pio2_3;
                    r = t - w;
                    w = fn * pio2_3t - ((t - r) - w);
                    y[0] = r - w;
                }
            }
        }
        y[1] = (r - y[0]) - w;
        if (hx < 0) {
            y[0] = -y[0];
            y[1] = -y[1];
            return -n;
        } else {
            return n;
        }
    }
    /* all other (large) arguments */
    if (ix >= 0x7ff00000) { /* x is inf or NaN */
        y[0] = y[1] = x - x;
        return 0;
    }
    /* set z = scalbn(|x|, ilogb(x) - 23) */
    *(1 + (s32*)&z) = *(1 + (s32*)&x);
    e0 = (ix >> 20) - 1046;
    *(s32*)&z = ix - (e0 << 20);
    for (i = 0; i < 2; i++) {
        tx[i] = (f64)((s32)z);
        z = (z - tx[i]) * two24;
    }
    tx[2] = z;
    nx = 3;
    while (tx[nx - 1] == zero) {
        nx--; /* skip zero terms */
    }
    n = fn_8006EA5C(tx, y, e0, nx, 2, lbl_8045DE58);
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -n;
    }
    return n;
}

#pragma auto_inline reset

#pragma auto_inline reset

/* the math functions were separate files: their callers don't inline them */
#pragma auto_inline off
/* __kernel_cos */
f64 fn_8006E968(f64 x, f64 y) {
    f64 a, hz, z, r, qx;
    s32 ix;

    ix = *(s32*)&x & 0x7fffffff;
    if (ix < 0x3e400000) {
        if ((s32)x == 0) {
            return lbl_8053B568;
        }
    }
    z = x * x;
    r = z * (lbl_8053B570 + z * (lbl_8053B578 + z * (lbl_8053B580 + z * (lbl_8053B588 + z * (lbl_8053B590 + lbl_8053B598 * z)))));
    if (ix < 0x3fd33333) {
        return lbl_8053B568 - (lbl_8053B5A0 * z - (z * r - x * y));
    } else {
        if (ix > 0x3fe90000) {
            qx = lbl_8053B5A8;
        } else {
            *(s32*)&qx = ix - 0x00200000;
            *(1 + (s32*)&qx) = 0;
        }
        hz = lbl_8053B5A0 * z - qx;
        a = lbl_8053B568 - qx;
        return a - (hz - (z * r - x * y));
    }
}

/* __kernel_sin */
f64 fn_8006F8B0(f64 x, f64 y, s32 iy) {
    f64 z, r, v;
    s32 ix;

    ix = *(s32*)&x & 0x7fffffff;
    if (ix < 0x3e400000) {
        if ((s32)x == 0) {
            return x;
        }
    }
    z = x * x;
    v = z * x;
    r = lbl_8053B5F0 + z * (lbl_8053B5F8 + z * (lbl_8053B600 + z * (lbl_8053B608 + lbl_8053B610 * z)));
    if (iy == 0) {
        return x + v * (lbl_8053B618 + z * r);
    } else {
        return x - ((z * (lbl_8053B620 * y - v * r) - y) - lbl_8053B618 * v);
    }
}

static const f64 atanhi[] = {
    4.63647609000806093515e-01, /* atan(0.5)hi */
    7.85398163397448278999e-01, /* atan(1.0)hi */
    9.82793723247329054082e-01, /* atan(1.5)hi */
    1.57079632679489655800e+00, /* atan(inf)hi */
};

static const f64 atanlo[] = {
    2.26987774529616870924e-17, /* atan(0.5)lo */
    3.06161699786838301793e-17, /* atan(1.0)lo */
    1.39033110312309984516e-17, /* atan(1.5)lo */
    6.12323399573676603587e-17, /* atan(inf)lo */
};

static const f64 aT[] = {
    3.33333333333329318027e-01,  -1.99999999998764832476e-01, 1.42857142725034663711e-01,
    -1.11111104054623557880e-01, 9.09088713343650656196e-02,  -7.69187620504482999495e-02,
    6.66107313738753120669e-02,  -5.83357013379057348645e-02, 4.97687799461593236017e-02,
    -3.65315727442169155270e-02, 1.62858201153657823623e-02,
};

/* atan */
f64 fn_8006F950(f64 x) {
    f64 w, s1, s2, z;
    s32 ix, hx, id;

    hx = *(s32*)&x;
    ix = hx & 0x7fffffff;
    if (ix >= 0x44100000) { /* |x| >= 2^66 */
        if (ix > 0x7ff00000 || (ix == 0x7ff00000 && *(1 + (s32*)&x) != 0)) {
            return x + x; /* NaN */
        }
        if (hx > 0) {
            return atanhi[3] + atanlo[3];
        } else {
            return -atanhi[3] - atanlo[3];
        }
    }
    if (ix < 0x3fdc0000) {     /* |x| < 0.4375 */
        if (ix < 0x3e200000) { /* |x| < 2^-29 */
            if (1.0e300 + x > 1.0) {
                return x;
            }
        }
        id = -1;
    } else {
        x = fabs(x);
        if (ix < 0x3ff30000) {     /* |x| < 1.1875 */
            if (ix < 0x3fe60000) { /* 7/16 <= |x| < 11/16 */
                id = 0;
                x = (2.0 * x - 1.0) / (2.0 + x);
            } else { /* 11/16 <= |x| < 19/16 */
                id = 1;
                x = (x - 1.0) / (x + 1.0);
            }
        } else {
            if (ix < 0x40038000) { /* |x| < 2.4375 */
                id = 2;
                x = (x - 1.5) / (1.0 + 1.5 * x);
            } else { /* 2.4375 <= |x| < 2^66 */
                id = 3;
                x = -1.0 / x;
            }
        }
    }
    z = x * x;
    w = z * z;
    /* the sum of aT[i] * z^(i + 1), split into odd and even terms */
    s1 = z * (aT[0] + w * (aT[2] + w * (aT[4] + w * (aT[6] + w * (aT[8] + w * aT[10])))));
    s2 = w * (aT[1] + w * (aT[3] + w * (aT[5] + w * (aT[7] + w * aT[9]))));
    if (id < 0) {
        return x - x * (s1 + s2);
    } else {
        z = atanhi[id] - ((x * (s1 + s2) - atanlo[id]) - x);
        return (hx < 0) ? -z : z;
    }
}

extern const f64 lbl_8053B650; /* 1e300 */
extern const f64 lbl_8053B658; /* 0.0 */
f64 fn_8006FB68(f64 x) {
    s32 i0, i1, j0;
    u32 i, j;

    i0 = *(s32*)&x;
    i1 = *(1 + (s32*)&x);
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
    if (j0 < 20) {
        if (j0 < 0) {
            if (lbl_8053B650 + x > lbl_8053B658) {
                if (i0 < 0) {
                    i0 = 0x80000000;
                    i1 = 0;
                } else if ((i0 | i1) != 0) {
                    i0 = 0x3ff00000;
                    i1 = 0;
                }
            }
        } else {
            i = 0x000fffff >> j0;
            if (((i0 & i) | i1) == 0) {
                return x;
            }
            if (lbl_8053B650 + x > lbl_8053B658) {
                if (i0 > 0) {
                    i0 += 0x00100000 >> j0;
                }
                i0 &= ~i;
                i1 = 0;
            }
        }
    } else if (j0 > 51) {
        if (j0 == 0x400) {
            return x + x;
        } else {
            return x;
        }
    } else {
        i = (u32)0xffffffff >> (j0 - 20);
        if ((i1 & i) == 0) {
            return x;
        }
        if (lbl_8053B650 + x > lbl_8053B658) {
            if (i0 > 0) {
                if (j0 == 20) {
                    i0 += 1;
                } else {
                    j = i1 + (1 << (52 - j0));
                    if (j < (u32)i1) {
                        i0 += 1;
                    }
                    i1 = j;
                }
            }
            i1 &= ~i;
        }
    }
    *(s32*)&x = i0;
    *(1 + (s32*)&x) = i1;
    return x;
}

/* copysign */
f64 fn_8006FCAC(f64 x, f64 y) {
    *(s32*)&x = (*(s32*)&x & 0x7fffffff) | (*(s32*)&y & 0x80000000);
    return x;
}

/* cos */
f64 fn_8006FCD4(f64 x) {
    f64 y[2];
    s32 n, ix;

    ix = *(s32*)&x;
    ix &= 0x7fffffff;
    if (ix <= 0x3fe921fb) {
        return fn_8006E968(x, lbl_8053B660);
    } else if (ix >= 0x7ff00000) {
        return x - x;
    } else {
        n = fn_8006E5C8(x, y);
        switch (n & 3) {
            case 0:
                return fn_8006E968(y[0], y[1]);
            case 1:
                return -fn_8006F8B0(y[0], y[1], 1);
            case 2:
                return -fn_8006E968(y[0], y[1]);
            default:
                return fn_8006F8B0(y[0], y[1], 1);
        }
    }
}

extern const f64 lbl_8053B668; /* 1e300 */
extern const f64 lbl_8053B670; /* 0.0 */
f64 fn_8006FDA8(f64 x) {
    s32 i0, i1, j0;
    u32 i, j;

    i0 = *(s32*)&x;
    i1 = *(1 + (s32*)&x);
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
    if (j0 < 20) {
        if (j0 < 0) {
            if (lbl_8053B668 + x > lbl_8053B670) {
                if (i0 >= 0) {
                    i0 = i1 = 0;
                } else if (((i0 & 0x7fffffff) | i1) != 0) {
                    i0 = 0xbff00000;
                    i1 = 0;
                }
            }
        } else {
            i = 0x000fffff >> j0;
            if (((i0 & i) | i1) == 0) {
                return x;
            }
            if (lbl_8053B668 + x > lbl_8053B670) {
                if (i0 < 0) {
                    i0 += 0x00100000 >> j0;
                }
                i0 &= ~i;
                i1 = 0;
            }
        }
    } else if (j0 > 51) {
        if (j0 == 0x400) {
            return x + x;
        } else {
            return x;
        }
    } else {
        i = (u32)0xffffffff >> (j0 - 20);
        if ((i1 & i) == 0) {
            return x;
        }
        if (lbl_8053B668 + x > lbl_8053B670) {
            if (i0 < 0) {
                if (j0 == 20) {
                    i0 += 1;
                } else {
                    j = i1 + (1 << (52 - j0));
                    if (j < (u32)i1) {
                        i0 += 1;
                    }
                    i1 = j;
                }
            }
            i1 &= ~i;
        }
    }
    *(s32*)&x = i0;
    *(1 + (s32*)&x) = i1;
    return x;
}

#pragma auto_inline reset

extern const f64 lbl_8053B678; /* 2^54 */
extern const f64 lbl_8053B680; /* 0.0 */
extern const f64 lbl_8053B688; /* 2^54 */
extern const f64 lbl_8053B690; /* 1e-300 */
extern const f64 lbl_8053B698; /* 1e300 */
extern const f64 lbl_8053B6A0; /* 2^-54 */

/* frexp */
f64 fn_8006FEF0(f64 x, s32* eptr) {
    s32 hx, ix, lx;

    hx = *(s32*)&x;
    ix = 0x7fffffff & hx;
    lx = *(1 + (s32*)&x);
    *eptr = 0;
    if (ix >= 0x7ff00000 || ((ix | lx) == 0)) {
        return x;
    }
    if (ix < 0x00100000) {
        x *= lbl_8053B678;
        hx = *(s32*)&x;
        ix = hx & 0x7fffffff;
        *eptr = -54;
    }
    *eptr += (ix >> 20) - 1022;
    hx = (hx & 0x800fffff) | 0x3fe00000;
    *(s32*)&x = hx;
    return x;
}

f64 fn_8006FF7C(f64 x, s32 n) {
    s32 k, hx, lx;

    if (!isfinite(x) || lbl_8053B680 == x) {
        return x;
    }
    hx = *(s32*)&x;
    lx = *(1 + (s32*)&x);
    k = (hx & 0x7ff00000) >> 20;
    if (k == 0) {
        if ((lx | (hx & 0x7fffffff)) == 0) {
            return x;
        }
        x *= lbl_8053B688;
        hx = *(s32*)&x;
        k = ((hx & 0x7ff00000) >> 20) - 54;
        if (n < -50000) {
            return lbl_8053B690 * x;
        }
    }
    if (k == 0x7ff) {
        return x + x;
    }
    k = k + n;
    if (k > 0x7fe) {
        return lbl_8053B698 * fn_8006FCAC(lbl_8053B698, x);
    }
    if (k > 0) {
        *(s32*)&x = (hx & 0x800fffff) | (k << 20);
        return x;
    }
    if (k <= -54) {
        if (n > 50000) {
            return lbl_8053B698 * fn_8006FCAC(lbl_8053B698, x);
        } else {
            return lbl_8053B690 * fn_8006FCAC(lbl_8053B690, x);
        }
    }
    k += 54;
    *(s32*)&x = (hx & 0x800fffff) | (k << 20);
    return lbl_8053B6A0 * x;
}

f64 fn_80070140(f64 x, f64* iptr) {
    s32 i0, i1, j0;
    u32 i;

    i0 = *(s32*)&x;
    i1 = *(1 + (s32*)&x);
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
    if (j0 < 20) {
        if (j0 < 0) {
            *(s32*)iptr = i0 & 0x80000000;
            *(1 + (s32*)iptr) = 0;
            return x;
        } else {
            i = 0x000fffff >> j0;
            if (((i0 & i) | i1) == 0) {
                *iptr = x;
                *(s32*)&x &= 0x80000000;
                *(1 + (s32*)&x) = 0;
                return x;
            } else {
                *(s32*)iptr = i0 & ~i;
                *(1 + (s32*)iptr) = 0;
                return x - *iptr;
            }
        }
    } else if (j0 > 51) {
        *iptr = x;
        *(s32*)&x &= 0x80000000;
        *(1 + (s32*)&x) = 0;
        return x;
    } else {
        i = (u32)0xffffffff >> (j0 - 20);
        if ((i1 & i) == 0) {
            *iptr = x;
            *(s32*)&x &= 0x80000000;
            *(1 + (s32*)&x) = 0;
            return x;
        } else {
            *(s32*)iptr = i0;
            *(1 + (s32*)iptr) = i1 & ~i;
            return x - *iptr;
        }
    }
}

#pragma use_lmw_stmw reset

#pragma auto_inline off
f64 fn_8007023C(f64 x) {
    f64 y[2];
    s32 n, ix;

    ix = *(s32*)&x;
    ix &= 0x7fffffff;
    if (ix <= 0x3fe921fb) {
        return fn_8006F8B0(x, lbl_8053B6A8, 0);
    } else if (ix >= 0x7ff00000) {
        return x - x;
    } else {
        n = fn_8006E5C8(x, y);
        switch (n & 3) {
            case 0:
                return fn_8006F8B0(y[0], y[1], 1);
            case 1:
                return fn_8006E968(y[0], y[1]);
            case 2:
                return -fn_8006F8B0(y[0], y[1], 1);
            default:
                return -fn_8006E968(y[0], y[1]);
        }
    }
}

f64 fn_8006E100(f64 x); /* __ieee754_asin */
/* asin */
f64 fn_80070314(f64 x) {
    return fn_8006E100(x);
}

f64 fn_8006E338(f64 y, f64 x); /* __ieee754_atan2 */
/* atan2 */
f64 fn_80070334(f64 y, f64 x) {
    return fn_8006E338(y, x);
}

f64 fn_80070354(f64 x) {
    static const f64 one = 1.0, tiny = 1.0e-300;
    f64 z;
    s32 sign = (s32)0x80000000;
    u32 r, t1, s1, ix1, q1;
    s32 ix0, s0, q, m, t, i;

    ix0 = *(s32*)&x;
    ix1 = *(1 + (s32*)&x);

    /* take care of Inf and NaN */
    if ((ix0 & 0x7ff00000) == 0x7ff00000) {
        lbl_8053A738 = EDOM;
        return x * x + x;
    }

    /* take care of zero and negative values */
    if (ix0 <= 0) {
        if (((ix0 & (~sign)) | ix1) == 0) {
            return x;
        } else if (ix0 < 0) {
            lbl_8053A738 = EDOM;
            return lbl_80539D38[0];
        }
    }

    /* normalize x */
    m = (ix0 >> 20);
    if (m == 0) {
        while (ix0 == 0) {
            m -= 21;
            ix0 |= (ix1 >> 11);
            ix1 <<= 21;
        }
        for (i = 0; (ix0 & 0x00100000) == 0; i++) {
            ix0 <<= 1;
        }
        m -= i - 1;
        ix0 |= (ix1 >> (32 - i));
        ix1 <<= i;
    }
    m -= 1023;
    ix0 = (ix0 & 0x000fffff) | 0x00100000;
    if (m & 1) {
        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
    }
    m >>= 1;

    /* generate sqrt(x) bit by bit */
    ix0 += ix0 + ((ix1 & sign) >> 31);
    ix1 += ix1;
    q = q1 = s0 = s1 = 0;
    r = 0x00200000;

    while (r != 0) {
        t = s0 + r;
        if (t <= ix0) {
            s0 = t + r;
            ix0 -= t;
            q += r;
        }
        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
        r >>= 1;
    }

    r = sign;
    while (r != 0) {
        t1 = s1 + r;
        t = s0;
        if ((t < ix0) || ((t == ix0) && (t1 <= ix1))) {
            s1 = t1 + r;
            if (((t1 & sign) == sign) && (s1 & sign) == 0) {
                s0 += 1;
            }
            ix0 -= t;
            if (ix1 < t1) {
                ix0 -= 1;
            }
            ix1 -= t1;
            q1 += r;
        }
        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
        r >>= 1;
    }

    /* use floating add to find out rounding direction */
    if ((ix0 | ix1) != 0) {
        z = one - tiny;
        if (z >= one) {
            z = one + tiny;
            if (q1 == (u32)0xffffffff) {
                q1 = 0;
                q += 1;
            } else if (z > one) {
                if (q1 == (u32)0xfffffffe) {
                    q += 1;
                }
                q1 += 2;
            } else {
                q1 += (q1 & 1);
            }
        }
    }
    ix0 = (q >> 1) + 0x3fe00000;
    ix1 = q1 >> 1;
    if ((q & 1) == 1) {
        ix1 |= sign;
    }
    ix0 += (m << 20);
    *(s32*)&z = ix0;
    *(1 + (s32*)&z) = ix1;
    return z;
}

#pragma auto_inline reset

/* debugger EXI driver */
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern BOOL fn_80070AF0(u32* status);
extern BOOL fn_80070C78(u32 addr, void* buffer, s32 count);
extern BOOL fn_80070D54(u32* mail);
extern u32 lbl_8053A750;
extern s32 lbl_8053A754;
extern u8 lbl_8053A75C;
extern void (*lbl_8053A748)(s32 param);                         /* MTRCallback */
extern void (*lbl_8053A74C)(s16 interrupt, OSContext* context); /* DBGCallback */
extern u8* volatile lbl_8053A758;                               /* pEXIInputFlag */
extern u32 __OSMaskInterrupts(u32 mask);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern void (*__OSSetInterruptHandler(s16 interrupt, void (*handler)(s16, OSContext*)))(s16, OSContext*);
void fn_80070A74(s16 interrupt, OSContext* context);
void fn_80070AB4(void);

volatile u32 __EXIRegs[16] : 0xCC006800;

extern BOOL fn_80070E00(void* buffer, s32 bytecounter, u32 write); /* DBGEXIImm */

static inline BOOL DBGEXISelect(u32 v) {
    u32 regs = __EXIRegs[10];
    regs &= 0x405;
    regs |= 0x80 | (v << 4);
    __EXIRegs[10] = regs;
    return TRUE;
}

static inline BOOL DBGEXIDeselect(void) {
    __EXIRegs[10] &= 0x405;
    return TRUE;
}

static inline BOOL DBGEXISync(void) {
    while (__EXIRegs[13] & 1) {
    }
    return TRUE;
}

/* GD (display list) library */
typedef struct GDLObj {
    /* 0x0 */ u8* start;
    /* 0x4 */ u32 length;
    /* 0x8 */ u8* ptr;
    /* 0xC */ u8* top;
} GDLObj; // size 0x10

extern GDLObj* lbl_8053A760; /* __GDCurrentDL */
extern void DCFlushRange(void* addr, u32 length);

static inline void __GDWrite(u8 data) {
    *lbl_8053A760->ptr++ = data;
}

void fn_800711D4(void); /* GDOverflowed */

static inline void GDOverflowCheck(u32 size) {
    if (lbl_8053A760->ptr + size > lbl_8053A760->top) {
        fn_800711D4();
    }
}

static inline void GDWrite_u8(u8 data) {
    GDOverflowCheck(1);
    __GDWrite(data);
}

static inline void GDWrite_u32(u32 data) {
    GDOverflowCheck(4);
    __GDWrite((data >> 24) & 0xFF);
    __GDWrite((data >> 16) & 0xFF);
    __GDWrite((data >> 8) & 0xFF);
    __GDWrite(data & 0xFF);
}

static inline void GDWriteCPCmd(u8 addr, u32 val) {
    GDWrite_u8(0x08); /* CP_LOADREG */
    GDWrite_u8(addr);
    GDWrite_u32(val);
}

/* SI (serial interface) driver */
typedef struct SIControl {
    /* 0x00 */ s32 chan;
    /* 0x04 */ u32 poll;
    /* 0x08 */ u32 inputBytes;
    /* 0x0C */ void* input;
    /* 0x10 */ void (*callback)(s32 chan, u32 sr, OSContext* context);
} SIControl;

/* SI communication control / status register */
typedef union SIComm {
    u32 val;
    struct {
        u32 tcint : 1;
        u32 tcintmsk : 1;
        u32 comerr : 1;
        u32 rdstint : 1;
        u32 rdstintmsk : 1;
        u32 pad0 : 4;
        u32 outlngth : 7;
        u32 pad1 : 1;
        u32 inlngth : 7;
        u32 pad2 : 5;
        u32 channel : 2;
        u32 tstart : 1;
    } f;
} SIComm;

typedef struct SIPacket {
    /* 0x00 */ s32 chan;
    /* 0x04 */ void* output;
    /* 0x08 */ u32 outputBytes;
    /* 0x0C */ void* input;
    /* 0x10 */ u32 inputBytes;
    /* 0x14 */ void (*callback)(s32 chan, u32 sr, OSContext* context);
    /* 0x18 */ s64 fire;
} SIPacket;

extern SIControl Si_80498424;
extern SIPacket Packet_804B9898[4];
extern u32 Type_80498438[4];
extern s64 TypeTime_804B99B8[4];
extern s64 lbl_804B99D8[4]; /* XferTime */
s64 __OSGetSystemTime(void);
extern const char* __SIVersion;
void SIInterruptHandler(s16 interrupt, OSContext* context);
BOOL SITransfer(s32 chan, void* output, u32 outputBytes, void* input, u32 inputBytes,
                void (*callback)(s32 chan, u32 sr, OSContext* context), s64 delay);
void GetTypeCallback(s32 chan, u32 error, OSContext* context);

typedef void (*SIPollingHandler)(s16 interrupt, OSContext* context);
extern SIPollingHandler lbl_804B9A38[4]; /* RDSTHandler */

#define SI_ERROR_NO_RESPONSE 0x08
#define SI_ERROR_UNKNOWN 0x40
#define SI_ERROR_BUSY 0x80

#define SI_TYPE_MASK 0x18000000
#define SI_TYPE_N64 0x00000000
#define SI_TYPE_GC 0x08000000

#define SI_N64_CONTROLLER 0x05000000
#define SI_N64_MIC 0x00010000
#define SI_N64_KEYBOARD 0x00020000
#define SI_N64_MOUSE 0x02000000
#define SI_GBA 0x00040000

#define SI_GC_WIRELESS 0x80000000
#define SI_GC_STANDARD 0x01000000
#define SI_WIRELESS_IR 0x04000000
#define SI_WIRELESS_STATE 0x02000000
#define SI_WIRELESS_RECEIVED 0x40000000
#define SI_WIRELESS_FIX_ID 0x00100000
#define SI_WIRELESS_ID 0x00CFFF00 /* the controller's type and id */
#define SI_GC_STEERING 0x08000000
#define SI_GC_KEYBOARD 0x08200000
#define SI_GC_WAVEBIRD 0x8B100000
#define SI_GC_CONTROLLER (SI_TYPE_GC | SI_GC_STANDARD)
#define SI_GC_RECEIVER (SI_TYPE_GC | SI_GC_WIRELESS)

typedef void (*SITypeAndStatusCallback)(s32 chan, u32 type);
extern SITypeAndStatusCallback lbl_804B99F8[4][4]; /* TypeCallback */
BOOL fn_8007456C(s32 chan, void* output, u32 outputBytes, void* input, u32 inputBytes,
                 void (*callback)(s32 chan, u32 sr, OSContext* context)); /* __SITransfer */

typedef struct OSAlarm OSAlarm;
struct OSAlarm {
    /* 0x00 */ void (*handler)(OSAlarm* alarm, OSContext* context);
    /* 0x04 */ u32 tag;
    /* 0x08 */ s64 fire;
    /* 0x10 */ OSAlarm* prev;
    /* 0x14 */ OSAlarm* next;
    /* 0x18 */ s64 period;
    /* 0x20 */ s64 start;
}; /* size 0x28 */

extern OSAlarm lbl_804B9918[4]; /* Alarm */

typedef struct OSResetFunctionInfo OSResetFunctionInfo;
struct OSResetFunctionInfo {
    /* 0x00 */ BOOL (*func)(BOOL final);
    /* 0x04 */ u32 priority;
    /* 0x08 */ OSResetFunctionInfo* next;
    /* 0x0C */ OSResetFunctionInfo* prev;
};

extern OSResetFunctionInfo lbl_80498590; /* GBA library's ResetFunctionInfo */
extern GBASecParam lbl_804B9AA0[4];      /* SecParams */

void OSRegisterVersion(const char* id);
void OSRegisterResetFunction(OSResetFunctionInfo* info);
void OSInitThreadQueue(OSThreadQueue* queue);
void OSInitAlarm(void);
void fn_80051D40(void); /* DSPInit */

s64 OSGetTime(void);

#define OS_BUS_CLOCK (*(u32*)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSMicrosecondsToTicks(usec) (((usec) * (OS_TIMER_CLOCK / 125000)) / 8)
#define OSMillisecondsToTicks(msec) ((msec) * (OS_TIMER_CLOCK / 1000))
#define OSSecondsToTicks(sec) ((sec) * OS_TIMER_CLOCK)
#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))
volatile u32 __SIRegs[64] : 0xCC006400;

extern u8 lbl_80539D48;                                     /* SendCount */
extern BOOL fn_80070B9C(u32 addr, void* buffer, s32 count); /* DBGWrite */

/* the body of fn_80070AF0 (DBGReadStatus), for the callers above it */
static inline BOOL DBGReadStatus(u32* status) {
    BOOL total = FALSE;
    u32 v;

    DBGEXISelect(4);
    v = 0x40000000;
    total |= !fn_80070E00(&v, 2, 1);
    total |= !DBGEXISync();
    total |= !fn_80070E00(status, 4, 0);
    total |= !DBGEXISync();
    DBGEXIDeselect();
    return !total;
}

static inline BOOL DBGWriteMailbox(u32 mail) {
    BOOL total = FALSE;
    u32 v;

    DBGEXISelect(4);
    v = (mail & 0x1FFFFFFF) | 0xC0000000;
    total |= !fn_80070E00(&v, 4, 1);
    total |= !DBGEXISync();
    DBGEXIDeselect();
    return !total;
}

/* sinf */
f32 fn_80070578(f32 x) {
    return (f32)fn_8007023C(x);
}

extern f64 fn_8006FCD4(f64 x);                /* sin */
f32 fn_8007059C(f32 x) {
    return (f32)fn_8006FCD4(x);
}

f64 fn_80070354(f64 x); /* __ieee754_sqrt */

/* sqrt */
f64 fn_800705C0(f64 x) {
    return fn_80070354(x);
}

void fn_800705E0(void) {

}

void fn_800705E4(void) {

}

s32 fn_800705E8(void) {
    return 0;
}

s32 fn_800705F0(void) {
    return 0;
}

s32 fn_800705F8(void) {
    return 0;
}

void fn_80070600(void) {

}

void fn_80070604(void) {

}

s32 AMC_IsStub(void) {
    return 1;
}

s32 Hu_IsStub(void) {
    return 0;
}

void fn_80070618(void) {

}

void fn_8007061C(void) {

}

#pragma use_lmw_stmw on
s32 fn_80070620(void* src, u32 size) {
    u32 v;
    u32 busyFlag;
    BOOL level = OSDisableInterrupts();

    do {
        DBGReadStatus(&busyFlag);
    } while (busyFlag & 2);

    lbl_80539D48++;
    v = (lbl_80539D48 & 1) ? 0x1000 : 0;

    while (!fn_80070B9C(v | 0x1C000, src, (size + 3) & ~3)) {
    }

    do {
        DBGReadStatus(&busyFlag);
    } while (busyFlag & 2);

    v = lbl_80539D48;
    while (!DBGWriteMailbox((v << 16) | 0x1F000000 | size)) {
    }

    do {
        while (!DBGReadStatus(&busyFlag)) {
        }
    } while (busyFlag & 2);

    OSRestoreInterrupts(level);
    return 0;
}
#pragma use_lmw_stmw reset

s32 fn_80070880(void* buffer, s32 count) {
    BOOL level = OSDisableInterrupts();

    fn_80070C78(((lbl_8053A750 & 0x10000) ? 0x1000 : 0) + 0x1E000, buffer, (count + 3) & ~3);
    lbl_8053A754 = 0;
    lbl_8053A75C = 0;
    OSRestoreInterrupts(level);
    return 0;
}

s32 fn_8007090C(void) {
    BOOL level;
    u32 mail;

    lbl_8053A75C = 0;
    if (lbl_8053A754 == 0) {
        level = OSDisableInterrupts();
        fn_80070AF0(&mail);
        if (mail & 1) {
            fn_80070D54(&mail);
            mail &= 0x1FFFFFFF;
            if ((mail & 0x1F000000) == 0x1F000000) {
                lbl_8053A750 = mail;
                lbl_8053A754 = mail & 0x7FFF;
                lbl_8053A75C = 1;
            }
        }
        OSRestoreInterrupts(level);
    }
    return lbl_8053A754;
}

void fn_800709A8(void) {
    __OSMaskInterrupts(0x18000);
    __OSMaskInterrupts(0x40);
    lbl_8053A74C = (void (*)(s16, OSContext*))fn_80070AB4;
    __OSSetInterruptHandler(0x19, fn_80070A74);
    __OSUnmaskInterrupts(0x40);
}

volatile u32 __PIRegs[12] : 0xCC003000;
void fn_800709FC(u8** inputPendingPtr, void (*callback)(s32 param)) {
    BOOL level = OSDisableInterrupts();

    lbl_8053A758 = &lbl_8053A75C;
    *inputPendingPtr = lbl_8053A758;
    lbl_8053A748 = callback;
    __OSMaskInterrupts(0x18000);
    __EXIRegs[10] = 0;
    OSRestoreInterrupts(level);
}

void fn_80070A74(s16 interrupt, OSContext* context) {
    __PIRegs[0] = 0x1000;
    if (lbl_8053A74C != NULL) {
        lbl_8053A74C(interrupt, context);
    }
}

void fn_80070AB4(void) {
    lbl_8053A75C = 1;
    if (lbl_8053A748 != NULL) {
        lbl_8053A748(0);
    }
}

BOOL fn_80070AF0(u32* status) {
    BOOL total = FALSE;
    u32 v;

    DBGEXISelect(4);
    v = 0x40000000;
    total |= !fn_80070E00(&v, 2, 1);
    total |= !DBGEXISync();
    total |= !fn_80070E00(status, 4, 0);
    total |= !DBGEXISync();
    DBGEXIDeselect();
    return !total;
}

BOOL fn_80070B9C(u32 addr, void* buffer, s32 count) {
    BOOL total = FALSE;
    u32* p = buffer;
    u32 v;
    u32 data;

    DBGEXISelect(4);
    v = ((addr & 0x1FFFC) << 8) | 0xA0000000;
    total |= !fn_80070E00(&v, 4, 1);
    total |= !DBGEXISync();
    while (count != 0) {
        data = *p++;
        total |= !fn_80070E00(&data, 4, 1);
        total |= !DBGEXISync();
        count -= 4;
        if (count < 0) {
            count = 0;
        }
    }
    DBGEXIDeselect();
    return !total;
}

BOOL fn_80070C78(u32 addr, void* buffer, s32 count) {
    BOOL total = FALSE;
    u32* p = buffer;
    u32 v;
    u32 data;

    DBGEXISelect(4);
    v = ((addr & 0x1FFFC) << 8) | 0x20000000;
    total |= !fn_80070E00(&v, 4, 1);
    total |= !DBGEXISync();
    while (count != 0) {
        total |= !fn_80070E00(&data, 4, 0);
        total |= !DBGEXISync();
        *p++ = data;
        count -= 4;
        if (count < 0) {
            count = 0;
        }
    }
    DBGEXIDeselect();
    return !total;
}

BOOL fn_80070D54(u32* mail) {
    BOOL total = FALSE;
    u32 v;

    DBGEXISelect(4);
    v = 0x60000000;
    total |= !fn_80070E00(&v, 2, 1);
    total |= !DBGEXISync();
    total |= !fn_80070E00(mail, 4, 0);
    total |= !DBGEXISync();
    DBGEXIDeselect();
    return !total;
}

#pragma use_lmw_stmw on
BOOL fn_80070E00(void* buffer, s32 bytecounter, u32 write) {
    u32 data;
    s32 i;

    if (write) {
        data = 0;
        for (i = 0; i < bytecounter; i++) {
            data |= ((u8*)buffer)[i] << ((3 - i) << 3);
        }
        __EXIRegs[14] = data;
    }

    __EXIRegs[13] = 1 | (write << 2) | ((bytecounter - 1) << 4);
    while (__EXIRegs[13] & 1) {
    }

    if (!write) {
        u8* p = buffer;

        data = __EXIRegs[14];
        for (i = 0; i < bytecounter; i++) {
            *p++ = data >> ((3 - i) << 3);
        }
    }

    return TRUE;
}
#pragma use_lmw_stmw reset

void fn_80071098(GDLObj* dl, void* start, u32 length) {
    dl->start = start;
    dl->ptr = start;
    dl->top = (u8*)start + length;
    dl->length = length;
}

void fn_800710B0(void) {
    DCFlushRange(lbl_8053A760->start, lbl_8053A760->length);
}

void fn_800710DC(void) {
    u32 n;

    n = (u32)lbl_8053A760->ptr & 31;
    if (n) {
        for (; n < 32; n++) {
            __GDWrite(0);
        }
    }
}

void fn_80071800(s32 attr, void* base_ptr, u8 stride) {
    s32 cpAttr;

    if (attr == 25) { /* GX_VA_NBT */
        cpAttr = 1;   /* GX_VA_NRM - GX_VA_POS */
    } else {
        cpAttr = attr - 9; /* GX_VA_POS */
    }
    GDWriteCPCmd(cpAttr + 0xA0, (u32)base_ptr + 0x80000000); /* CP_REG_ARRAYBASE_ID, OSCachedToPhysical */
    GDWriteCPCmd(cpAttr + 0xB0, stride);                     /* CP_REG_ARRAYSTRIDE_ID */
}

void fn_80071A0C(s32 attr, u32 base, u8 stride) {
    s32 cpAttr;

    cpAttr = (attr == 25) ? 1 : (attr - 9);
    GDWriteCPCmd(cpAttr + 0xA0, base);   /* CP_REG_ARRAYBASE_ID */
    GDWriteCPCmd(cpAttr + 0xB0, stride); /* CP_REG_ARRAYSTRIDE_ID */
}

/* ends a transfer: stores the bytes an immediate read got */
static inline void CompleteTransfer(s32 chan) {
    EXIControl* exi = &Ecb_804B97D8[chan];
    u8* buf;
    u32 data;
    s32 i;
    s32 len;

    if (exi->state & EXI_STATE_BUSY) {
        if ((exi->state & EXI_STATE_IMM) && (len = exi->immLen)) {
            buf = exi->immBuf;
            data = __EXIRegs[chan * 5 + 4];
            for (i = 0; i < len; i++) {
                *buf++ = data >> ((3 - i) * 8);
            }
        }
        exi->state &= ~EXI_STATE_BUSY;
    }
}

#pragma dont_inline on
void SetExiInterruptMask(s32 chan, EXIControl* exi) {
    EXIControl* exi2 = &Ecb_804B97D8[2];

    switch (chan) {
        case 0:
            if ((exi->exiCallback == 0 && exi2->exiCallback == 0) || (exi->state & EXI_STATE_LOCKED)) {
                __OSMaskInterrupts(0x410000);
            } else {
                __OSUnmaskInterrupts(0x410000);
            }
            break;
        case 1:
            if (exi->exiCallback == 0 || (exi->state & EXI_STATE_LOCKED)) {
                __OSMaskInterrupts(0x80000);
            } else {
                __OSUnmaskInterrupts(0x80000);
            }
            break;
        case 2:
            if (fn_800426A0(25) == 0 || (exi->state & EXI_STATE_LOCKED)) {
                __OSMaskInterrupts(0x40);
            } else {
                __OSUnmaskInterrupts(0x40);
            }
            break;
    }
}

#pragma use_lmw_stmw on
BOOL EXIImm(s32 chan, void* buf, s32 len, u32 type, EXICallback callback) {
    EXIControl* exi = &Ecb_804B97D8[chan];
    BOOL enabled;
    u32 data;
    s32 i;

    enabled = OSDisableInterrupts();
    if ((exi->state & EXI_STATE_BUSY) || !(exi->state & EXI_STATE_SELECTED)) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    exi->tcCallback = callback;
    if (exi->tcCallback) {
        EXIClearInterrupts(chan, FALSE, TRUE, FALSE);
        __OSUnmaskInterrupts(0x200000u >> (3 * chan));
    }

    exi->state |= EXI_STATE_IMM;

    if (type != 0) { /* EXI_READ */
        data = 0;
        for (i = 0; i < len; i++) {
            data |= ((u8*)buf)[i] << ((3 - i) * 8);
        }
        __EXIRegs[chan * 5 + 4] = data;
    }

    exi->immBuf = buf;
    exi->immLen = (type != 1) ? len : 0; /* EXI_WRITE */

    __EXIRegs[chan * 5 + 3] = (type << 2) | 1 | ((len - 1) << 4);

    OSRestoreInterrupts(enabled);
    return TRUE;
}
#pragma use_lmw_stmw reset

/* EXIImmEx */
s32 fn_80071F64(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 EXIImm(s32, s32, s32, s32, M2C_UNK);
    s32 EXISync(s32);
    s32 var_r28;
    s32 var_r29;
    s32 var_r31;

    var_r28 = arg1;
    var_r29 = arg2;
loop_9:
    if (var_r29 == 0) {
        return 1;
    }
    if (var_r29 < 4) {
        var_r31 = var_r29;
    } else {
        var_r31 = 4;
    }
    if (EXIImm(arg0, var_r28, var_r31, arg3, 0) == 0) {
        return 0;
    }
    if (EXISync(arg0) == 0) {
        return 0;
    }
    var_r28 += var_r31;
    var_r29 -= var_r31;
    goto loop_9;
}

BOOL EXIDma(s32 chan, void* buf, s32 len, u32 type, EXICallback callback) {
    EXIControl* exi = &Ecb_804B97D8[chan];
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if ((exi->state & EXI_STATE_BUSY) || !(exi->state & EXI_STATE_SELECTED)) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    exi->tcCallback = callback;
    if (exi->tcCallback) {
        EXIClearInterrupts(chan, FALSE, TRUE, FALSE);
        __OSUnmaskInterrupts(0x200000u >> (3 * chan));
    }

    exi->state |= EXI_STATE_DMA;

    __EXIRegs[chan * 5 + 1] = (u32)buf & 0x3FFFFE0;
    __EXIRegs[chan * 5 + 2] = len;
    __EXIRegs[chan * 5 + 3] = (type << 2) | 3;

    OSRestoreInterrupts(enabled);
    return TRUE;
}

#pragma dont_inline reset

#pragma auto_inline off /* EXISync, EXIClearInterrupts and __EXIProbe stay calls */
#pragma use_lmw_stmw on
BOOL EXISync(s32 chan) {
    EXIControl* exi = &Ecb_804B97D8[chan];
    BOOL rc = FALSE;
    BOOL enabled;

    while (exi->state & EXI_STATE_SELECTED) {
        if (!(__EXIRegs[chan * 5 + 3] & 1)) {
            enabled = OSDisableInterrupts();
            if (exi->state & EXI_STATE_SELECTED) {
                CompleteTransfer(chan);
                if (fn_800402BC() != 0xFF || (fn_8003F938() & 0xF0000000) == 0x20000000 || exi->immLen != 4
                    || (__EXIRegs[chan * 5] & 0x70)
                    || (__EXIRegs[chan * 5 + 4] != 0x01010000 && __EXIRegs[chan * 5 + 4] != 0x05070000
                        && __EXIRegs[chan * 5 + 4] != 0x04220001)
                    || __OSDeviceCode == 0x8200) {
                    rc = TRUE;
                }
            }
            OSRestoreInterrupts(enabled);
            break;
        }
    }
    return rc;
}
#pragma use_lmw_stmw reset


BOOL __EXIProbe(s32 chan);
u32 EXIClearInterrupts(s32 chan, BOOL exi, BOOL tc, BOOL ext) {
    volatile u32* reg = &__EXIRegs[chan * 5];
    u32 cpr;
    u32 prev;

    cpr = prev = *reg;
    cpr &= 0x7F5;
    if (exi) {
        cpr |= 2;
    }
    if (tc) {
        cpr |= 8;
    }
    if (ext) {
        cpr |= 0x800;
    }
    *reg = cpr;
    return prev;
}

EXICallback fn_80072384(s32 chan, EXICallback exiCallback) {
    EXIControl* exi = &Ecb_804B97D8[chan];
    EXICallback prev;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    prev = exi->exiCallback;
    exi->exiCallback = exiCallback;
    if (chan != 2) {
        SetExiInterruptMask(chan, exi);
    } else {
        SetExiInterruptMask(0, &Ecb_804B97D8[0]);
    }
    OSRestoreInterrupts(enabled);
    return prev;
}

#pragma use_lmw_stmw on
BOOL __EXIProbe(s32 chan) {
    EXIControl* exi = &Ecb_804B97D8[chan];
    BOOL rc;
    BOOL enabled;
    u32 cpr;
    s32 t;

    if (chan == 2) {
        return TRUE;
    }

    rc = TRUE;
    enabled = OSDisableInterrupts();
    cpr = __EXIRegs[chan * 5];
    if (!(exi->state & EXI_STATE_ATTACHED)) {
        if (cpr & 0x800) {
            EXIClearInterrupts(chan, FALSE, FALSE, TRUE);
            exi->idTime = 0;
            ((s32*)0x800030C0)[chan] = 0;
        }
        if (cpr & 0x1000) {
            t = (s32)(OSTicksToMilliseconds(OSGetTime()) / 100) + 1;
            if (((s32*)0x800030C0)[chan] == 0) {
                ((s32*)0x800030C0)[chan] = t;
            }
            if (t - ((s32*)0x800030C0)[chan] < 3) {
                rc = FALSE;
            }
        } else {
            exi->idTime = 0;
            ((s32*)0x800030C0)[chan] = 0;
            rc = FALSE;
        }
    } else if (!(cpr & 0x1000) || (cpr & 0x800)) {
        exi->idTime = 0;
        ((s32*)0x800030C0)[chan] = 0;
        rc = FALSE;
    }
    OSRestoreInterrupts(enabled);
    return rc;
}
#pragma use_lmw_stmw reset
#pragma auto_inline reset

BOOL fn_80072574(s32 chan) {
    EXIControl* exi = &Ecb_804B97D8[chan];
    BOOL rc;
    u32 id;

    rc = __EXIProbe(chan);
    if (rc && exi->idTime == 0) {
        rc = EXIGetID(chan, 0, &id) ? TRUE : FALSE;
    }
    return rc;
}

s32 fn_800725F4(s32 chan) {
    if (fn_80072574(chan)) {
        return 1;
    } else if (((s32*)0x800030C0)[chan] != 0) {
        return 0;
    } else {
        return -1;
    }
}

static BOOL __EXIAttach(s32 chan, EXICallback extCallback) {
    EXIControl* exi = &Ecb_804B97D8[chan];
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if ((exi->state & EXI_STATE_ATTACHED) || !__EXIProbe(chan)) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    EXIClearInterrupts(chan, TRUE, FALSE, FALSE);
    exi->extCallback = extCallback;
    __OSUnmaskInterrupts(0x100000u >> (3 * chan));
    exi->state |= EXI_STATE_ATTACHED;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

/* EXIAttach */
BOOL fn_800726A8(s32 chan, EXICallback extCallback) {
    EXIControl* exi = &Ecb_804B97D8[chan];
    BOOL enabled;
    BOOL rc;

    fn_80072574(chan);
    enabled = OSDisableInterrupts();
    if (exi->idTime == 0) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }
    rc = __EXIAttach(chan, extCallback);
    OSRestoreInterrupts(enabled);
    return rc;
}

/* EXIDetach */
BOOL fn_800727B4(s32 chan) {
    EXIControl* exi = &Ecb_804B97D8[chan];
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if (!(exi->state & EXI_STATE_ATTACHED)) {
        OSRestoreInterrupts(enabled);
        return TRUE;
    }
    if ((exi->state & EXI_STATE_LOCKED) && exi->dev == 0) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    exi->state &= ~EXI_STATE_ATTACHED;
    __OSMaskInterrupts(0x500000u >> (3 * chan));
    OSRestoreInterrupts(enabled);
    return TRUE;
}

#pragma dont_inline on
#pragma use_lmw_stmw on
BOOL EXISelect(s32 chan, u32 dev, u32 freq) {
    EXIControl* exi = &Ecb_804B97D8[chan];
    u32 cpr;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if ((exi->state & EXI_STATE_SELECTED)
        || (chan != 2
            && ((dev == 0 && !(exi->state & EXI_STATE_ATTACHED) && !__EXIProbe(chan))
                || !(exi->state & EXI_STATE_LOCKED) || exi->dev != dev))) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    exi->state |= EXI_STATE_SELECTED;
    cpr = __EXIRegs[chan * 5];
    cpr &= 0x405;
    cpr |= ((1 << dev) << 7) | (freq << 4);
    __EXIRegs[chan * 5] = cpr;

    if (exi->state & EXI_STATE_ATTACHED) {
        switch (chan) {
        case 0:
            __OSMaskInterrupts(0x100000);
            break;
        case 1:
            __OSMaskInterrupts(0x20000);
            break;
        }
    }

    OSRestoreInterrupts(enabled);
    return TRUE;
}
#pragma use_lmw_stmw reset
#pragma dont_inline reset

#pragma dont_inline on
BOOL EXIDeselect(s32 chan) {
    EXIControl* exi = &Ecb_804B97D8[chan];
    u32 cpr;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if (!(exi->state & EXI_STATE_SELECTED)) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }
    exi->state &= ~EXI_STATE_SELECTED;
    cpr = __EXIRegs[chan * 5];
    __EXIRegs[chan * 5] = cpr & 0x405;

    if (exi->state & EXI_STATE_ATTACHED) {
        switch (chan) {
        case 0:
            __OSUnmaskInterrupts(0x100000);
            break;
        case 1:
            __OSUnmaskInterrupts(0x20000);
            break;
        }
    }

    OSRestoreInterrupts(enabled);

    if (chan != 2 && (cpr & 0x80)) {
        return __EXIProbe(chan) ? TRUE : FALSE;
    }
    return TRUE;
}
#pragma dont_inline reset

void EXIIntrruptHandler(s16 interrupt, OSContext* context) {
    s32 chan;
    EXICallback callback;

    chan = (interrupt - 9) / 3;
    EXIClearInterrupts(chan, TRUE, FALSE, FALSE);
    callback = Ecb_804B97D8[chan].exiCallback;
    if (callback) {
        OSContext exceptionContext;

        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        callback(chan, context);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

void TCIntrruptHandler(s16 interrupt, OSContext* context) {
    OSContext exceptionContext;
    s32 chan;
    EXIControl* exi;
    EXICallback callback;

    chan = (interrupt - 10) / 3;
    exi = &Ecb_804B97D8[chan];
    __OSMaskInterrupts(0x80000000u >> interrupt);
    EXIClearInterrupts(chan, FALSE, TRUE, FALSE);
    callback = exi->tcCallback;
    if (callback) {
        exi->tcCallback = NULL;
        CompleteTransfer(chan);

        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        callback(chan, context);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

void EXTIntrruptHandler(s16 interrupt, OSContext* context) {
    s32 chan;
    EXIControl* exi;
    EXICallback callback;

    chan = (interrupt - 11) / 3;
    __OSMaskInterrupts(0x500000u >> (3 * chan));
    exi = &Ecb_804B97D8[chan];
    callback = exi->extCallback;
    exi->state &= ~EXI_STATE_ATTACHED;
    if (callback) {
        OSContext exceptionContext;

        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        exi->extCallback = NULL;
        callback(chan, context);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

extern u32 IDSerialPort1_8053A768;
extern BOOL __OSInIPL;
extern const char* __EXIVersion;
void TCIntrruptHandler(s16 interrupt, OSContext* context);
void __OSEnableBarnacle(s32 chan, u32 dev);
#pragma dont_inline on
void EXIInit(void) {
    u32 id;

    while ((__EXIRegs[3] & 1) == 1 || (__EXIRegs[8] & 1) == 1 || (__EXIRegs[13] & 1) == 1) {
    }

    __OSMaskInterrupts(0x7F8000);

    __EXIRegs[0] = 0;
    __EXIRegs[5] = 0;
    __EXIRegs[10] = 0;
    __EXIRegs[0] = 0x2000;

    __OSSetInterruptHandler(9, EXIIntrruptHandler);
    __OSSetInterruptHandler(10, TCIntrruptHandler);
    __OSSetInterruptHandler(11, EXTIntrruptHandler);
    __OSSetInterruptHandler(12, EXIIntrruptHandler);
    __OSSetInterruptHandler(13, TCIntrruptHandler);
    __OSSetInterruptHandler(14, EXTIntrruptHandler);
    __OSSetInterruptHandler(15, EXIIntrruptHandler);
    __OSSetInterruptHandler(16, TCIntrruptHandler);

    EXIGetID(0, 2, &IDSerialPort1_8053A768);

    if (__OSInIPL) {
        ((s32*)0x800030C0)[0] = ((s32*)0x800030C0)[1] = 0;
        Ecb_804B97D8[0].idTime = Ecb_804B97D8[1].idTime = 0;
        __EXIProbe(0);
        __EXIProbe(1);
    } else if (EXIGetID(0, 0, &id) && id == 0x07010000) {
        __OSEnableBarnacle(1, 0);
    } else if (EXIGetID(1, 0, &id) && id == 0x07010000) {
        __OSEnableBarnacle(0, 2);
    }

    OSRegisterVersion(__EXIVersion);
}
#pragma dont_inline reset

/* EXIBios.c functions, called (not inlined) from EXIUart.c */
#pragma auto_inline off
BOOL EXILock(s32 chan, u32 dev, EXICallback unlockedCallback) {
    EXIControl* exi = &Ecb_804B97D8[chan];
    BOOL enabled;
    s32 i;

    enabled = OSDisableInterrupts();
    if (exi->state & EXI_STATE_LOCKED) {
        if (unlockedCallback) {
            for (i = 0; i < exi->items; i++) {
                if (exi->queue[i].dev == dev) {
                    OSRestoreInterrupts(enabled);
                    return FALSE;
                }
            }
            exi->queue[exi->items].callback = unlockedCallback;
            exi->queue[exi->items].dev = dev;
            exi->items++;
        }
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    exi->state |= EXI_STATE_LOCKED;
    exi->dev = dev;
    SetExiInterruptMask(chan, exi);
    OSRestoreInterrupts(enabled);
    return TRUE;
}

BOOL EXIUnlock(s32 chan) {
    EXIControl* exi = &Ecb_804B97D8[chan];
    BOOL enabled;
    EXICallback unlockedCallback;

    enabled = OSDisableInterrupts();
    if (!(exi->state & EXI_STATE_LOCKED)) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    exi->state &= ~EXI_STATE_LOCKED;
    SetExiInterruptMask(chan, exi);
    if (exi->items > 0) {
        unlockedCallback = exi->queue[0].callback;
        if (--exi->items > 0) {
            memmove(&exi->queue[0], &exi->queue[1], sizeof(exi->queue[0]) * exi->items);
        }
        unlockedCallback(chan, NULL);
    }
    OSRestoreInterrupts(enabled);
    return TRUE;
}

#pragma auto_inline reset

u32 fn_80073200(s32 chan) {
    EXIControl* exi = &Ecb_804B97D8[chan];

    return exi->state;
}

void UnlockedHandler(s32 chan, OSContext* context) {
    u32 id;

    EXIGetID(chan, 0, &id);
}

#pragma use_lmw_stmw on
s32 EXIGetID(s32 chan, u32 dev, u32* id) {
    EXIControl* exi = &Ecb_804B97D8[chan];
    BOOL err;
    u32 cmd;
    s32 startTime;
    BOOL enabled;

    if (chan == 0 && dev == 2 && IDSerialPort1_8053A768 != 0) {
        *id = IDSerialPort1_8053A768;
        return 1;
    }

    if (chan < 2 && dev == 0) {
        if (!__EXIProbe(chan)) {
            return 0;
        }

        if (exi->idTime == ((s32*)0x800030C0)[chan]) {
            *id = exi->id;
            return exi->idTime;
        }

        if (!__EXIAttach(chan, NULL)) {
            return 0;
        }

        startTime = ((s32*)0x800030C0)[chan];
    }

    enabled = OSDisableInterrupts();

    err = !EXILock(chan, dev, (chan < 2 && dev == 0) ? UnlockedHandler : NULL);
    if (!err) {
        err = !EXISelect(chan, dev, 0);
        if (!err) {
            cmd = 0;
            err |= !EXIImm(chan, &cmd, 2, 1, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, id, 4, 0, NULL);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }

    OSRestoreInterrupts(enabled);

    if (chan < 2 && dev == 0) {
        fn_800727B4(chan); /* EXIDetach */

        enabled = OSDisableInterrupts();
        err |= startTime != ((s32*)0x800030C0)[chan];
        if (!err) {
            exi->id = *id;
            exi->idTime = startTime;
        }
        OSRestoreInterrupts(enabled);

        return err ? 0 : exi->idTime;
    }

    return err ? 0 : 1;
}
#pragma use_lmw_stmw reset

/* EXIUart.c */
#define EXI_MAGIC 0xA5FF005A

extern s32 lbl_8053A770; /* Chan */
extern s32 lbl_8053A774; /* Dev */
extern u32 lbl_8053A778; /* Enabled */
extern u32 lbl_8053A77C; /* BarnacleEnabled */

#pragma dont_inline on
BOOL fn_800735F0(s32 chan, u32 dev, u32* revision) {
    BOOL err;
    u32 cmd;

    if (chan != 2 && dev == 0 && !fn_800726A8(chan, NULL)) {
        return FALSE;
    }

    err = !EXILock(chan, dev, NULL);
    if (!err) {
        err = !EXISelect(chan, dev, 0);
        if (!err) {
            cmd = 0x20011300;
            err = FALSE;
            err |= !EXIImm(chan, &cmd, 4, 1, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, revision, 4, 0, NULL);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }

    if (chan != 2 && dev == 0) {
        fn_800727B4(chan);
    }

    if (err) {
        return FALSE;
    }
    return *revision != 0xFFFFFFFF ? TRUE : FALSE;
}

void __OSEnableBarnacle(s32 chan, u32 dev) {
    u32 id;

    if (EXIGetID(chan, dev, &id)) {
        switch (id) {
            case 0xFFFFFFFF:
            case 0x00000004:
            case 0x00000008:
            case 0x00000010:
            case 0x00000020:
            case 0x80000004:
            case 0x80000008:
            case 0x80000010:
            case 0x80000020:
            case 0x01010000:
            case 0x01020000:
            case 0x02020000:
            case 0x03010000:
            case 0x04020100:
            case 0x04020200:
            case 0x04020300:
            case 0x04040404:
            case 0x04060000:
            case 0x04120000:
            case 0x04130000:
            case 0x04220000:
                break;
            default:
                if (fn_800735F0(chan, dev, &id)) {
                    lbl_8053A770 = chan;
                    lbl_8053A774 = dev;
                    lbl_8053A778 = lbl_8053A77C = EXI_MAGIC;
                }
                break;
        }
    }
}

#pragma dont_inline reset

static inline int QueueLength(void) {
    u32 cmd;

    if (!EXISelect(lbl_8053A770, lbl_8053A774, 3)) {
        return -1;
    }

    cmd = 0x20010000;
    EXIImm(lbl_8053A770, &cmd, 4, 1, NULL);
    EXISync(lbl_8053A770);
    EXIImm(lbl_8053A770, &cmd, 1, 0, NULL);
    EXISync(lbl_8053A770);
    EXIDeselect(lbl_8053A770);

    return 16 - (int)((cmd >> 24) & 0xFF);
}

extern u32 fn_8003F938(void);
s32 fn_80073938(u32 baudRate) {
    if (lbl_8053A77C == 0xA5FF005A) {
        return 0;
    }
    if (!(fn_8003F938() & 0x10000000)) {
        lbl_8053A778 = 0;
        return 2;
    }
    lbl_8053A778 = 0xA5FF005A;
    lbl_8053A770 = 0;
    lbl_8053A774 = 1;
    return 0;
}

#pragma use_lmw_stmw on
s32 fn_800739A8(void* buffer, u32 count) {
    char* buf = buffer;
    u32 cmd;
    BOOL enabled;
    int qLen;
    s32 xLen;
    char* ptr;
    s32 error;

    if (lbl_8053A778 != EXI_MAGIC) {
        return 2;
    }

    enabled = OSDisableInterrupts();
    if (!EXILock(lbl_8053A770, lbl_8053A774, NULL)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    for (ptr = buf; (u32)(ptr - buf) < count; ptr++) {
        if (*ptr == '\n') {
            *ptr = '\r';
        }
    }

    cmd = 0xA0010000;
    error = 0;
    while (count != 0) {
        qLen = QueueLength();
        if (qLen < 0) {
            error = 3;
            break;
        }

        if (qLen < 12 && qLen < count) {
            continue;
        }

        if (!EXISelect(lbl_8053A770, lbl_8053A774, 3)) {
            error = 3;
            break;
        }

        EXIImm(lbl_8053A770, &cmd, 4, 1, NULL);
        EXISync(lbl_8053A770);

        while (qLen != 0 && count != 0) {
            if (qLen < 4 && qLen < count) {
                break;
            }
            xLen = (count < 4) ? (s32)count : 4;
            EXIImm(lbl_8053A770, buf, xLen, 1, NULL);
            buf += xLen;
            count -= xLen;
            qLen -= xLen;
            EXISync(lbl_8053A770);
        }
        EXIDeselect(lbl_8053A770);
    }

    EXIUnlock(lbl_8053A770);
    OSRestoreInterrupts(enabled);
    return error;
}
#pragma use_lmw_stmw reset
extern u32 lbl_804B9A78[4]; /* InputBufferVcount */
extern void fn_8004061C(OSAlarm* alarm); /* OSCancelAlarm */

static inline void SITransferNext(s32 chan) {
    int i;
    SIPacket* packet;

    for (i = 0; i < 4; i++) {
        ++chan;
        chan %= 4;
        packet = &Packet_804B9898[chan];
        if (packet->chan != -1 && packet->fire <= __OSGetSystemTime()) {
            if (fn_8007456C(packet->chan, packet->output, packet->outputBytes, packet->input, packet->inputBytes,
                            packet->callback)) {
                fn_8004061C(&lbl_804B9918[chan]);
                packet->chan = -1;
            }
            break;
        }
    }
}

BOOL fn_80073BC4(void) {
    return Si_80498424.chan != -1 ? TRUE : FALSE;
}

BOOL fn_80073BE4(s32 chan) {
    SIPacket* packet = &Packet_804B9898[chan];
    BOOL busy = TRUE;

    if (packet->chan == -1 && Si_80498424.chan != chan) {
        busy = FALSE;
    }
    return busy;
}

u32 fn_80073C20(void) {
    u32 sr;
    u32 i;
    u32 rLen;
    u8* input;
    u32 temp;

    sr = __SIRegs[14];
    __SIRegs[13] = (__SIRegs[13] | 0x80000000) & ~1;

    if (Si_80498424.chan != -1) {
        lbl_804B99D8[Si_80498424.chan] = __OSGetSystemTime();

        input = Si_80498424.input;
        rLen = Si_80498424.inputBytes / 4;
        for (i = 0; i < rLen; i++) {
            *(u32*)input = __SIRegs[32 + i];
            input += 4;
        }

        rLen = Si_80498424.inputBytes & 3;
        if (rLen != 0) {
            temp = __SIRegs[32 + i];
            for (i = 0; i < rLen; i++) {
                *input++ = temp >> ((3 - i) * 8);
            }
        }

        if (__SIRegs[13] & 0x20000000) {
            sr >>= 8 * (3 - Si_80498424.chan);
            sr &= 0xF;
            if ((sr & SI_ERROR_NO_RESPONSE) && !(Type_80498438[Si_80498424.chan] & SI_ERROR_BUSY)) {
                Type_80498438[Si_80498424.chan] = SI_ERROR_NO_RESPONSE;
            }
            if (sr == 0) {
                sr = 4;
            }
        } else {
            TypeTime_804B99B8[Si_80498424.chan] = __OSGetSystemTime();
            sr = 0;
        }

        Si_80498424.chan = -1;
    }
    return sr;
}

extern u32 lbl_8053A780; /* cmdTypeAndStatus */
extern u32 fn_8004D288(void); /* VIGetCurrentLine */
BOOL fn_8007498C(s32 chan); /* SIGetResponseRaw */
#pragma use_lmw_stmw on
void SIInterruptHandler(s16 interrupt, OSContext* context) {
    u32 reg;

    reg = __SIRegs[13];

    if ((reg & 0xC0000000) == 0xC0000000) {
        s32 chan;
        u32 sr;
        void (*callback)(s32 chan, u32 sr, OSContext* context);

        chan = Si_80498424.chan;
        sr = fn_80073C20();
        callback = Si_80498424.callback;
        Si_80498424.callback = NULL;

        SITransferNext(chan);

        if (callback) {
            callback(chan, sr, context);
        }

        sr = __SIRegs[14];
        sr &= 0x0F000000 >> (8 * chan);
        __SIRegs[14] = sr;

        if (Type_80498438[chan] == SI_ERROR_BUSY && !fn_80073BE4(chan)) {
            SITransfer(chan, &lbl_8053A780, 1, &Type_80498438[chan], 3, GetTypeCallback, OSMicrosecondsToTicks(65));
        }
    }

    if ((reg & 0x18000000) == 0x18000000) {
        int i;
        u32 vcount;
        u32 x;

        vcount = fn_8004D288() + 1;
        x = (Si_80498424.poll & 0x03FF0000) >> 16;

        for (i = 0; i < 4; i++) {
            if (fn_8007498C(i)) {
                lbl_804B9A78[i] = vcount;
            }
        }

        for (i = 0; i < 4; i++) {
            if (!(Si_80498424.poll & (0x80000000 >> (31 - 7 + i)))) {
                continue;
            }
            if (lbl_804B9A78[i] == 0 || lbl_804B9A78[i] + (x / 2) < vcount) {
                return;
            }
        }

        for (i = 0; i < 4; i++) {
            lbl_804B9A78[i] = 0;
        }

        for (i = 0; i < 4; i++) {
            if (lbl_804B9A38[i]) {
                lbl_804B9A38[i](interrupt, context);
            }
        }
    }
}
#pragma use_lmw_stmw reset

BOOL fn_80074260(BOOL enable) {
    BOOL enabled;
    BOOL rc;
    u32 reg;
    s32 i;

    enabled = OSDisableInterrupts();
    reg = __SIRegs[13];
    rc = (reg & 0x08000000) ? TRUE : FALSE;
    if (enable) {
        reg |= 0x08000000;
        for (i = 0; i < 4; i++) {
            lbl_804B9A78[i] = 0;
        }
    } else {
        reg &= ~0x08000000;
    }
    reg &= ~0x80000001;
    __SIRegs[13] = reg;
    OSRestoreInterrupts(enabled);
    return rc;
}

#pragma dont_inline on
BOOL fn_800742F8(OSInterruptHandler handler) {
    BOOL enabled;
    int i;

    enabled = OSDisableInterrupts();
    for (i = 0; i < 4; i++) {
        if (lbl_804B9A38[i] == handler) {
            OSRestoreInterrupts(enabled);
            return TRUE;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_804B9A38[i] == 0) {
            lbl_804B9A38[i] = handler;
            fn_80074260(TRUE);
            OSRestoreInterrupts(enabled);
            return TRUE;
        }
    }
    OSRestoreInterrupts(enabled);
    return FALSE;
}
#pragma dont_inline reset
BOOL fn_800743C4(SIPollingHandler handler) {
    BOOL enabled;
    s32 i;

    enabled = OSDisableInterrupts();
    for (i = 0; i < 4; i++) {
        if (lbl_804B9A38[i] == handler) {
            lbl_804B9A38[i] = NULL;
            for (i = 0; i < 4; i++) {
                if (lbl_804B9A38[i] != NULL) {
                    break;
                }
            }
            if (i == 4) {
                fn_80074260(FALSE);
            }
            OSRestoreInterrupts(enabled);
            return TRUE;
        }
    }
    OSRestoreInterrupts(enabled);
    return FALSE;
}
#pragma dont_inline reset

void SIInit(void) {
    OSRegisterVersion(__SIVersion);

    Packet_804B9898[0].chan = Packet_804B9898[1].chan = Packet_804B9898[2].chan = Packet_804B9898[3].chan = -1;
    Si_80498424.poll = 0;

    SISetSamplingRate(0);

    while (__SIRegs[13] & 1) {
    }
    __SIRegs[13] = 0x80000000;

    __OSSetInterruptHandler(0x14, SIInterruptHandler);
    __OSUnmaskInterrupts(0x800);

    SIGetType(0);
    SIGetType(1);
    SIGetType(2);
    SIGetType(3);
}

BOOL fn_8007456C(s32 chan, void* output, u32 outputBytes, void* input, u32 inputBytes,
                 void (*callback)(s32 chan, u32 sr, OSContext* context)) {
    BOOL enabled;
    u32 rLen;
    u32 i;
    u32 sr;
    SIComm comcsr;

    enabled = OSDisableInterrupts();
    if (Si_80498424.chan != -1) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    sr = __SIRegs[14];
    sr &= 0x0F000000 >> (8 * chan);
    __SIRegs[14] = sr;

    Si_80498424.chan = chan;
    Si_80498424.callback = callback;
    Si_80498424.inputBytes = inputBytes;
    Si_80498424.input = input;

    rLen = (outputBytes + 3) / 4;
    for (i = 0; i < rLen; i++) {
        __SIRegs[32 + i] = ((u32*)output)[i];
    }

    comcsr.val = __SIRegs[13];
    comcsr.f.tcint = 1;
    comcsr.f.tcintmsk = callback ? 1 : 0;
    comcsr.f.outlngth = (outputBytes == 128) ? 0 : outputBytes;
    comcsr.f.inlngth = (inputBytes == 128) ? 0 : inputBytes;
    comcsr.f.channel = chan;
    comcsr.f.tstart = 1;
    __SIRegs[13] = comcsr.val;

    OSRestoreInterrupts(enabled);
    return TRUE;
}

extern u32 Type_80498438[4];
extern BOOL lbl_804B9A48[4];   /* InputBufferValid */
extern u32 lbl_804B9A58[4][2]; /* InputBuffer */
u32 fn_80074778(s32 chan) {
    BOOL enabled;
    u32 sr;
    int chanShift;

    enabled = OSDisableInterrupts();
    sr = __SIRegs[14];
    chanShift = 8 * (3 - chan);
    sr >>= chanShift;
    if (sr & 8) {
        if (!(Type_80498438[chan] & 0x80)) {
            Type_80498438[chan] = 8;
        }
    }
    OSRestoreInterrupts(enabled);
    return sr;
}

void fn_800747F4(s32 chan, u32 command) {
    __SIRegs[3 * chan] = command;
}

void fn_80074808(void) {
    __SIRegs[14] = 0x80000000;
}

u32 SISetXY(u32 x, u32 y) {
    u32 poll;
    BOOL enabled;

    poll = x << 16;
    poll |= y << 8;

    enabled = OSDisableInterrupts();
    Si_80498424.poll &= ~0x03FFFF00;
    Si_80498424.poll |= poll;
    poll = Si_80498424.poll;
    __SIRegs[12] = poll;
    OSRestoreInterrupts(enabled);
    return poll;
}

u32 fn_80074884(u32 poll) {
    BOOL enabled;
    u32 en;

    if (poll == 0) {
        return Si_80498424.poll;
    }

    enabled = OSDisableInterrupts();
    poll >>= 24;
    en = (poll >> 4) & 0xF;
    Si_80498424.poll &= ~en;
    poll &= en | 0x03FFFFF0;
    poll &= ~0x03FFFF00;
    Si_80498424.poll |= poll;
    poll = Si_80498424.poll;
    fn_80074808();
    __SIRegs[12] = poll;
    OSRestoreInterrupts(enabled);
    return poll;
}

u32 fn_80074920(u32 poll) {
    BOOL enabled;

    if (poll == 0) {
        return Si_80498424.poll;
    }

    enabled = OSDisableInterrupts();
    poll >>= 24;
    poll &= 0xF0;
    poll = Si_80498424.poll & ~poll;
    __SIRegs[12] = poll;
    Si_80498424.poll = poll;
    OSRestoreInterrupts(enabled);
    return poll;
}

BOOL fn_8007498C(s32 chan) {
    u32 sr;

    sr = fn_80074778(chan);
    if (sr & 0x20) {
        lbl_804B9A58[chan][0] = __SIRegs[3 * chan + 1];
        lbl_804B9A58[chan][1] = __SIRegs[3 * chan + 2];
        lbl_804B9A48[chan] = TRUE;
        return TRUE;
    }
    return FALSE;
}

BOOL fn_80074A60(s32 chan, void* data) {
    BOOL rc;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    fn_8007498C(chan);
    rc = lbl_804B9A48[chan];
    lbl_804B9A48[chan] = FALSE;
    if (rc) {
        ((u32*)data)[0] = lbl_804B9A58[chan][0];
        ((u32*)data)[1] = lbl_804B9A58[chan][1];
    }
    OSRestoreInterrupts(enabled);
    return rc;
}

void fn_80074B24(OSAlarm* alarm, OSContext* context) {
    s32 chan = alarm - lbl_804B9918;
    SIPacket* packet = &Packet_804B9898[chan];

    if (packet->chan != -1) {
        if (fn_8007456C(packet->chan, packet->output, packet->outputBytes, packet->input, packet->inputBytes,
                        packet->callback)) {
            packet->chan = -1;
        }
    }
}

extern s64 __OSGetSystemTime(void);
extern void OSSetAlarm(OSAlarm* alarm, s64 tick, void (*handler)(OSAlarm* alarm, OSContext* context));
extern s64 TypeTime_804B99B8[4];
extern u32 lbl_8053A788;                   /* __PADFixBits */
extern u16 fn_80044DCC(s32 chan);          /* OSGetWirelessID */
extern void fn_80044E50(s32 chan, u16 id); /* OSSetWirelessID */

static inline void CallTypeAndStatusCallback(s32 chan, u32 type) {
    SITypeAndStatusCallback callback;
    int i;

    for (i = 0; i < 4; i++) {
        callback = lbl_804B99F8[chan][i];
        if (callback != NULL) {
            lbl_804B99F8[chan][i] = NULL;
            callback(chan, type);
        }
    }
}

#pragma dont_inline on
#pragma use_lmw_stmw on
BOOL SITransfer(s32 chan, void* output, u32 outputBytes, void* input, u32 inputBytes,
                void (*callback)(s32 chan, u32 sr, OSContext* context), s64 delay) {
    BOOL enabled;
    SIPacket* packet = &Packet_804B9898[chan];
    s64 now;
    s64 fire;

    enabled = OSDisableInterrupts();
    if (packet->chan != -1 || Si_80498424.chan == chan) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    now = __OSGetSystemTime();
    if (delay == 0) {
        fire = now;
    } else {
        fire = lbl_804B99D8[chan] + delay;
    }
    if (now < fire) {
        delay = fire - now;
        OSSetAlarm(&lbl_804B9918[chan], delay, fn_80074B24);
    } else if (fn_8007456C(chan, output, outputBytes, input, inputBytes, callback)) {
        OSRestoreInterrupts(enabled);
        return TRUE;
    }

    packet->chan = chan;
    packet->output = output;
    packet->outputBytes = outputBytes;
    packet->input = input;
    packet->inputBytes = inputBytes;
    packet->callback = callback;
    packet->fire = fire;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

#pragma dont_inline off
#pragma use_lmw_stmw on
void GetTypeCallback(s32 chan, u32 error, OSContext* context) {
    static u32 cmdFixDevice[4];
    u32 type;
    u32 chanBit;
    BOOL fix;
    u32 id;

    Type_80498438[chan] &= ~SI_ERROR_BUSY;
    Type_80498438[chan] |= error;
    TypeTime_804B99B8[chan] = __OSGetSystemTime();

    type = Type_80498438[chan];

    chanBit = 0x80000000 >> chan;
    fix = (BOOL)(lbl_8053A788 & chanBit);
    lbl_8053A788 &= ~chanBit;

    if ((error & 0xF) || (type & SI_TYPE_MASK) != SI_TYPE_GC || !(type & SI_GC_WIRELESS) || (type & SI_WIRELESS_IR)) {
        fn_80044E50(chan, 0);
        CallTypeAndStatusCallback(chan, Type_80498438[chan]);
        return;
    }

    id = (u32)(fn_80044DCC(chan) << 8);

    if (fix && (id & SI_WIRELESS_FIX_ID)) {
        cmdFixDevice[chan] = 0x4E000000 | (id & SI_WIRELESS_ID) | SI_WIRELESS_FIX_ID;
        Type_80498438[chan] = SI_ERROR_BUSY;
        SITransfer(chan, &cmdFixDevice[chan], 3, &Type_80498438[chan], 3, GetTypeCallback, 0);
        return;
    }

    if (type & SI_WIRELESS_FIX_ID) {
        if ((id & SI_WIRELESS_ID) != (type & SI_WIRELESS_ID)) {
            if (!(id & SI_WIRELESS_FIX_ID)) {
                id = type & SI_WIRELESS_ID;
                id |= SI_WIRELESS_FIX_ID;
                fn_80044E50(chan, (u16)((id >> 8) & 0xFFFF));
            }
            cmdFixDevice[chan] = 0x4E000000 | id;
            Type_80498438[chan] = SI_ERROR_BUSY;
            SITransfer(chan, &cmdFixDevice[chan], 3, &Type_80498438[chan], 3, GetTypeCallback, 0);
            return;
        }
    } else if (type & SI_WIRELESS_RECEIVED) {
        id = type & SI_WIRELESS_ID;
        id |= SI_WIRELESS_FIX_ID;
        fn_80044E50(chan, (u16)((id >> 8) & 0xFFFF));
        cmdFixDevice[chan] = 0x4E000000 | id;
        Type_80498438[chan] = SI_ERROR_BUSY;
        SITransfer(chan, &cmdFixDevice[chan], 3, &Type_80498438[chan], 3, GetTypeCallback, 0);
        return;
    } else {
        fn_80044E50(chan, 0);
    }

    CallTypeAndStatusCallback(chan, Type_80498438[chan]);
}
#pragma use_lmw_stmw reset
#pragma dont_inline reset

extern s64 TypeTime_804B99B8[4];
void GetTypeCallback(s32 chan, u32 error, OSContext* context);
#pragma use_lmw_stmw on
u32 SIGetType(s32 chan) {
    static u32 cmdTypeAndStatus;
    BOOL enabled;
    u32 type;
    s64 diff;

    enabled = OSDisableInterrupts();
    type = Type_80498438[chan];
    diff = __OSGetSystemTime() - TypeTime_804B99B8[chan];
    if (Si_80498424.poll & (0x80 >> chan)) {
        if (type != SI_ERROR_NO_RESPONSE) {
            TypeTime_804B99B8[chan] = __OSGetSystemTime();
            OSRestoreInterrupts(enabled);
            return type;
        } else {
            type = Type_80498438[chan] = SI_ERROR_BUSY;
        }
    } else if (diff <= OSMillisecondsToTicks(50) && type != SI_ERROR_NO_RESPONSE) {
        OSRestoreInterrupts(enabled);
        return type;
    } else if (diff <= OSMillisecondsToTicks(75)) {
        Type_80498438[chan] = SI_ERROR_BUSY;
    } else {
        type = Type_80498438[chan] = SI_ERROR_BUSY;
    }
    TypeTime_804B99B8[chan] = __OSGetSystemTime();

    SITransfer(chan, &cmdTypeAndStatus, 1, &Type_80498438[chan], 3, GetTypeCallback, OSMicrosecondsToTicks(65));
    OSRestoreInterrupts(enabled);
    return type;
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset
#pragma dont_inline reset

u32 fn_80075178(s32 chan, SITypeAndStatusCallback callback) {
    BOOL enabled;
    u32 type;
    int i;

    enabled = OSDisableInterrupts();
    type = SIGetType(chan);
    if (Type_80498438[chan] & SI_ERROR_BUSY) {
        for (i = 0; i < 4; i++) {
            if (lbl_804B99F8[chan][i] == callback) {
                break;
            }
            if (lbl_804B99F8[chan][i] == NULL) {
                lbl_804B99F8[chan][i] = callback;
                break;
            }
        }
    } else {
        callback(chan, type);
    }
    OSRestoreInterrupts(enabled);
    return type;
}

u32 fn_800752B4(u32 type) {
    u32 error = type & 0xFF;
    u32 code = type & ~0xFF;

    if (error & SI_ERROR_NO_RESPONSE) {
        return SI_ERROR_NO_RESPONSE;
    }
    if (error & (SI_ERROR_UNKNOWN | 0x4 | 0x2 | 0x1)) {
        return SI_ERROR_UNKNOWN;
    }
    if (error) {
        return SI_ERROR_BUSY;
    }

    if ((code & SI_TYPE_MASK) == SI_TYPE_N64) {
        switch (code & 0xFFFF0000) {
            case SI_N64_CONTROLLER:
            case SI_N64_MIC:
            case SI_N64_KEYBOARD:
            case SI_N64_MOUSE:
            case SI_GBA:
                return code & 0xFFFF0000;
        }
        return SI_ERROR_UNKNOWN;
    }

    if ((code & SI_TYPE_MASK) != SI_TYPE_GC) {
        return SI_ERROR_UNKNOWN;
    }

    switch (code & 0xFFFF0000) {
        case SI_GC_CONTROLLER:
        case SI_GC_STEERING:
            return code & 0xFFFF0000;
    }

    if ((code & 0xFFE00000) == SI_GC_KEYBOARD) {
        return SI_GC_KEYBOARD;
    }

    if ((code & SI_GC_WIRELESS) && !(code & SI_WIRELESS_IR)) {
        if ((code & SI_GC_WAVEBIRD) == SI_GC_WAVEBIRD) {
            return SI_GC_WAVEBIRD;
        }
        if (!(code & SI_WIRELESS_STATE)) {
            return SI_GC_RECEIVER;
        }
    }

    if ((code & SI_GC_CONTROLLER) == SI_GC_CONTROLLER) {
        return SI_GC_CONTROLLER;
    } else {
        return SI_ERROR_UNKNOWN;
    }
}

u32 fn_80075400(s32 chan) {
    return fn_800752B4(SIGetType(chan));
}

volatile u16 __VIRegs[59] : 0xCC002000;
#pragma dont_inline on
void SISetSamplingRate(u32 msec) {
    XY* xy;
    BOOL enabled;

    if (msec > 11) {
        msec = 11;
    }

    enabled = OSDisableInterrupts();
    SamplingRate_8053A790 = msec;

    switch (VIGetTvFormat()) {
        case 0: /* VI_NTSC */
        case 2: /* VI_MPAL */
        case 5: /* VI_EURGB60 */
            xy = XYNTSC_804984F8;
            break;
        case 1: /* VI_PAL */
            xy = lbl_80498528;
            break;
        default:
            OSReport("SISetSamplingRate: unknown TV format. Use default.");
            msec = 0;
            xy = XYNTSC_804984F8;
            break;
    }

    SISetXY((__VIRegs[54] & 1 ? 2u : 1u) * xy[msec].line, xy[msec].count);
    OSRestoreInterrupts(enabled);
}
#pragma dont_inline reset
void fn_80075508(void) {
    SISetSamplingRate(SamplingRate_8053A790);
}

void fn_8007552C(s32 chan) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];

    if (gba->ret != 0) {
        return;
    }
    if (gba->input[0] != 0 || gba->input[1] != 4) {
        gba->ret = 1;
        return;
    }
    gba->status[0] = gba->input[2] & 0x3A;
}

void fn_80075580(void) {
    GBAControlBlock* gba;
    s32 chan;

    for (chan = 0; chan < 4; chan++) {
        gba = &lbl_804B9BA0[chan];
        gba->delay = OSMicrosecondsToTicks(60);
        OSInitThreadQueue(&gba->threadQueue);
        gba->param = &lbl_804B9AA0[chan];
    }

    OSInitAlarm();
    fn_80051D40();

    lbl_8053A798 = FALSE;
    OSRegisterResetFunction(&lbl_80498590);
}

s32 fn_80075624(s32 chan, u8* status, GBACallback callback) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];

    if (gba->callback != NULL) {
        return 2;
    }
    gba->output[0] = 0;
    gba->status = status;
    gba->callback = callback;
    return fn_80076E24(chan, 1, 3, fn_8007552C);
}

s32 fn_80075688(s32 chan, u8* status) {
    s32 ret = fn_80075624(chan, status, fn_80076C60);

    if (ret != 0) {
        return ret;
    }
    return fn_80076C94(chan);
}

s32 fn_80075718(s32 chan, u8* status, GBACallback callback) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];

    if (gba->callback != NULL) {
        return 2;
    }
    gba->output[0] = 0xFF;
    gba->status = status;
    gba->callback = callback;
    return fn_80076E24(chan, 1, 3, fn_8007552C);
}

s32 fn_8007577C(s32 chan, u8* status) {
    s32 ret = fn_80075718(chan, status, fn_80076C60);

    if (ret != 0) {
        return ret;
    }
    return fn_80076C94(chan);
}

BOOL fn_8007580C(BOOL final) {
    lbl_8053A798 = TRUE;
    return TRUE;
}

s64 OSGetTime(void);
#pragma use_lmw_stmw on
s32 fn_8007581C(s32 chan, u8* percent) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    GBABootInfo* bootInfo = &gba->bootInfo;
    BOOL enabled;
    s32 ret;
    u8 progress;
    s64 elapsed;

    enabled = OSDisableInterrupts();
    if (bootInfo->callback != NULL) {
        ret = 2;
        progress = bootInfo->unk_0x34 * 100 / bootInfo->unk_0x64;
        if (bootInfo->begin != 0) {
            elapsed = OSGetTime() - bootInfo->begin;
            if (OSTicksToMilliseconds(elapsed) < 5500) {
                progress = progress * elapsed / OSMillisecondsToTicks((s64)5500);
            }
            if (progress >= 100) {
                progress = 100;
            }
        }
        if (percent != NULL) {
            *percent = progress;
        }
    } else if (gba->callback != NULL) {
        ret = 2;
    } else {
        ret = 0;
    }
    OSRestoreInterrupts(enabled);
    return ret;
}
#pragma use_lmw_stmw reset

s32 fn_8007581C(s32 chan, u8* percent); /* GBAGetProcessStatus */
void fn_80075ACC(s32 chan, s32 ret);
#pragma dont_inline on
#pragma use_lmw_stmw on
s32 fn_80075990(s32 chan, s32 paletteColor, s32 paletteSpeed, u8* programp, s32 length, u8* status,
                GBACallback callback) {
    GBABootInfo* bootInfo = &lbl_804B9BA0[chan].bootInfo;
    u8 percent[4];
    s32 ret;

    if (chan & ~3) {
        return 4;
    }
    if (length == 0 || 0x40000 < length) {
        return 4;
    }
    if (paletteSpeed < -4 || paletteSpeed > 4) {
        return 4;
    }
    if (paletteColor < 0 || paletteColor > 6) {
        return 4;
    }
    if (programp[0xAC] * programp[0xAD] * programp[0xAE] * programp[0xAF] == 0) {
        return 4;
    }

    ret = fn_8007581C(chan, percent);
    if (ret != 0) {
        return ret;
    }

    bootInfo->paletteColor = paletteColor;
    bootInfo->paletteSpeed = paletteSpeed;
    bootInfo->programp = programp;
    bootInfo->length = length;
    bootInfo->status = status;
    bootInfo->callback = callback;
    bootInfo->unk_0x34 = lbl_804985A0[8];

    ret = fn_80075624(chan, bootInfo->status, fn_80075ACC);
    if (ret != 0) {
        bootInfo->callback = NULL;
    }
    return ret;
}
#pragma use_lmw_stmw reset
#pragma dont_inline reset

/* fn_80075718 and fn_80075624 are called, not inlined: other files in the original library */
#pragma dont_inline on
void fn_80075ACC(s32 chan, s32 ret) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    GBABootInfo* bootInfo = &gba->bootInfo;
    GBACallback callback;

    if (ret == 0) {
        ret = fn_80075718(chan, bootInfo->status, fn_80075B74);
    }
    if (ret != 0) {
        bootInfo->begin = 0;
        if (bootInfo->callback != NULL) {
            callback = bootInfo->callback;
            bootInfo->callback = NULL;
            callback(chan, ret);
        }
    }
    gba->ret = ret;
}

void fn_80075B74(s32 chan, s32 ret) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    GBABootInfo* bootInfo = &gba->bootInfo;
    GBACallback callback;

    if (ret == 0 && *bootInfo->status != lbl_804985A0[0x25]) {
        ret = 3;
    }
    if (ret == 0) {
        ret = fn_80075624(chan, bootInfo->status, fn_80075C44);
    }
    if (ret != 0) {
        bootInfo->begin = 0;
        if (bootInfo->callback != NULL) {
            callback = bootInfo->callback;
            bootInfo->callback = NULL;
            callback(chan, ret);
        }
    }
    gba->ret = ret;
}

#pragma dont_inline reset

void fn_80075C44(s32 chan, s32 ret) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    GBABootInfo* bootInfo = &gba->bootInfo;
    GBACallback callback;

    if (ret == 0 && *bootInfo->status != lbl_804985A0[0]) {
        ret = 3;
    }
    if (ret == 0) {
        ret = fn_800768FC(chan, bootInfo->readbuf, bootInfo->status, fn_80075D14);
    }
    if (ret != 0) {
        bootInfo->begin = 0;
        if (bootInfo->callback != NULL) {
            callback = bootInfo->callback;
            bootInfo->callback = NULL;
            callback(chan, ret);
        }
    }
    gba->ret = ret;
}

void fn_80075D14(s32 chan, s32 ret) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    GBABootInfo* bootInfo = &gba->bootInfo;
    GBACallback callback;

    if (ret == 0) {
        fn_80077040(chan, bootInfo->readbuf);
    } else {
        bootInfo->begin = 0;
        if (bootInfo->callback != NULL) {
            callback = bootInfo->callback;
            bootInfo->callback = NULL;
            callback(chan, ret);
        }
    }
    gba->ret = ret;
}

void fn_80075F70(s32 chan, s32 ret);
#pragma dont_inline on
void fn_80075D94(s32 chan, s32 ret) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    GBABootInfo* bootInfo = &gba->bootInfo;
    GBACallback callback;
    s32 headerLength;

    if (ret == 0) {
        bootInfo->keyA = ((GBASecParam*)gba->param)->keyA;
        bootInfo->keyB = ((GBASecParam*)gba->param)->keyB;

        if (bootInfo->readbuf[3] == 0 || bootInfo->readbuf[2] == 0 ||
            (bootInfo->keyA & (lbl_804985A0[5] << 9)) == 0 || bootInfo->readbuf[1] == 0 ||
            bootInfo->keyA >> 15 == 0 || bootInfo->readbuf[0] == 0) {
            ret = 3;
        } else {
            bootInfo->i = ~lbl_804985A0[0x24] & (bootInfo->length + lbl_804985A0[0x24]);
            headerLength = lbl_804985A0[0x14] << lbl_804985A0[0x21];
            if (bootInfo->i < headerLength) {
                bootInfo->i = headerLength;
            }
            bootInfo->unk_0x64 = bootInfo->i;
            bootInfo->i -= headerLength;
            bootInfo->i >>= lbl_804985A0[0x20];

            bootInfo->unk_0x1C[0] = bootInfo->keyB;
            bootInfo->unk_0x1C[1] = bootInfo->keyB >> 8;
            bootInfo->unk_0x1C[3] = bootInfo->keyB >> 24;
            bootInfo->unk_0x1C[2] = bootInfo->keyB >> 16;

            bootInfo->unk_0x38 = (lbl_804985A0[0x26] + 1) << lbl_804985A0[0x22];
            bootInfo->unk_0x34 = lbl_804985A0[8];
            bootInfo->begin = OSGetTime();
            bootInfo->unk_0x30 = 1;
            ret = fn_80076A2C(chan, bootInfo->unk_0x1C, bootInfo->status, fn_80075F70);
        }
    }
    if (ret != 0) {
        bootInfo->begin = 0;
        if (bootInfo->callback != NULL) {
            callback = bootInfo->callback;
            bootInfo->callback = NULL;
            callback(chan, ret);
        }
    }
    gba->ret = ret;
}
#pragma dont_inline reset

#pragma dont_inline on
void fn_80076408(s32 chan, s32 ret) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    GBABootInfo* bootInfo = &gba->bootInfo;
    GBACallback callback;

    if (ret == 0) {
        for (bootInfo->i = 0x21; bootInfo->i < 0x24; bootInfo->i++) {
            ret = ((bootInfo->readbuf[3] ^ (bootInfo->dummyWord[lbl_804985A0[bootInfo->i]] >> 24)) |
                   (bootInfo->readbuf[2] ^ (bootInfo->dummyWord[lbl_804985A0[bootInfo->i]] >> 16)) |
                   (bootInfo->readbuf[1] ^ (bootInfo->dummyWord[lbl_804985A0[bootInfo->i]] >> 8)) |
                   (bootInfo->readbuf[0] ^ bootInfo->dummyWord[lbl_804985A0[bootInfo->i]])) << 24;
            if (ret == 0) {
                break;
            }
        }
        if (ret != 0) {
            ret = 3;
        } else {
            bootInfo->start = OSGetTick();
            ret = fn_80075624(chan, bootInfo->status, fn_8007657C);
        }
    }
    if (ret != 0) {
        bootInfo->begin = 0;
        if (bootInfo->callback != NULL) {
            callback = bootInfo->callback;
            bootInfo->callback = NULL;
            callback(chan, ret);
        }
    }
    gba->ret = ret;
}
#pragma dont_inline reset

u32 OSGetTick(void);
s64 fn_80076E98(s32 chan, s64 delay);
void fn_800766D8(s32 chan, s32 ret);
#pragma dont_inline on
void fn_8007657C(s32 chan, s32 ret) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    GBABootInfo* bootInfo = &gba->bootInfo;
    GBACallback callback;

    if (ret == 0) {
        if (OSSecondsToTicks(10) <= OSGetTick() - bootInfo->start) {
            ret = 3;
        } else if (*bootInfo->status & 0x32) {
            ret = 3;
        } else if (*bootInfo->status != 8) {
            ret = fn_80075624(chan, bootInfo->status, fn_8007657C);
        } else {
            fn_80076E98(chan, OSMillisecondsToTicks(8));
            ret = fn_800768FC(chan, bootInfo->readbuf, bootInfo->status, fn_800766D8);
            fn_80076E98(chan, OSMicrosecondsToTicks(60));
        }
    }
    if (ret != 0) {
        bootInfo->begin = 0;
        if (bootInfo->callback != NULL) {
            callback = bootInfo->callback;
            bootInfo->callback = NULL;
            callback(chan, ret);
        }
    }
    gba->ret = ret;
}
#pragma dont_inline reset

void fn_800766D8(s32 chan, s32 ret) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    GBABootInfo* bootInfo = &gba->bootInfo;
    GBACallback callback;

    if (ret == 0) {
        if (((bootInfo->readbuf[3] ^ (bootInfo->initialCode >> 24)) |
             (bootInfo->readbuf[2] ^ (bootInfo->initialCode >> 16)) |
             (bootInfo->readbuf[1] ^ (bootInfo->initialCode >> 8)) |
             (bootInfo->readbuf[0] ^ bootInfo->initialCode)) << 24 != 0) {
            ret = 3;
        } else {
            ret = fn_80076A2C(chan, bootInfo->readbuf, bootInfo->status, fn_800767D4);
        }
    }
    if (ret != 0) {
        bootInfo->begin = 0;
        if (bootInfo->callback != NULL) {
            callback = bootInfo->callback;
            bootInfo->callback = NULL;
            callback(chan, ret);
        }
    }
    gba->ret = ret;
}

void fn_800767D4(s32 chan, s32 ret) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    GBABootInfo* bootInfo = &gba->bootInfo;
    GBACallback callback;

    if (ret == 0) {
        *bootInfo->status = 0;
    }
    bootInfo->begin = 0;
    if (bootInfo->callback != NULL) {
        callback = bootInfo->callback;
        bootInfo->callback = NULL;
        callback(chan, ret);
    }
    gba->ret = ret;
}

s32 fn_80076854(s32 chan, s32 paletteColor, s32 paletteSpeed, u8* programp, s32 length, u8* status) {
    s32 ret = fn_80075990(chan, paletteColor, paletteSpeed, programp, length, status, fn_80076C60);

    if (ret != 0) {
        return ret;
    }
    return fn_80076C94(chan);
}

void fn_8007689C(s32 chan) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];

    if (gba->ret != 0) {
        return;
    }
    memcpy(gba->ptr, gba->input, 4);
    gba->status[0] = gba->input[4] & 0x3A;
}

s32 fn_800768FC(s32 chan, u8* dst, u8* status, GBACallback callback) {
    return GBAReadAsync(chan, dst, status, callback);
}

s32 fn_80076968(s32 chan, u8* dst, u8* status) {
    s32 ret = GBAReadAsync(chan, dst, status, fn_80076C60);

    if (ret != 0) {
        return ret;
    }
    return fn_80076C94(chan);
}

void fn_800769FC(s32 chan) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];

    if (gba->ret != 0) {
        return;
    }
    gba->status[0] = gba->input[0] & 0x3A;
}

#pragma use_lmw_stmw on
s32 fn_80076A2C(s32 chan, u8* src, u8* status, GBACallback callback) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];

    if (gba->callback != NULL) {
        return 2;
    }
    gba->output[0] = 0x15;
    memcpy(&gba->output[1], src, 4);
    gba->ptr = src;
    gba->status = status;
    gba->callback = callback;
    return fn_80076E24(chan, 5, 1, fn_800769FC);
}
#pragma use_lmw_stmw reset

s32 fn_80076AC0(s32 chan, u8* src, u8* status) {
    s32 ret = fn_80076A2C(chan, src, status, fn_80076C60);

    if (ret != 0) {
        return ret;
    }
    return fn_80076C94(chan);
}

void fn_80076B84(s32 chan, u32 sr, OSContext* context) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    OSContext exceptionContext;
    GBACallback callback;
    void (*proc)(s32 chan);

    if (lbl_8053A798) {
        return;
    }

    if (sr & 0xF) {
        gba->ret = 1;
    } else {
        gba->ret = 0;
    }

    if (gba->proc != NULL) {
        proc = gba->proc;
        gba->proc = NULL;
        proc(chan);
    }

    if (gba->callback != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        callback = gba->callback;
        gba->callback = NULL;
        callback(chan, gba->ret);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

void fn_80076C60(s32 chan, s32 ret) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];

    fn_80046228(&gba->threadQueue);
}

s32 fn_80076C94(s32 chan) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    BOOL enabled;
    s32 ret;

    enabled = OSDisableInterrupts();
    while (gba->callback != NULL) {
        fn_8004613C(&gba->threadQueue);
    }
    ret = gba->ret;
    OSRestoreInterrupts(enabled);
    return ret;
}

extern OSContext* fn_80041848(void); /* OSGetCurrentContext */
extern void __OSReschedule(void);
extern BOOL SITransfer(s32 chan, void* output, u32 outputBytes, void* input, u32 inputBytes, void (*callback)(s32 chan, u32 sr, OSContext* context), s64 delay);
void fn_80076D00(s32 chan, u32 type) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    OSContext exceptionContext;
    OSContext* context;
    GBACallback callback;
    void (*proc)(s32 chan);

    if (lbl_8053A798) {
        return;
    }

    if ((type & 0xFF) != 0 || (type & 0xFFFF0000) != 0x00040000) {
        gba->ret = 1;
    } else {
        if (SITransfer(chan, gba->output, gba->unk_0x0C, gba->input, gba->unk_0x10, fn_80076B84, gba->delay)) {
            return;
        }
        gba->ret = 2;
    }

    if (gba->proc != NULL) {
        proc = gba->proc;
        gba->proc = NULL;
        proc(chan);
    }

    if (gba->callback != NULL) {
        context = fn_80041848();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        callback = gba->callback;
        gba->callback = NULL;
        callback(chan, gba->ret);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
        __OSReschedule();
    }
}

s32 fn_80076E24(s32 chan, s32 outputBytes, s32 inputBytes, void (*proc)(s32 chan)) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    BOOL enabled;

    enabled = OSDisableInterrupts();
    gba->proc = proc;
    gba->unk_0x0C = outputBytes;
    gba->unk_0x10 = inputBytes;
    fn_80075178(chan, fn_80076D00);
    OSRestoreInterrupts(enabled);
    return 0;
}

s64 fn_80076E98(s32 chan, s64 delay) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    s64 oldDelay = gba->delay;

    gba->delay = delay;
    return oldDelay;
}

void fn_80076EBC(void* task) {
    s32 chan = GBATaskToChan(task);
    GBAControlBlock* gba = &lbl_804B9BA0[chan];

    fn_80051CEC(0xABBA0000);
    while (fn_80051CB4()) {
    }
    fn_80051CEC((u32)gba->param);
    while (fn_80051CB4()) {
    }
}

void fn_80076F98(void* task) {
    s32 chan = GBATaskToChan(task);

    fn_80075D94(chan, 0);
}

void fn_80077040(s32 chan, u8* readbuf) {
    GBAControlBlock* gba = &lbl_804B9BA0[chan];
    GBABootInfo* bootInfo = &gba->bootInfo;
    GBASecParam* param = gba->param;
    DSPTaskInfo* task;

    memcpy(param->readbuf, readbuf, sizeof(param->readbuf));
    param->paletteColor = bootInfo->paletteColor;
    param->paletteSpeed = bootInfo->paletteSpeed;
    param->length = bootInfo->length;
    param->out = &param->keyA;
    DCInvalidateRange(&param->keyA, 0x20);
    DCFlushRange(param, 0x20);

    task = (DSPTaskInfo*)gba->task;
    task->priority = 0xFF;
    task->iram_mmem_addr = (u16*)((u32)lbl_804985D0 + 0x80000000); /* OSCachedToPhysical */
    task->iram_length = 0x380;
    task->iram_addr = 0;
    task->dsp_init_vector = 0x10;
    task->init_cb = fn_80076EBC;
    task->res_cb = NULL;
    task->done_cb = fn_80076F98;
    task->req_cb = NULL;
    fn_8003A040(task);
}

void fn_80077124(void) {

}

void fn_80077128(void) {

}

void fn_8007712C(void) {

}

void fn_80077130(void) {

}

TCResource* fn_80077134(TCResource* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804989E4;
        if (self != NULL) {
            self->vtable = lbl_804989F8;
            if (self != NULL) {
                fn_80087868(self, 0);
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
#pragma auto_inline off /* TProcessor, a separate file, calls it */
extern "C" TResource* fn_800771A8(TResourceLinkList* self, u16 groupID) {
    TResourceContainerEnumerator enumerator(*self);

    while (enumerator) {
        TResource* resource = &*enumerator;

        if (groupID == ((const TResourceInfoBlock*)resource->mInfo)->mGroupID) {
            return resource;
        }
    }
    return 0;
}
#pragma auto_inline reset
#pragma cplusplus reset

TResource* fn_8007722C(TCResource* self) {
    TResource* resource = fn_80084370(sizeof(TResource));

    if (resource != NULL) {
        resource->mNode.mNext = NULL;
        resource->mNode.mPrev = NULL;
        resource->mHeader = NULL;
        resource->mInfo = NULL;
        resource->mData = NULL;
        resource->mStringAttribute = NULL;
        resource->mMessageID = NULL;
    }
    return resource;
}

void fn_80077278(TCResource* self, TResource* resource) {
    dtor_80084580(resource);
}

TResourceContainer* fn_8007729C(TResourceContainer* self) {
    self->mEncodingType = 0;
    self->mIsLeadByte = NULL;
    self->mResources.mNode.mNext = NULL;
    self->mResources.mNode.mPrev = NULL;
    self->mResources.mCount = 0;
    self->mResources.mNode.mNext = &self->mResources.mNode;
    self->mResources.mNode.mPrev = &self->mResources.mNode;
    self->mResources.vtable = lbl_804989F8;
    self->mResources.vtable = lbl_804989E4;
    self->unk_0x18 = 0;
    self->unk_0x1C = 0;
    return self;
}

s32 fn_800772E4(void) {
    return 0;
}

s32 fn_800772EC(void) {
    return 1;
}

BOOL fn_800772F4(int c) {
    return (c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC);
}

void fn_80077324(TParseResource* self, TResourceContainer* container) {
    self->vtable = lbl_804989D0;
    self->vtable = lbl_804989BC;
    self->mContainer = container;
    self->mResource = NULL;
}

extern void* lbl_804989BC[];
void* fn_80087714(void* self, s16 flag);
void* dtor_8007734C(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_804989BC;
        fn_80087714(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" BOOL fn_800773AC(TParseResource* self, const void** data, u32* blockNum, u32 flags) {
    TResourceHeader* header = (TResourceHeader*)*data;

    *data = header + 1;
    *blockNum = header->mBlockNum;
    if (fn_8006AEE4(header, lbl_8053B6B8, sizeof(lbl_8053B6B8)) != 0) {
        return FALSE;
    }
    if (header->mType != 'bmg1') {
        return FALSE;
    }
    u8 encoding = header->unk_0x10[0];
    if (encoding != 0) {
        if (!TResourceContainer_isEncodingSettable(self->mContainer, encoding)) {
            return FALSE;
        }
        TResourceContainer_setEncoding(self->mContainer, encoding);
    }
    if (flags & 0x10) {
        return TRUE;
    }
    TResourceLinkList_factory& resources = *(TResourceLinkList_factory*)&self->mContainer->mResources;
    self->mResource = resources.do_create();
    if (self->mResource == 0) {
        return (flags >> 5) & 1;
    }
    resources.Push_back(self->mResource);
    self->mResource->mHeader = header;
    return TRUE;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" BOOL fn_80077538(TParseResource* self, const void** data, u32* size, u32 flags) {
    const TResourceBlock* block = (const TResourceBlock*)*data;

    *data = (const u8*)block + block->mSize;
    *size = block->mSize;
    TResourceLinkList_factory& resources = *(TResourceLinkList_factory*)&self->mContainer->mResources;
    switch (block->mType) {
        case 'INF1':
            self->mResource->mInfo = block;
            break;
        case 'DAT1': {
            self->mResource->mData = block + 1;
            u16 groupID = TResource_getGroupID(self->mResource);
            if (flags & 0x80) {
                /* the new resource replaces the older ones of its group */
                TResourceLinkList::iterator it = resources.begin();
                while (&*it != self->mResource) {
                    if (groupID != TResource_getGroupID(&*it)) {
                        ++it;
                    } else {
                        it = resources.Erase_destroy(&*it);
                    }
                }
            }
            break;
        }
        case 'STR1':
            self->mResource->mStringAttribute = block + 1;
            break;
        case 'MID1':
            self->mResource->mMessageID = block;
            break;
        default:
            if (!(flags & 0x40)) {
                return FALSE;
            }
            break;
    }
    return TRUE;
}
#pragma cplusplus reset

TParseColor* fn_800776B4(TParseColor* self, TResourceContainer* container) {
    self->vtable = lbl_804989D0;
    self->vtable = lbl_804989A8;
    self->mContainer = container;
    return self;
}

extern void* lbl_804989A8[];
void* dtor_800776D4(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_804989A8;
        fn_80087714(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

BOOL fn_80077734(TParseColor* self, const void** data, u32* blockNum, u32 flags) {
    const TResourceHeader* header = *data;
    TResourceContainer* container;

    *data = header + 1;
    *blockNum = header->mBlockNum;
    if (fn_8006AEE4(header->mSignature, lbl_8053B6BC, sizeof(header->mSignature)) != 0) {
        return FALSE;
    }
    if (header->mType != 'bmc1') {
        return FALSE;
    }
    container = self->mContainer;
    if (container->unk_0x18 != NULL && !(flags & 0x20)) {
        return FALSE;
    }
    TResourceContainer_setColorHeader(container, header);
    return TRUE;
}

BOOL fn_800777F0(TParseColor* self, const void** data, u32* size, u32 flags) {
    const TResourceBlock* block = *data;
    TResourceContainer* container;

    *data = (const u8*)block + block->mSize;
    *size = block->mSize;
    container = self->mContainer;
    switch (block->mType) {
        case 'CLT1':
            container->unk_0x1C = block;
            break;
        default:
            if (!(flags & 0x10)) {
                return FALSE;
            }
            break;
    }
    return TRUE;
}

extern u8 lbl_80498B00[];
void* fn_80077844(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80498B00;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_8007788C(void) {
    return 0;
}

extern u8 lbl_80498AB8[];
void* fn_80077894(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80498AB8;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
#pragma auto_inline off /* TControl, a separate file, calls it */
extern "C" void fn_800778DC(TProcessor* self) {
    self->mCurrent = 0;
    self->clearStack();
    self->mOnEnd = fn_80077E68;
    self->do_reset(0);
    self->unkVirtual_0x0C();
}

#pragma cplusplus on
#pragma auto_inline off
extern "C" TResource* fn_80077944(const TProcessor* self, u16 groupID) {
    return ((TProcessor*)self)->getResource_groupID(groupID);
}
#pragma auto_inline reset
#pragma cplusplus reset

#pragma auto_inline reset
#pragma cplusplus reset

void fn_800779C4(void) {

}

void fn_800779C8(void) {

}

void fn_800779CC(void) {

}

void fn_800779D0(void) {

}

s32 fn_800779D4(void) {
    return 0;
}

s32 fn_800779DC(void) {
    return 0;
}

void fn_800779E4(void) {

}

void fn_800779E8(void) {

}

void fn_800779EC(void) {

}

void fn_800779F0(void) {

}

s32 fn_800779F4(void) {
    return 1;
}

#pragma cplusplus on
extern "C" void fn_800779FC(TProcessor* self, u32 tag, const void* data, u32 size) {
    u16 code = tag;

    switch ((tag >> 16) & 0xFF) {
        case 0xFF:
            if (!self->do_systemTagCode(code, data, size)) {
                self->do_systemTagCode_(code, data, size);
            }
            break;
        case 0xFE:
            self->callText(self->getReference()->do_word(code));
            break;
        case 0xFD:
            self->callText(fn_80077C3C(self, code));
            break;
        case 0xF6:
            TProcessor_selectBegin(self, fn_80077FD4, data, (const char*)data + size, code);
            break;
        case 0xF5:
            TProcessor_selectBegin(self, fn_80077FF0, data, (const char*)data + size, code);
            break;
    }
}
#pragma cplusplus reset

extern u8 lbl_80498A58[];

#pragma cplusplus on
extern "C" const char* fn_80077D5C(TProcessor* self, u32 code);
extern "C" const char* fn_80077D7C(TProcessor* self, u32 code); /* getMessageText_messageCode */

/* text of a message in the cached resource */
extern "C" const char* fn_80077C3C(TProcessor* self, u16 index) {
    const TResource* resource = self->getResourceCache();
    const TResourceInfoBlock* info = (const TResourceInfoBlock*)resource->mInfo;
    const u32* entry;

    if (index < info->mEntryNum) {
        entry = (const u32*)(TResourceInfoBlock_getContent(info) + index * info->mEntrySize);
    } else {
        entry = 0;
    }
    if (entry == 0) {
        return 0;
    }
    return TResource_getMessageText(resource, entry);
}

#pragma auto_inline off
extern "C" void fn_80077C8C(TProcessor* self, u16 code, const void* data, u32 size) {
    switch (code) {
        case 4:
            self->callText(self->getReference()->do_word(*(const u32*)data));
            break;
        case 5:
            self->callText(fn_80077D5C(self, *(const u32*)data));
            break;
    }
}
#pragma auto_inline reset

extern "C" const char* fn_80077D5C(TProcessor* self, u32 code) {
    return fn_80077D7C(self, code);
}

extern "C" const char* fn_80077D7C(TProcessor* self, u32 code) {
    const TResource* resource = self->getResource_groupID(code >> 16);
    const u32* entry = resource == 0 ? 0 : TResource_getMessageEntry(resource, code);

    if (entry == 0) {
        return 0;
    }
    return TResource_getMessageText(self->getResourceCache(), entry);
}

extern "C" TProcessResult fn_80077E68(TProcessor* self) {
    if (!self->isStackEmpty()) {
        self->popCurrent();
        return TRUE;
    }
    self->unkVirtual_0x3C();
    self->unkVirtual_0x14();
    return FALSE;
}

/* process_onSelect_: a choice's text has ended */
extern "C" TProcessResult fn_80077EE8(TProcessor* self) {
    self->mSelectRest--;
    if (self->mSelectRest != 0) {
        self->popCurrent();
        self->pushCurrent(self->mSelectNext(self));
        self->unkVirtual_0x2C();
        return TRUE;
    }
    self->mOnEnd = fn_80077E68;
    self->popCurrent();
    self->unkVirtual_0x28();
    return TRUE;
}

/* next choice, 16-bit offsets */
extern "C" const char* fn_80077FD4(TProcessor* self) {
    u32 value;
    const u16* offset = (const u16*)self->mSelectOffset;

    value = *offset;
    self->mSelectOffset = offset + 1;
    return self->mSelectBase + value;
}

/* next choice, 32-bit offsets */
extern "C" const char* fn_80077FF0(TProcessor* self) {
    u32 value;
    const u32* offset = (const u32*)self->mSelectOffset;

    value = *offset;
    self->mSelectOffset = offset + 1;
    return self->mSelectBase + value;
}

/* TProcessor's constructor */
static inline void TProcessor_construct(TProcessor* self, void* reference) {
    *(u8**)self = lbl_80498AB8;
    self->setReference((const TReference*)reference);
    self->mCurrent = 0;
    self->clearStack();
    self->mOnEnd = fn_80077E68;
}

/* TSequenceProcessor's constructor */
extern "C" TSequenceProcessor* fn_8007800C(TSequenceProcessor* self, void* reference, void* control) {
    TProcessor_construct(self, reference);
    *(u8**)self = lbl_80498A58;
    self->mControl = control;
    self->mStatus = 0;
    return self;
}
#pragma cplusplus reset

HandlerTable* fn_80078050(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80498A58;
        if (self != NULL) {
            self->vtable = lbl_80498AB8;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma auto_inline off /* TControl, a separate file, calls it */
extern "C" const char* fn_800780AC(TSequenceProcessor* self, const char* end) {
    do {
        switch (self->mStatus) {
            case 0:
            case 1:
            case 2:
                break;
            case 3: {
                if (!fn_8007836C(self)) {
                    return self->mCurrent;
                }
                self->mStatus = 2;
                const void* entry = self->mJump(self);
                if (entry != 0) {
                    fn_80078398(self, entry, ((TControl*)self->mControl)->unk_0x18);
                }
                break;
            }
            case 4: {
                u32 index = fn_80078420(self);
                if (index > 0x7FFFFFFF) {
                    switch ((s32)index) {
                        case -1:
                            return self->mCurrent;
                        case -2:
                            self->mStatus = 2;
                            break;
                    }
                } else {
                    self->mStatus = 2;
                    if (index < self->mBranchNum) {
                        const void* entry = self->mBranch(self, index);
                        if (entry != 0) {
                            fn_8007844C(self, entry, ((TControl*)self->mControl)->unk_0x18);
                        }
                    }
                }
                break;
            }
        }

        if (self->mCurrent == end) {
            self->unkVirtual_0x3C();
            self->unkVirtual_0x14();
            return 0;
        }
        if (!fn_80078340(self)) {
            return self->mCurrent;
        }
    } while (self->processCharacter());
    return 0;
}
#pragma pop

#pragma cplusplus on
extern "C" bool fn_80078340(TProcessor* self) {
    return self->do_isReady();
}

extern "C" bool fn_8007836C(TProcessor* self) {
    return self->do_jump_isReady();
}

extern "C" void fn_80078398(TProcessor* self, const void* entry, const char* text) {
    self->mCurrent = text;
    self->clearStack();
    self->mOnEnd = fn_80077E68;
    self->do_reset(text);
    self->do_begin(entry, text);
}

extern "C" u32 fn_80078420(TProcessor* self) {
    return self->do_branch_queryResult();
}

#pragma cplusplus on
extern "C" void fn_8007844C(TSequenceProcessor* self, const void* entry, const char* text) {
    self->mCurrent = text;
    self->clearStack();
    self->mOnEnd = fn_80077E68;
    self->do_reset(text);
    self->do_begin_sequence(entry, text);
}
#pragma cplusplus reset

#pragma cplusplus reset

s32 fn_800784D4(void) {
    return 1;
}

s32 fn_800784DC(void) {
    return 1;
}

void fn_800784E4(void) {

}

void fn_800784E8(void) {

}

s32 fn_800784EC(void) {
    return -2;
}

void fn_800784F4(void) {

}

#pragma cplusplus on
extern "C" void fn_800784F8(TSequenceProcessor* self, const void* target) {
    self->mStatus = 0;
    if (target != NULL) {
        self->mStatus = 2;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_80078514(TSequenceProcessor* self) {
    return self->mStatus == 0;
}
#pragma cplusplus reset

void fn_80078524(void) {

}

void fn_80078528(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x3C) = 1;
}

#pragma cplusplus on
extern "C" const char* fn_800786D8(TSequenceProcessor* self);
extern "C" const char* fn_800787A8(TSequenceProcessor* self, u32 index);
extern "C" const char* fn_80078818(TSequenceProcessor* self, u32 index);
extern "C" void fn_80078534(TSequenceProcessor* self, u32 tag, const void* data, u32 size) {
    u16 code = tag;
    const u16* targets;
    u32 num;

    switch ((tag >> 16) & 0xFF) {
        case 0xFC:
            self->mStatus = 3;
            self->setJump(fn_800786D8, code);
            break;
        case 0xFB:
            self->setBranch(fn_800787A8, data, code);
            break;
        case 0xFA:
            self->setBranch(fn_80078818, data, code);
            break;
        case 0xF9:
            self->branchQuery(code);
            break;
        case 0xF8:
            targets = (const u16*)data + 1;
            num = *(const u16*)data;
            self->setBranch(fn_800787A8, targets, num);
            self->branchQuery(code);
            break;
        case 0xF7:
            targets = (const u16*)data + 1;
            num = *(const u16*)data;
            self->setBranch(fn_80078818, targets, num);
            self->branchQuery(code);
            break;
        default:
            fn_800779FC(self, tag, data, size);
            break;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80078674(TSequenceProcessor* self, u16 code, const void* data, u32 size) {
    switch (code) {
        case 6:
            self->mStatus = 3;
            self->setJump(fn_80078744, *(const u32*)data);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
            break;
        default:
            fn_80077C8C(self, code, data, size);
            break;
    }
}

#pragma cplusplus on
extern "C" const char* fn_800786D8(TSequenceProcessor* self) {
    const TResource* resource = self->getResourceCache();

    return TSequenceProcessor_getEntry(self, ((const TResourceInfoBlock*)resource->mInfo)->mGroupID,
                                       self->mJumpTarget);
}
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus on

#pragma cplusplus on
extern "C" const char* fn_80078744(TSequenceProcessor* self) {
    return TSequenceProcessor_getEntry_code(self, self->mJumpTarget);
}

#pragma cplusplus on
extern "C" const char* fn_800787A8(TSequenceProcessor* self, u32 index) {
    const TResource* resource = self->getResourceCache();

    return TSequenceProcessor_getEntry(self, ((const TResourceInfoBlock*)resource->mInfo)->mGroupID,
                                       ((const u16*)self->mJumpTarget)[index]);
}
#pragma cplusplus reset
extern "C" const char* fn_80078818(TSequenceProcessor* self, u32 index) {
    return TSequenceProcessor_getEntry_code(self, ((const u32*)self->mJumpTarget)[index]);
}

#pragma cplusplus on
extern "C" void fn_80078884(TProcessor* self, void* reference) {
    TProcessor_construct(self, reference);
    *(u8**)self = lbl_80498A10;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

extern u8 lbl_80498A10[];
HandlerTable* dtor_800788C0(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80498A10;
        if (self != NULL) {
            self->vtable = lbl_80498AB8;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma auto_inline off /* TControl, a separate file, calls it */
/* TRenderingProcessor: process */
extern "C" const char* fn_8007891C(TProcessor* self, const char* end) {
    do {
        if (self->mCurrent == end) {
            self->unkVirtual_0x3C();
            self->unkVirtual_0x14();
            return 0;
        }
    } while (self->processCharacter());
    return 0;
}
#pragma pop

void fn_80078AA4(void) {

}

void fn_80078AA8(void) {

}

extern u8 lbl_80498B10[];

#pragma cplusplus on
/* TRenderingProcessor: tags 0xF7-0xFC are ignored */
extern "C" void fn_80078AAC(TProcessor* self, u32 tag, const void* data, u32 size) {
    switch ((u8)(tag >> 16)) {
        case 0xF7:
        case 0xF8:
        case 0xF9:
        case 0xFA:
        case 0xFB:
        case 0xFC:
            break;
        default:
            fn_800779FC(self, tag, data, size);
            break;
    }
}

/* TRenderingProcessor: do_systemTagCode */
extern "C" void fn_80078AE0(TProcessor* self, u16 code, const void* data, u32 size) {
    switch (code) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 6:
            break;
        default:
            fn_80077C8C(self, code, data, size);
            break;
    }
}

/* TControl's constructor */
extern "C" TControl* fn_80078B20(TControl* self) {
    self->vtable = lbl_80498B10;
    self->mSequenceProcessor = 0;
    self->mRenderingProcessor = 0;
    self->mMessageCode = 0xFFFF;
    self->mMessageIndex = 0xFFFF;
    self->unk_0x10 = NULL;
    self->unk_0x14 = NULL;
    self->unk_0x18 = 0;
    self->unk_0x1C = NULL;
    self->unk_0x20 = 0;
    self->clearStack();
    return self;
}
#pragma cplusplus reset

void* fn_80078B64(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80498B10;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
/* TControl::reset */
extern "C" void fn_80078BAC(TControl* self) {
    self->unk_0x14 = NULL;
    self->unk_0x18 = 0;
    self->unk_0x1C = NULL;
    self->unk_0x20 = 0;
    self->clearStack();
    if (self->mSequenceProcessor != NULL) {
        fn_800778DC(self->mSequenceProcessor);
    }
    if (self->mRenderingProcessor != NULL) {
        fn_800778DC(self->mRenderingProcessor);
    }
}

/* TControl: runs the sequence processor, false at the end of the message */
extern "C" bool fn_80078C0C(TControl* self) {
    if (!TControl_isReady_update(self)) {
        return false;
    }
    self->unk_0x1C = (void*)fn_800780AC((TSequenceProcessor*)self->mSequenceProcessor, 0);
    if (self->unk_0x1C == 0) {
        self->unk_0x18 = 0;
        return false;
    }
    return true;
}

extern "C" void fn_80078C94(TControl* self) {
    const char* text = self->unk_0x20;
    bool isReady = text != 0 && self->mRenderingProcessor != 0;
    if (isReady) {
        TProcessor_setBegin(self->mRenderingProcessor, (TResource*)self->unk_0x10, self->unk_0x14, text);
        self->mRenderingProcessor->mStack = self->unk_0x24;
        fn_8007891C(self->mRenderingProcessor, (const char*)self->unk_0x1C);
    }
}

extern "C" bool fn_80078E30(TControl* self, u16 groupID, u16 index) {
    if (!fn_80078F4C(self, TControl_getProcessor(self), groupID, index)) {
        return false;
    }

    const char* text = self->unk_0x18;
    bool isReady = text != 0 && self->mSequenceProcessor != 0;
    if (isReady) {
        TProcessor_setBegin(self->mSequenceProcessor, (TResource*)self->unk_0x10, self->unk_0x14, text);
    }
    return true;
}

/* TControl::setMessageCode_inSequence_ */
extern "C" bool fn_80078F4C(TControl* self, const TProcessor* processor, u16 groupID, u16 index) {
    self->unk_0x14 = (void*)TProcessor_getMessageEntry(processor, groupID, index);
    if (self->unk_0x14 == 0) {
        return false;
    }
    self->mMessageCode = groupID;
    self->mMessageIndex = index;
    self->unk_0x10 = processor->getResourceCache();
    self->unk_0x18 = (char*)TResource_getMessageText((const TResource*)self->unk_0x10, (const u32*)self->unk_0x14);
    self->unk_0x20 = self->unk_0x18;
    self->clearStack();
    return true;
}
#pragma cplusplus reset

s32 fn_80079034(void) {
    return 1;
}

void fn_8007903C(void) {

}

void fn_80079040(void) {

}

extern u8 lbl_80498B20[];
void* fn_80079044(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80498B20;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8007908C(void) {

}

s32 fn_80079090(void) {
    return 0;
}

s32 fn_80079098(void) {
    return 0;
}

f32 fn_800790A0(void) {
    extern f32 lbl_8053B6C0;
    return lbl_8053B6C0;
}

#pragma use_lmw_stmw on
JKRAram* fn_800790A8(u32 audioSize, u32 graphSize, s32 streamPriority, s32 decompPriority, s32 aramPriority) {
    if (lbl_8053A7A0 == NULL) {
        JKRAram* aram = (JKRAram*)fn_8008440C(sizeof(JKRAram), lbl_8053A8A8, 0);

        if (aram != NULL) {
            aram = fn_8007913C(aram, audioSize, graphSize, aramPriority);
        }
        lbl_8053A7A0 = aram;
    }
    fn_8007B694(streamPriority);
    fn_8007E034(decompPriority);
    fn_80045D44(lbl_8053A7A0->mThread.mThreadRecord);
    return lbl_8053A7A0;
}

JKRThread* fn_80085474(JKRThread* self, u32 stackSize, s32 messageCount, s32 priority); /* JKRThread's constructor */
u32 fn_8004FFB0(u32* stackIndexAddr, u32 numEntries);                                    /* ARInit */
void fn_80051AE8(void);                                                                  /* ARQInit */
u32 fn_80050074(void);                                                                   /* ARGetSize */
u32 fn_8004FF48(u32 length);                                                             /* ARAlloc */
JKRAramHeap* fn_8007AEB0(JKRAramHeap* self, u32 address, u32 size);                      /* JKRAramHeap's constructor */
JKRAram* fn_8007913C(JKRAram* self, u32 audioSize, u32 graphSize, s32 priority) {
    u32 aramBase;
    u32 aramSize;
    JKRAramHeap* heap;

    fn_80085474(&self->mThread, 0x4000, 0x10, priority);
    self->mThread.vtable = lbl_80498B80;
    aramBase = fn_8004FFB0(self->mStackArray, 3);
    fn_80051AE8();
    aramSize = fn_80050074();

    self->mAudioMemorySize = audioSize;
    if (graphSize == 0xFFFFFFFF) {
        self->mGraphMemorySize = aramSize - audioSize - aramBase;
        self->mUserMemorySize = 0;
    } else {
        self->mGraphMemorySize = graphSize;
        self->mUserMemorySize = aramSize - (audioSize + graphSize) - aramBase;
    }

    self->mAudioMemoryPtr = fn_8004FF48(self->mAudioMemorySize);
    self->mGraphMemoryPtr = fn_8004FF48(self->mGraphMemorySize);
    if (self->mUserMemorySize != 0) {
        self->mUserMemoryPtr = fn_8004FF48(self->mUserMemorySize);
    } else {
        self->mUserMemoryPtr = 0;
    }

    heap = (JKRAramHeap*)fn_8008440C(0x44, lbl_8053A8A8, 0);
    if (heap != NULL) {
        heap = fn_8007AEB0(heap, self->mGraphMemoryPtr, self->mGraphMemorySize);
    }
    self->mAramHeap = heap;
    return self;
}

#pragma cplusplus on
extern "C" JKRAram* fn_80079258(JKRAram* self, s16 shouldDelete) {
    if (self != NULL) {
        self->mThread.vtable = lbl_80498B80;
        lbl_8053A7A0 = 0;
        if (self->mAramHeap) {
            delete self->mAramHeap;
        }
        fn_80085674(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset

/* JKRAram::run */
void* fn_800792E8(void* self) {
    JKRAramCommand* message;

    fn_80042EBC(&lbl_80498B60, lbl_80498B50, 4);
    for (;;) {
        s32 type;
        JKRAMCommand* command;

        fn_80042FE4(&lbl_80498B60, (OSMessage*)&message, 1);
        type = message->mType;
        command = message->mCommand;
        dtor_80084580(message);
        switch (type) {
            case 1:
                fn_8007B418(command);
                break;
        }
    }
}

#pragma cplusplus on
extern "C" JKRAramBlock* fn_80079358(u8* buffer, u32 address, u32 size, s32 expandSwitch, u32 fileSize, JKRHeap* heap, s32 id,
                                     u32* outSize) {
    JKRAramBlock* block = 0;

    checkOkAddress(buffer, address, 0, 0);
    if (expandSwitch == 1) {
        expandSwitch = checkCompressed_noASR(buffer) != 0 ? 1 : 0;
    }
    if (expandSwitch == 1) {
        u32 expandSize = getExpandSize(buffer);

        if (fileSize == 0 || fileSize > expandSize) {
            fileSize = (expandSize + 0x1F) & ~0x1F;
        }
        if (address == 0) {
            block = JKRAllocFromAram(fileSize, 0);
            if (block == 0) {
                return 0;
            }
            block->newGroupID(decideAramGroupId(id));
            address = block->getAddress();
        }
        if (size == 0 || size > expandSize) {
            size = (expandSize + 0x1F) & ~0x1F;
        }
        if (size > fileSize) {
            size = fileSize;
        }
        u8* expandBuffer = (u8*)fn_80083868(fileSize, -0x20, heap);
        if (expandBuffer == 0) {
            if (block != 0) {
                delete block;
            }
            block = 0;
        } else {
            fn_8007E23C(buffer, expandBuffer, fileSize, 0);
            JKRAramPcs(0, (u32)expandBuffer, address, size, block);
            JKRFreeToHeap(heap, expandBuffer);
            block = block == 0 ? (JKRAramBlock*)-1 : block;
            if (outSize != 0) {
                *outSize = size;
            }
        }
    } else {
        if (fileSize != 0 && size > fileSize) {
            size = fileSize;
        }
        if (address == 0) {
            block = JKRAllocFromAram(size, 0);
            block->newGroupID(decideAramGroupId(id));
            if (block == 0) {
                return 0;
            }
            address = block->getAddress();
        }
        JKRAramPcs(0, (u32)buffer, address, size, block);
        block = block == 0 ? (JKRAramBlock*)-1 : block;
        if (outSize != 0) {
            *outSize = size;
        }
    }
    return block;
}
#pragma cplusplus reset

#pragma push
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" u8* fn_800795F0(u32 address, u8* buf, u32 size, s32 expandSwitch, u32 maxSize, JKRHeap* heap, s32 groupId,
                           u32* returnSize) {
    s32 compression = 0;
    u32 expandSize;

    if (returnSize != 0) {
        *returnSize = 0;
    }
    if (((u32)buf & 0x1F) != 0 && (address & 0x1F) != 0) {
        fn_8008A324(lbl_8045E0C8, 219, lbl_8053B6C8, lbl_8045E0D4);
    }

    if (expandSwitch == 1) {
        u8 buffer[0x40];
        u8* header = (u8*)(((u32)buffer + 0x1F) & ~0x1F);

        fn_8007B268(1, address, (u32)header, 0x20, 0);
        compression = checkCompressed_noASR(header);
        expandSize = getExpandSize(header);
    }

    if (compression == 2) {
        if (maxSize != 0 && maxSize < expandSize) {
            expandSize = maxSize;
        }
        if (buf == 0) {
            buf = (u8*)JKRAllocFromHeap(heap, expandSize, 0x20);
        }
        if (buf == 0) {
            return 0;
        }
        JKRAram_changeGroupIdIfNeed(buf, groupId);
        fn_800798D8(address, buf, size, expandSize, 0, returnSize);
        return buf;
    } else if (compression == 1) {
        u8* src = (u8*)JKRAllocFromHeap(heap, size, -0x20);
        if (src == 0) {
            return 0;
        }
        fn_8007B268(1, address, (u32)src, size, 0);
        if (maxSize != 0 && maxSize < expandSize) {
            expandSize = maxSize;
        }
        if (buf == 0) {
            buf = (u8*)JKRAllocFromHeap(heap, expandSize, 0x20);
        }
        if (buf == 0) {
            fn_800838F4(src, 0);
            return 0;
        }
        JKRAram_changeGroupIdIfNeed(buf, groupId);
        fn_8007E23C(src, buf, expandSize, 0);
        JKRFreeToHeap(heap, src);
        if (returnSize != 0) {
            *returnSize = expandSize;
        }
        return buf;
    } else {
        if (buf == 0) {
            buf = (u8*)JKRAllocFromHeap(heap, size, 0x20);
        }
        if (buf == 0) {
            return 0;
        }
        JKRAram_changeGroupIdIfNeed(buf, groupId);
        fn_8007B268(1, address, (u32)buf, size, 0);
        if (returnSize != 0) {
            *returnSize = size;
        }
        return buf;
    }
}
#pragma cplusplus reset
#pragma pop

s32 fn_800798D8(u32 srcAddress, u8* dst, u32 srcLength, u32 maxDest, u32 fileOffset, u32* resultSize) {
    BOOL level = OSDisableInterrupts();
    u32 bufferSize;

    if (!lbl_8053A7D4) {
        fn_80043530(&lbl_804B9FAC);
        lbl_8053A7D4 = TRUE;
    }
    OSRestoreInterrupts(level);
    fn_80043568(&lbl_804B9FAC);

    bufferSize = lbl_80539D60;
    lbl_8053A7A4 = (u8*)fn_800838C8(lbl_8053A8A8, bufferSize, 0x20);
    lbl_8053A7A8 = lbl_8053A7A4 + bufferSize;
    if (fileOffset != 0) {
        lbl_8053A7AC = (u8*)fn_800838C8(lbl_8053A8A8, 0x1120, 0);
        lbl_8053A7B0 = lbl_8053A7AC + 0x1120;
        lbl_8053A7B4 = lbl_8053A7AC;
    } else {
        lbl_8053A7AC = 0;
    }
    lbl_8053A7C4 = srcAddress;
    lbl_8053A7B8 = 0;
    lbl_8053A7BC = srcLength != 0 ? srcLength : -1;
    lbl_8053A7C8 = fileOffset;
    lbl_8053A7CC = 0;
    lbl_8053A7D0 = maxDest;
    lbl_8053A7D8 = resultSize != 0 ? resultSize : &lbl_8053A7DC;
    *lbl_8053A7D8 = 0;

    fn_80079A40(fn_80079CE8(), dst);
    fn_800838F4(lbl_8053A7A4, 0);
    if (lbl_8053A7AC != 0) {
        fn_800838F4(lbl_8053A7AC, 0);
    }
    fn_80040FEC(dst, *lbl_8053A7D8);
    fn_80043644(&lbl_804B9FAC);
    return 0;
}

#pragma cplusplus on
extern "C" s32 fn_80079A40(u8* src, u8* dst) {
    u8* endPtr;
    u8* copySource;
    s32 validBitCount = 0;
    s32 currCodeByte = 0;
    s32 numBytes;
    u32 dist;
    u32 writeCount = 0;

    if (src[0] != 'Y' || src[1] != 'a' || src[2] != 'z' || src[3] != '0') {
        return -1;
    }

    endPtr = dst + (*(u32*)(src + 4) - lbl_8053A7C8);
    if (endPtr > dst + lbl_8053A7D0) {
        endPtr = dst + lbl_8053A7D0;
    }
    src += 0x10;

    do {
        if (validBitCount == 0) {
            if (src > lbl_8053A7C0 && lbl_8053A7BC != 0) {
                src = fn_80079D8C(src);
            }
            currCodeByte = *src;
            validBitCount = 8;
            src++;
        }
        if (currCodeByte & 0x80) {
            if (lbl_8053A7C8 != 0) {
                if (lbl_8053A7CC >= lbl_8053A7C8) {
                    *dst = *src;
                    dst++;
                    writeCount++;
                    if (dst == endPtr) {
                        break;
                    }
                }
                *(lbl_8053A7B4++) = *src;
                if (lbl_8053A7B4 == lbl_8053A7B0) {
                    lbl_8053A7B4 = lbl_8053A7AC;
                }
                src++;
            } else {
                *dst = *src;
                dst++;
                src++;
                writeCount++;
                if (dst == endPtr) {
                    break;
                }
            }
            lbl_8053A7CC++;
        } else {
            dist = src[1] | ((src[0] & 0x0F) << 8);
            numBytes = src[0] >> 4;
            src += 2;
            if (lbl_8053A7C8 != 0) {
                copySource = lbl_8053A7B4 - dist - 1;
                if (copySource < lbl_8053A7AC) {
                    copySource += lbl_8053A7B0 - lbl_8053A7AC;
                }
            } else {
                copySource = dst - dist - 1;
            }
            if (numBytes == 0) {
                numBytes = *src + 0x12;
                src++;
            } else {
                numBytes += 2;
            }
            if (lbl_8053A7C8 != 0) {
                do {
                    if (lbl_8053A7CC >= lbl_8053A7C8) {
                        *dst = *copySource;
                        dst++;
                        writeCount++;
                        if (dst == endPtr) {
                            break;
                        }
                    }
                    *(lbl_8053A7B4++) = *copySource;
                    if (lbl_8053A7B4 == lbl_8053A7B0) {
                        lbl_8053A7B4 = lbl_8053A7AC;
                    }
                    copySource++;
                    if (copySource == lbl_8053A7B0) {
                        copySource = lbl_8053A7AC;
                    }
                    lbl_8053A7CC++;
                    numBytes--;
                } while (numBytes != 0);
            } else {
                do {
                    *dst = *copySource;
                    dst++;
                    writeCount++;
                    if (dst == endPtr) {
                        break;
                    }
                    copySource++;
                    lbl_8053A7CC++;
                    numBytes--;
                } while (numBytes != 0);
            }
        }
        currCodeByte <<= 1;
        validBitCount--;
    } while (dst < endPtr);

    *lbl_8053A7D8 = writeCount;
    return 0;
}
#pragma cplusplus reset
u8* fn_80079CE8(void) {
    u8* buffer;
    u32 length;
    u32 size;

    lbl_8053A7C0 = lbl_8053A7A8 - 0x19;
    buffer = lbl_8053A7A4;
    length = lbl_8053A7A8 - lbl_8053A7A4;
    size = lbl_8053A7BC < length ? lbl_8053A7BC : length;
    fn_8007B268(1, lbl_8053A7C4 + lbl_8053A7B8, (u32)buffer, (size + 0x1F) & ~0x1F, NULL);
    lbl_8053A7B8 += size;
    lbl_8053A7BC -= size;
    if (lbl_8053A7BC == 0) {
        lbl_8053A7C0 = buffer + size;
    }
    return buffer;
}

u8* fn_80079D8C(u8* src) {
    u8* buffer;
    u32 limit = lbl_8053A7A8 - src;
    u32 size;

    if (limit & 0x1F) {
        buffer = lbl_8053A7A4 + 0x20 - (limit & 0x1F);
    } else {
        buffer = lbl_8053A7A4;
    }
    memcpy(buffer, src, limit);
    size = lbl_8053A7A8 - (buffer + limit);
    if (size > lbl_8053A7BC) {
        size = lbl_8053A7BC;
    }
    fn_8007B268(1, lbl_8053A7C4 + lbl_8053A7B8, (u32)buffer + limit, (size + 0x1F) & ~0x1F, NULL);
    lbl_8053A7B8 += size;
    lbl_8053A7BC -= size;
    if (lbl_8053A7BC == 0) {
        lbl_8053A7C0 = buffer + limit + size;
    }
    return buffer;
}

#pragma use_lmw_stmw reset

