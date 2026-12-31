/* Functions from 0x8003C30C to 0x8003C618, found by decomp-toolkit. */
#include "common.h"

/* Header of the sound table ('BST ') and sound name table ('BSTN') resources. */
typedef struct SoundTableHeader {
    /* 0x0 */ u32 magic;
    /* 0x4 */ u8 unk_0x4[0xC - 0x4];
    /* 0xC */ u32 rootOffset;
} SoundTableHeader;

typedef struct SoundTable {
    /* 0x0 */ const SoundTableHeader* header;
    /* 0x4 */ const void* root;
} SoundTable;

typedef union JAISoundID {
    u32 mFull;
    struct {
        /* 0x0 */ u8 section;
        /* 0x1 */ u8 group;
        /* 0x2 */ u16 item;
    } mInfo;
} JAISoundID;

typedef struct SoundTableRoot {
    /* 0x0 */ u32 sectionCount;
    /* 0x4 */ u32 sectionOffsets[1];
} SoundTableRoot;

typedef struct SoundTableSection {
    /* 0x0 */ u32 groupCount;
    /* 0x4 */ u32 groupOffsets[1];
} SoundTableSection;

/* The type is the top byte, the item's offset the other three. */
typedef union SoundTableItem {
    u8 typeID;
    u32 typeAndOffset;
} SoundTableItem;

typedef struct SoundTableGroup {
    /* 0x0 */ u32 itemCount;
    /* 0x4 */ u32 unk_0x4;
    /* 0x8 */ SoundTableItem items[1];
} SoundTableGroup;

static inline u32 SoundTableRoot_getSectionOffset(const SoundTableRoot* self, int index) {
    return self->sectionOffsets[index];
}

static inline const SoundTableSection* SoundTable_getSection(const SoundTable* self, int index) {
    u32 offset;

    if (index < 0) {
        return NULL;
    }
    if (index >= ((const SoundTableRoot*)self->root)->sectionCount) {
        return NULL;
    }
    offset = SoundTableRoot_getSectionOffset(self->root, index);
    if (offset == 0) {
        return NULL;
    }
    return (const SoundTableSection*)((const u8*)self->header + offset);
}

static inline u32 SoundTableSection_getGroupOffset(const SoundTableSection* self, int index) {
    if (index < 0) {
        return 0;
    }
    if (index >= self->groupCount) {
        return 0;
    }
    return self->groupOffsets[index];
}

static inline const SoundTableGroup* SoundTable_getGroup(const SoundTable* self, const SoundTableSection* section, int index) {
    u32 offset;

    if (index < 0) {
        return NULL;
    }
    if (index >= section->groupCount) {
        return NULL;
    }
    offset = SoundTableSection_getGroupOffset(section, index);
    if (offset == 0) {
        return NULL;
    }
    return (const SoundTableGroup*)((const u8*)self->header + offset);
}

static inline u8 SoundTableGroup_getTypeID(const SoundTableGroup* self, int index) {
    if (index < 0) {
        return 0;
    }
    if (index >= self->itemCount) {
        return 0xFF;
    }
    return self->items[index].typeID;
}

static inline u32 SoundTableGroup_getItemOffset(const SoundTableGroup* self, int index) {
    if (index < 0) {
        return 0;
    }
    if (index >= self->itemCount) {
        return 0;
    }
    /* the items start at word 2 of the group */
    return ((const u32*)self)[index + 2] & 0xFFFFFF;
}

void fn_8003C30C(SoundTable* self, const void* data) {
    if (data != NULL) {
        self->header = data;
        if (self->header->magic != 'BST ') {
            self->header = NULL;
            return;
        }
        self->root = (const u8*)self->header + self->header->rootOffset;
    } else {
        self->header = NULL;
        self->root = NULL;
    }
}

u8 fn_8003C358(const SoundTable* self, const JAISoundID* id) {
    const SoundTableSection* section;
    const SoundTableGroup* group;

    if (id->mFull == 0xFFFFFFFF) {
        return 0xFF;
    }
    section = SoundTable_getSection(self, id->mInfo.section);
    if (section == NULL) {
        return 0xFF;
    }
    group = SoundTable_getGroup(self, section, id->mInfo.group);
    if (group == NULL) {
        return 0xFF;
    }
    return SoundTableGroup_getTypeID(group, id->mInfo.item);
}

const void* fn_8003C484(const SoundTable* self, const JAISoundID* id) {
    const SoundTableSection* section;
    const SoundTableGroup* group;
    u32 offset;

    if (id->mFull == 0xFFFFFFFF) {
        return NULL;
    }
    section = SoundTable_getSection(self, id->mInfo.section);
    if (section == NULL) {
        return NULL;
    }
    group = SoundTable_getGroup(self, section, id->mInfo.group);
    if (group == NULL) {
        return NULL;
    }
    offset = SoundTableGroup_getItemOffset(group, id->mInfo.item);
    if (offset == 0) {
        return NULL;
    }
    return (const u8*)self->header + offset;
}

void fn_8003C5CC(SoundTable* self, const void* data) {
    if (data != NULL) {
        self->header = data;
        if (self->header->magic != 'BSTN') {
            self->header = NULL;
            return;
        }
        self->root = (const u8*)self->header + self->header->rootOffset;
    } else {
        self->header = NULL;
        self->root = NULL;
    }
}

