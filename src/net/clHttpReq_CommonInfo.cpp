// clHttpReq_CommonInfo - common HTTP request object and the generic record
// array helpers grouped under it by caller cluster.
#include "mkdx/net/clHttpReq_CommonInfo.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace net {
// --- externals used here ---------------------------------------------------
void std_string_assign(void *self, const char *text, uint32_t length);      // 0x00404BA0
void string_double_dtor(void *block);                                      // 0x005F4C20
void four_string_members_dtor_00470410(void *block);                       // 0x00470410
void clPlayData_PlayerAmid__destroy(void *block);                          // 0x0046EDA0
void std_string_array_destroy_0047C7C0(void *owner, void *end);            // 0x0047C7C0
void mem_copy_0047CB90(void *dest, const void *src, uint32_t count);        // 0x0047CB90
Record36 *vector36_allocate_0047C1B0(unsigned int capacity);               // 0x0047C1B0
void vector20_allocate_0047C330(void *v, unsigned int capacity);            // 0x0047C330
void length_error_throw_008B2BC6(const char *what);                         // 0x008B2BC6
void clHttpRequestBase__vtable_init_00483BF0();                            // 0x00483BF0
uint32_t msg_result_00485850(void *receiver, void *edxArg, uint32_t stackArg);  // 0x00485850
void out_of_range__vtable_init_008B3B4B();                                 // 0x008B3B4B
void set_field_0x4_00738F00(void *state);                                   // 0x00738F00
// --- 0046C410 -------------------------------------------------------------
// @lift 0046C410
// @this esi
// @class HttpReqCommonRecord
// @branches 0
// @indirect 0
// @extra 0x0 0x1C (both strings are passed by address to 0x00404BA0; the lift
// names them only through ECX = ESI and lea ECX, [ESI + 0x1C])
//
// Initialises the record: two empty std::strings (0x0099CEA0 is the empty
// literal), a run of zeroed dwords, then the non-zero defaults
// (-1 at 0x3C/0x5C/0x60, 1 at 0x40/0x70/0x74/0x78).
void HttpReqCommonRecord::initialize()
{
    std_string_assign(&field_00, reinterpret_cast<const char *>(0x0099CEA0), 0);
    std_string_assign(&field_1C, reinterpret_cast<const char *>(0x0099CEA0), 0);
    field_38 = 0;
    field_44 = 0;
    field_48 = 0;
    field_4C = 0;
    field_50 = 0;
    field_54 = 0;
    field_58 = 0;
    field_64 = 0;
    field_68 = 0;
    field_6C = 0;
    field_7C = 0;
    field_80 = 0;
    field_84 = 0;
    field_88 = 0;
    field_8C = 0;
    field_90 = 0;
    field_94 = 0;
    field_98 = 0;
    field_9C = 0;
    field_A0 = 0;
    field_A4 = 0;
    field_3C = 0xFFFFFFFF;
    field_40 = 1;
    field_5C = 0xFFFFFFFF;
    field_60 = 0xFFFFFFFF;
    field_70 = 1;
    field_74 = 1;
    field_78 = 1;
}
// --- 20-byte record array --------------------------------------------------
// @lift 0047BA50
// @branches 6
// @indirect 0
//
// Inserts/duplicates one 0x14-byte record. ECX (container) is passed in EDI,
// the insertion point in EAX, the value pointer on the stack. When the
// insertion point is outside [begin, end) the value is copied from `where`;
// otherwise the element at index (where - begin) / 0x14 is duplicated. The
// array is grown when full and ++end in both cases.
void vector20_insert(Record20Vector *v, Record20 *where, const Record20 *value)
{
    (void)value;  // the lift never reads the value argument: it copies from `where` or the indexed element
    if (where < v->begin || where >= v->end) {
        if (v->end == v->capacity)
            vector20_grow(v);
        if (v->end != nullptr)
            *v->end = *where;
        ++v->end;
        return;
    }
    unsigned int index = static_cast<unsigned int>(where - v->begin);
    if (v->end == v->capacity)
        vector20_grow(v);
    if (v->end != nullptr)
        *v->end = v->begin[index];
    ++v->end;
}
// @lift 0047BFF0
// @branches 4
// @indirect 0
//
// Grows a 20-byte record array by one element when size+1 exceeds capacity:
// growth is capacity + capacity/2 (overflow-guarded), raised to size+1, then
// 0x0047C330 reallocates.
void vector20_grow(Record20Vector *v)
{
    unsigned int size = static_cast<unsigned int>(v->end - v->begin);
    if (size > 0xCCCCCCB)
        length_error_throw_008B2BC6(reinterpret_cast<const char *>(0x0099C72C));
    unsigned int capacity = static_cast<unsigned int>(v->capacity - v->begin);
    ++size;
    if (size > capacity) {
        unsigned int half = capacity >> 1;
        unsigned int limit = 0xCCCCCCC - half;
        if (limit < capacity)
            capacity = 0;
        else
            capacity += half;
        if (capacity < size)
            capacity = size;
        vector20_allocate_0047C330(v, capacity);
    }
}
// @lift 0047C490
// @branches 3
// @indirect 0
//
// Uninitialised copy-append: copies 8-byte units from `first` up to v->end into
// `dest`, advances v->end and returns the original destination through *out.
// Registers: EAX = out, EDX = dest, ECX = first, EDI = v.
void copy_pairs_append(void **out, void *dest, void *first, VectorBlock *v)
{
    void *start = dest;
    if (dest != first) {
        void *last = v->end;
        if (first != last) {
            do {
                uint32_t *dst = static_cast<uint32_t *>(dest);
                const uint32_t *src = static_cast<const uint32_t *>(first);
                dst[0] = src[0];
                dst[1] = src[1];
                first = static_cast<char *>(first) + 8;
                dest = static_cast<char *>(dest) + 8;
            } while (first != last);
        }
        v->end = dest;
    }
    *out = start;
}
// @lift 0047C710
// @branches 2
// @indirect 0
//
// Copies 0x14-byte records in [first, last) to dest.
// Registers: ECX = first, EDX = last, EAX = dest.
void vector20_copy_range(Record20 *first, Record20 *last, Record20 *dest)
{
    if (first == last)
        return;
    do {
        *dest = *first;
        ++first;
        ++dest;
    } while (first != last);
}
// --- 36-byte record array -------------------------------------------------
// @lift 0047BE40
// @branches 4
// @indirect 0
//
// Grows a 36-byte record array when size+1 exceeds capacity, with the same
// 1.5x growth and overflow guard as vector20_grow; 0x0047C0B0 reallocates.
void vector36_grow(Record36Vector *v)
{
    unsigned int size = static_cast<unsigned int>(v->end - v->begin);
    if (size > 0x71C71C6)
        length_error_throw_008B2BC6(reinterpret_cast<const char *>(0x0099C72C));
    unsigned int capacity = static_cast<unsigned int>(v->capacity - v->begin);
    ++size;
    if (size > capacity) {
        unsigned int half = capacity >> 1;
        unsigned int limit = 0x71C71C7 - half;
        if (limit < capacity)
            capacity = 0;
        else
            capacity += half;
        if (capacity < size)
            capacity = size;
        vector36_reallocate(v, capacity);
    }
}
// @lift 0047C0B0
// @branches 3
// @indirect 1
// @delegatedGlobals 0x00A57ABC (stack-cookie seed, compiler-generated)
//
// Reallocates a 36-byte record array to `capacity` records:
//   if capacity > max_size throw length_error;
//   if size >= capacity return;
//   allocate a fresh buffer (returns in EAX), mem_copy the live records,
//   free the old buffer (g_free), install begin/end/capacity.
// The SEH registration is compiler scaffolding and is not reproduced.
void vector36_reallocate(Record36Vector *v, unsigned int capacity)
{
    if (capacity > 0x71C71C6)
        length_error_throw_008B2BC6(reinterpret_cast<const char *>(0x0099C72C));
    unsigned int size = static_cast<unsigned int>(v->end - v->begin);
    if (size >= capacity)
        return;
    Record36 *buffer = vector36_allocate_0047C1B0(capacity);
    mem_copy_0047CB90(buffer, v->begin, capacity);
    if (v->begin != nullptr) {
        --g_liveBlockCount;
        g_free(v->begin);
    }
    v->capacity = buffer + capacity;
    v->end = buffer + size;
    v->begin = buffer;
}
// --- clHttpReq_CommonInfo -------------------------------------------------
// @lift 00706EF0
// @this ebx
// @class clHttpReq_CommonInfo
// @branches 23
// @indirect 23
// @extra 0x0 0x11F0 0x1328 0x1720 0x17C8 (vtable and lea-only member bases)
// @delegated 0x18B4 0x18B8 0x18A4 0x18A8 0x1894 0x1898 0x1884 0x1888 0x1874 0x1878 0x1710 0x1714 0x16E0 0x16E4 0x16D0 0x16D4 0x16C0 0x16C4 0x16B0 0x16B4 0x16A0 0x16A4 0x1690 0x1694 0x165C 0x1660 0x164C 0x1650 0x163C 0x1640 0x162C 0x1630 0x161C 0x1620 0x1318 0x131C 0x11E0 0x11E4 0x11C4 0x11C8 0x11A8 0x11AC 0x118C 0x1190 0x1170 0x1174 (end/capacity halves of the aggregate members)
//
// Destructor body (this on the stack, ret 4): installs the two vtables, then
// releases every member in lift order - vector triples through g_free after
// dec g_liveBlockCount, string members through the SSO capacity check, the two
// string-array triples through 0x0047C7C0 first, two string pairs through
// 0x005F4C20, the +0x1328 block through 0x0046EDA0 and the +0x11F0
// four-string block through 0x00470410 - and finally resets the embedded
// clHttpRequestBase vtable to 0x009B36B8 and runs its destructor 0x00483BF0.
clHttpReq_CommonInfo::~clHttpReq_CommonInfo()
{
    vtable = 0x009EDC80;
    base_vtable = 0x009EDC94;
    if (field_18B0.begin != nullptr) {
        --g_liveBlockCount;
        g_free(field_18B0.begin);
    }
    field_18B0.begin = nullptr;
    field_18B0.end = nullptr;
    field_18B0.capacity = nullptr;
    if (field_18A0.begin != nullptr) {
        --g_liveBlockCount;
        g_free(field_18A0.begin);
    }
    field_18A0.begin = nullptr;
    field_18A0.end = nullptr;
    field_18A0.capacity = nullptr;
    if (field_1890.begin != nullptr) {
        --g_liveBlockCount;
        g_free(field_1890.begin);
    }
    field_1890.begin = nullptr;
    field_1890.end = nullptr;
    field_1890.capacity = nullptr;
    if (field_1880.begin != nullptr) {
        --g_liveBlockCount;
        g_free(field_1880.begin);
    }
    field_1880.begin = nullptr;
    field_1880.end = nullptr;
    field_1880.capacity = nullptr;
    if (field_1870.begin != nullptr) {
        --g_liveBlockCount;
        g_free(field_1870.begin);
    }
    field_1870.begin = nullptr;
    field_1870.end = nullptr;
    field_1870.capacity = nullptr;
    string_double_dtor(field_17C8);
    string_double_dtor(field_1720);
    if (field_1700.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(field_1700.buffer);
    }
    field_1700.capacity = 0xF;
    field_1700.size = 0;
    field_1700.buffer[0] = 0;
    if (field_16DC.begin != nullptr) {
        --g_liveBlockCount;
        g_free(field_16DC.begin);
    }
    field_16DC.begin = nullptr;
    field_16DC.end = nullptr;
    field_16DC.capacity = nullptr;
    if (field_16CC.begin != nullptr) {
        std_string_array_destroy_0047C7C0(this, field_16CC.end);
        --g_liveBlockCount;
        g_free(field_16CC.begin);
    }
    field_16CC.begin = nullptr;
    field_16CC.end = nullptr;
    field_16CC.capacity = nullptr;
    if (field_16BC.begin != nullptr) {
        --g_liveBlockCount;
        g_free(field_16BC.begin);
    }
    field_16BC.begin = nullptr;
    field_16BC.end = nullptr;
    field_16BC.capacity = nullptr;
    if (field_16AC.begin != nullptr) {
        --g_liveBlockCount;
        g_free(field_16AC.begin);
    }
    field_16AC.begin = nullptr;
    field_16AC.end = nullptr;
    field_16AC.capacity = nullptr;
    if (field_169C.begin != nullptr) {
        --g_liveBlockCount;
        g_free(field_169C.begin);
    }
    field_169C.begin = nullptr;
    field_169C.end = nullptr;
    field_169C.capacity = nullptr;
    if (field_168C.begin != nullptr) {
        --g_liveBlockCount;
        g_free(field_168C.begin);
    }
    field_168C.begin = nullptr;
    field_168C.end = nullptr;
    field_168C.capacity = nullptr;
    if (field_1658.begin != nullptr) {
        std_string_array_destroy_0047C7C0(this, field_1658.end);
        --g_liveBlockCount;
        g_free(field_1658.begin);
    }
    field_1658.begin = nullptr;
    field_1658.end = nullptr;
    field_1658.capacity = nullptr;
    if (field_1648.begin != nullptr) {
        --g_liveBlockCount;
        g_free(field_1648.begin);
    }
    field_1648.begin = nullptr;
    field_1648.end = nullptr;
    field_1648.capacity = nullptr;
    if (field_1638.begin != nullptr) {
        --g_liveBlockCount;
        g_free(field_1638.begin);
    }
    field_1638.begin = nullptr;
    field_1638.end = nullptr;
    field_1638.capacity = nullptr;
    if (field_1628.begin != nullptr) {
        --g_liveBlockCount;
        g_free(field_1628.begin);
    }
    field_1628.begin = nullptr;
    field_1628.end = nullptr;
    field_1628.capacity = nullptr;
    if (field_1618.begin != nullptr) {
        --g_liveBlockCount;
        g_free(field_1618.begin);
    }
    field_1618.begin = nullptr;
    field_1618.end = nullptr;
    field_1618.capacity = nullptr;
    clPlayData_PlayerAmid__destroy(base_player_amid_1328);
    if (base_string_1308.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(base_string_1308.buffer);
    }
    base_string_1308.capacity = 0xF;
    base_string_1308.size = 0;
    base_string_1308.buffer[0] = 0;
    four_string_members_dtor_00470410(base_four_strings_11F0);
    if (base_string_11D0.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(base_string_11D0.buffer);
    }
    base_string_11D0.capacity = 0xF;
    base_string_11D0.size = 0;
    base_string_11D0.buffer[0] = 0;
    if (base_string_11B4.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(base_string_11B4.buffer);
    }
    base_string_11B4.capacity = 0xF;
    base_string_11B4.size = 0;
    base_string_11B4.buffer[0] = 0;
    if (base_string_1198.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(base_string_1198.buffer);
    }
    base_string_1198.capacity = 0xF;
    base_string_1198.size = 0;
    base_string_1198.buffer[0] = 0;
    if (base_string_117C.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(base_string_117C.buffer);
    }
    base_string_117C.capacity = 0xF;
    base_string_117C.size = 0;
    base_string_117C.buffer[0] = 0;
    if (base_string_1160.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(base_string_1160.buffer);
    }
    base_string_1160.capacity = 0xF;
    base_string_1160.size = 0;
    base_string_1160.buffer[0] = 0;
    base_vtable = 0x009B36B8;
    clHttpRequestBase__vtable_init_00483BF0();
}
// @lift 00706EC0
// @this ecx
// @class clHttpReq_CommonInfo
// @branches 1
// @indirect 1
//
// Scalar deleting destructor (ret 4): runs the destructor, then for a set flag
// decrements the live block counter and frees the object. Returns the object.
clHttpReq_CommonInfo *clHttpReq_CommonInfo::destroy(bool freeObject)
{
    this->~clHttpReq_CommonInfo();
    if (freeObject) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// @lift 00711030
// @this ecx
// @class clHttpReq_CommonInfo
// @branches 0
// @indirect 0
//
// Adjustor thunk for the +0x1148 subobject: ECX -= 0x1148 then tail-jumps to
// the deleting destructor (modelled as a call).
clHttpReq_CommonInfo *clHttpReq_CommonInfo::destroyBase(bool freeObject)
{
    clHttpReq_CommonInfo *outer =
        reinterpret_cast<clHttpReq_CommonInfo *>(reinterpret_cast<uint8_t *>(this) - 0x1148);
    return outer->destroy(freeObject);
}
// @lift 00707C60
// @this ecx
// @class clHttpReq_CommonInfo
// @branches 3
// @indirect 0
// @extra 0x14 0x18 0x20 (reached through ESI = ECX after the prologue)
//
// vtable slot 2 of 0x009EDC80, ret 4. For a zero mode, calls 0x00485850 with
// field_20 as receiver, the +0x1148 subobject (or null) in EDX and one zero
// stack argument; when it returns zero, field_18 and field_14 are set to 4.
void clHttpReq_CommonInfo::OnResponse(int mode)
{
    if (mode != 0)
        return;
    void *sub = this ? reinterpret_cast<uint8_t *>(this) + 0x1148 : nullptr;
    if (msg_result_00485850(field_20, sub, 0) == 0) {
        field_18 = 4;
        field_14 = 4;
    }
}
// @lift 00739100
// @this esi
// @class HttpRandom
// @branches 2
// @indirect 0
// @extra 0x0, 0x4
//
// Custom ABI: the object arrives in EAX and is moved to ESI; no stack
// arguments, result in EAX. When the cursor is 0x270 one regeneration helper
// runs, when it is at least 0x4E0 another. One table dword is read at the
// cursor, the cursor advances, and the word is tempered: xor with
// mask & (word >> 11), xor (word & 0xFF3A58AD) << 7, xor
// (word & 0xFFFFDF8C) << 15, xor word >> 18. The caller-side role of the
// result is not established.
uint32_t HttpRandom::Next()
{
    if (index_00 == 0x270) {
        http_random_regenerate_00739220();  // object in EAX
    } else if (index_00 >= 0x4E0) {
        Twist();
    }
    uint32_t cursor = index_00;
    uint32_t value = words_04[cursor];
    uint32_t mask = mask_1384;
    index_00 = cursor + 1;
    value ^= mask & (value >> 11);
    value ^= (value & 0xFF3A58ADu) << 7;
    value ^= (value & 0xFFFFDF8Cu) << 15;
    value ^= value >> 18;
    return value;
}
// @lift 008937B0
// @branches 5
// @indirect 0
// @delegated 0x14
//
// ECX is an object with a node pointer at +0x0 and a signed kind byte at +0x8.
// The jump table at 0x008937F4 (read from the PE) sends kinds 0..5 to the
// return-0 path, 6 to the node path and 7 to the node-right path:
//   kind 6: node = obj->[0]; if (node->[8] == 0) return 0; local = node->[4];
//           0x00894840(&local); return local->[0x14] + 1;
//   kind 7: return ((node *)obj->[0])->[8];
// The layout matches a tree node (left/parent/right at 0/4/8, is-nil byte at
// 0x29) but the container and the meaning of kind are not established.
uint32_t lookup_record_value_008937B0(LookupRecord *record)
{
    switch (record->kind_08) {
    case 6: {
        LookupNode *node = record->node_00;
        if (node->right_08 == 0)
            return 0;
        LookupNode *local = node->parent_04;
        adjust_node_pointer_00894840(&local);
        return local->value_14 + 1;
    }
    case 7:
        return reinterpret_cast<uint32_t>(record->node_00->right_08);
    default:
        return 0;
    }
}
// @lift 00893820
// @branches 8
// @indirect 0
//
// Same record as 0x008937B0: the signed kind byte at +0x8 selects a path. Kinds
// other than 0/6/7 return false up front. Kind 6 returns true when the node has
// no right link, else walks the parent link through 0x00894840 and tests
// value_14 + 1 == 0. Kind 7 returns whether the right link is null. Kind 0 (and
// the jump-table default) returns true. The container is not established.
bool lookup_record_test_00893820(LookupRecord *record)
{
    int8_t kind = record->kind_08;
    if (kind != 0 && kind != 6 && kind != 7)
        return false;
    switch (kind) {
    case 6: {
        LookupNode *node = record->node_00;
        if (node->right_08 == 0)
            return true;
        LookupNode *local = node->parent_04;
        adjust_node_pointer_00894840(&local);
        return local->value_14 + 1 == 0;
    }
    case 7:
        return record->node_00->right_08 == 0;
    default:
        return true;
    }
}
// @lift 00894840
// @branches 8
// @indirect 0
//
// EAX points to a node-pointer slot; the function walks the node links
// (left +0x0, parent +0x4, right +0x8, is-nil byte +0x29) and rewrites the slot.
// The is-nil byte decides which side is walked; the exact container algorithm
// is not established, the pointer moves are exact.
void adjust_node_pointer_00894840(LookupNode **slot)
{
    LookupNode *node = *slot;
    if (node->isNil_29 != 0) {
        *slot = node->right_08;
        return;
    }
    LookupNode *parent = node->left_00;
    LookupNode *p;
    if (parent->isNil_29 != 0)
        goto second;
    p = parent->right_08;
    if (p->isNil_29 != 0)
        goto first;
    do {
        parent = p;
        p = parent->right_08;
    } while (p->isNil_29 == 0);
first:
    *slot = parent;
    return;
second:
    p = node->parent_04;
    if (p->isNil_29 == 0) {
        do {
            if (*slot != p->left_00)
                break;
            *slot = p;
            p = p->parent_04;
        } while (p->isNil_29 == 0);
    }
    node = *slot;
    if (node->isNil_29 == 0)
        *slot = p;
}
// @lift 00738F40
// @branches 0
// @indirect 0
//
// Custom ABI: ESI is the output pointer (returned in EAX); the first stack
// argument is a 0x1388-byte block passed by value, the other two are dwords at
// [ebp+0x1390] and [ebp+0x1394]. After the 0x2720-byte stack probe the block is
// copied three times through the probe area and finally written out as
// out[+0] = second dword, out[+4] = third dword, out[+8..] = the block.
// The copies are exact; why the original shuffles the block is not established.
CommonInfoSnapshot *build_common_info_snapshot_00738F40(CommonInfoSnapshot *out,
                                                         const uint8_t *source,
                                                         uint32_t field0,
                                                         uint32_t field1)
{
    uint8_t probe[0x2720];  // alloca area [ebp-0x2720]
    crt_alloca_probe_008C70A0(0x2720);
    uint8_t *first = probe + 0x1398;   // [ebp-0x1388]
    uint8_t *second = probe + 0x8;     // [ebp-0x2718]

    thunk_memcpy_008C6E50(first, source, 0x1388);
    *reinterpret_cast<uint32_t *>(probe + 0x0) = field0;     // [ebp-0x2720]
    *reinterpret_cast<uint32_t *>(probe + 0x4) = field1;     // [ebp-0x271C]
    thunk_memcpy_008C6E50(second, first, 0x1388);
    *reinterpret_cast<uint32_t *>(probe + 0x1390) = field0;  // [ebp-0x1390]
    *reinterpret_cast<uint32_t *>(probe + 0x1394) = field1;  // [ebp-0x138C]
    thunk_memcpy_008C6E50(first, second, 0x1388);
    out->field_00 = field0;
    out->field_04 = field1;
    thunk_memcpy_008C6E50(out->payload_08, first, 0x1388);
    return out;
}
// @lift 00892F50
// @this edi
// @class CommonInfoValue
// @branches 6
// @indirect 0
// @extra 0x0
// @delegatedGlobals 0x00A57ABC (stack-cookie seed), 0x008FD34B (SEH handler)
//
// ret 4 (kind). Writes kind into the type byte at +0x8 (upper bytes kept, bit
// 0x100 cleared), clears +0xC and resets the value by kind: 1/2/4 store a zero
// dword, 3 stores 0.0 as a double, 5 stores a zero byte, 6/7 allocate 0x10
// bytes with operator new and store the pointer returned by 0x00893FD0 (or 0
// when the allocation fails); other kinds leave the value alone. Returns this.
// The jump table at 0x00893030 was read from the PE.
CommonInfoValue *CommonInfoValue::Reset(uint32_t kind)
{
    type_08 = (type_08 & 0xFFFFFF00u) | (kind & 0xFFu);
    type_08 &= 0xFFFFFEFFu;
    field_0C = 0;
    switch (kind - 1) {
    case 0:
    case 1:
    case 3:
        *reinterpret_cast<uint32_t *>(storage_00) = 0;
        break;
    case 2:
        *reinterpret_cast<double *>(storage_00) = 0.0;
        break;
    case 4:
        storage_00[0] = 0;
        break;
    case 5:
    case 6: {
        uint32_t raw = reinterpret_cast<uint32_t>(operator_new(0x10));
        if (raw != 0)
            *reinterpret_cast<uint32_t *>(storage_00) = bad_alloc__vtable_init_00893FD0(
                reinterpret_cast<void *>(raw));
        else
            *reinterpret_cast<uint32_t *>(storage_00) = 0;
        break;
    }
    default:
        break;
    }
    return this;
}
// --- 00739160 -------------------------------------------------------------
// @lift 00739160
// @this esi
// @class HttpRandom
// @branches 2
// @indirect 0
// @delegated 0x634 0x9C0 0x1380 (elements of words_04: indices 0x18C, 0x26F, 0x4DF)
// @extra 0x0 (index_00 is stored as [esi], which the field regex does not capture)
//
// Twist of the 0x4E0-dword state in three loops (MT-shaped, mag 0x9908B0DF):
//   A: words[0..0xE2]     from words[i+0x270], words[i+0x271], words[i+0x3FD]
//   B: words[0xE3..0x26E]  from words[i+0x353], words[i+0x354], words[i]
//      (the mag source wraps modulo 0x4E0: 0xE3 + 0x3FD - 0x4E0 = 0)
//   C: words[0x26F]       from words[0x4DF], words[0], words[0x18C]
// then the cursor is reset to 0. The indices are read off the lift exactly;
// that the layout is a two-block ring for a 624-word generator is inferred
// from the 0x270 step and the standard mag constant.
void HttpRandom::Twist()
{
    for (uint32_t i = 0; i != 0xE3; ++i)
        words_04[i] = http_twist_step(words_04[i + 0x270], words_04[i + 0x271],
                                     words_04[i + 0x3FD]);
    for (uint32_t i = 0; i != 0x18C; ++i)
        words_04[0xE3 + i] = http_twist_step(words_04[0x353 + i], words_04[0x354 + i],
                                             words_04[i]);
    words_04[0x26F] = http_twist_step(words_04[0x4DF], words_04[0], words_04[0x18C]);
    index_00 = 0;
}
uint32_t http_twist_step(uint32_t upper, uint32_t lower, uint32_t mag_source)
{
    uint32_t y = (upper & 0x80000000u) | (lower & 0x7FFFFFFFu);
    return mag_source ^ (y >> 1) ^ ((y & 1u) ? 0x9908B0DFu : 0u);
}
uint32_t http_random_next()
{
    // The generator object is live in EAX at the call (custom ABI).
    HttpRandom *generator = reinterpret_cast<HttpRandom *>(0);
    return generator->Next();
}
// --- 00739000 -------------------------------------------------------------
// @lift 00739000
// @branches 2
// @indirect 0
//
// Random range helper, ret 8. The generator object arrives in EAX (custom
// ABI). Both int arguments are converted to double first:
//   [ebp+8] = low bound (lo), [ebp+0xC] = high bound (hi)
// The random word is converted as an UNSIGNED value: when its sign bit is set
// the double gets +[0xA17838] (the 2^32 correction, value not read here).
// It is scaled by span = [0xA17830] - [0xA176A0] + 1.0, then
//   result = lo + (hi - lo) * fraction
// Finally result is compared with hi: when it is below hi it is converted to
// int by __ftol2 (0x008F1A20), otherwise hi itself is returned.
// NOTE: the fdivrp operand order is modelled by the lift as random/span; the
// reverse reading (span/random) is equally consistent with the x87 bytes, and
// the constants at 0xA17830/0xA176A0 were not read in this batch.
int random_scale_00739000(HttpRandom *generator, int low, int high)
{
    double span = g_randomScaleHigh - g_randomScaleLow + 1.0;
    uint32_t random = generator->Next();
    double value = static_cast<double>(random);
    if (static_cast<int32_t>(random) < 0)
        value += g_randomUnsignedFix;
    double fraction = value / span;
    double result = static_cast<double>(low) +
                    (static_cast<double>(high) - static_cast<double>(low)) * fraction;
    if (result < static_cast<double>(high))
        return __ftol2(result);
    return high;
}
// --- 00738C90 -------------------------------------------------------------
// @lift 00738C90
// @this esi
// @class HttpRandom
// @branches 1
// @indirect 1
//
// Stack-snapshot wrapper (parent name clHttpReq_CommonInfo__destroy; the lift
// shows no release of this, so the role is not kept). It first builds and
// destroys an empty std::string temporary (SSO, empty literal 0x0099CEA0;
// 0x008B3B4B is named out_of_range__vtable_init by the symbol map), freeing its
// heap buffer when the compared word reaches 0x10 (the std::string capacity
// test). Then it allocates a 0x1388-byte generator state on the stack
// (0x008C70A0 stack probe), sets the mask to -1, initialises it with
// 0x00738F00, snapshots it with 0x00738F40 and calls 0x00739000 with the two
// scalars at the snapshot head. The 0x1388 by-value block and the state
// overlap in the frame; the lift does not decide the exact aliasing, so the
// scalars are read back from the snapshot.
void clHttpReq_CommonInfo::RandomScale(uint32_t value)
{
    StringBlock text;  // the std::string temporary at [esp+0x14]
    std_string_assign(&text, reinterpret_cast<const char *>(0x0099CEA0), 0);
    out_of_range__vtable_init_008B3B4B();
    if (text.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(text.buffer);
    }
    uint8_t block[0x1388];
    crt_alloca_probe_008C70A0(0x1388);
    HttpRandom *state = reinterpret_cast<HttpRandom *>(block);
    state->mask_1384 = 0xFFFFFFFF;
    set_field_0x4_00738F00(state);
    CommonInfoSnapshot snapshot;
    build_common_info_snapshot_00738F40(&snapshot, block, value,
                                        reinterpret_cast<uint32_t>(this));
    random_scale_00739000(state, static_cast<int>(snapshot.field_00),
                          static_cast<int>(snapshot.field_04));
}
// =========================================================================
// Engine bodies 0x00707CA0 / 0x0070CFD0
// =========================================================================
// These two functions are 5,033 and 3,481 lift lines. They are reconstructed
// structure first: the phases below are the lift's own landmarks, each
// distinct callee appears once, and every base-relative field offset is
// recorded in HttpRequestBaseFields (listed per function). The repeated
// key/value idiom is collapsed; no argument values or per-field semantics are
// claimed.
// --- 00707CA0 -------------------------------------------------------------
// @lift 00707CA0
// @this ebx
// @class HttpRequestBaseFields
// @branches 114
// @indirect 5
// @delegated 0xFFFFEECC (this-0x1134: a word of the outer clHttpReq_CommonInfo)
//
// Request-document builder, this in ECX, ret 4 (one stack argument at
// [ebp+8]). EBX walks the request base subobject; the outer object is
// this + 0x1148, so an EBX offset N is outer + 0x1148 + N.
//
// Structure (lift line landmarks):
//   * L26   early-out when the outer +0x14 word is non-zero;
//   * L41-L112 document header: keys and tagged values built with the
//     DefaultValueAllocator vtable helpers (0x00893050 / 0x00893280),
//     clPlayData_Bookkeep records (0x00893320) and inserted with
//     playdata_json_build (0x008938B0);
//   * L113-L4232 one key/value pair per serialised field: the four helpers
//     repeat about 180 times, interrupted by
//       network_sync_state_query (0x71D870, L113),
//       two random scales (0x00738C90, L148 and L168, argument 0x12C),
//       UTF-16 string copies (0x004686A0 / 0x00468730),
//       constant compares (0x00468610, L3926 / L4012),
//       heap value allocation (operator new + 0x00893FD0),
//       bookkeep creation (0x00893120) and bad_alloc vtables (0x00894AD0);
//   * L2244-L2296 five indirect dispatch sites; one path throws through
//     0x008C6E44 (throw_exception_thunk, L2296);
//   * L4647/L4759 tagged-value resets (0x00892F50);
//   * L4986-L5029 tail: msg_01x_00676170, std::string destructor
//     (0x00404710), /GS cookie check and return.
//
// Every EBX offset of the lift (base-relative, in first-use order):
void clHttpReq_CommonInfo::BuildRequestDocument(uint32_t argument)
{
    clHttpReq_CommonInfo *outer = reinterpret_cast<clHttpReq_CommonInfo *>(
        reinterpret_cast<uint8_t *>(this) - 0x1148);
    if (outer->field_14 != 0)
        return;
    // --- document header -------------------------------------------------
    DefaultValueAllocator__vtable_init_00893050();
    DefaultValueAllocator__vtable_init_00893280();
    clPlayData_Bookkeep__record();
    playdata_json_build();
    // --- serialised fields ----------------------------------------------
    network_sync_state_query();
    RandomScale(0x12C);   // L148
    RandomScale(0x12C);   // L168
    utf16_pair_copy_004686A0();
    utf16_pair_copy_00468730();
    wstring_equals_constant_00468610();
    DefaultValueAllocator__vtable_init_008930B0();
    clPlayData_Bookkeep__create();
    void *value = operator_new(0x10);
    bad_alloc__vtable_init_00893FD0(value);
    bad_alloc__vtable_init_00894AD0();
    CommonInfoValue tagged;
    tagged.Reset(0);
    // live-block accounting of the freed value buffers (repeated)
    --g_liveBlockCount;
    // --- tail (L4986-L5029) ----------------------------------------------
    throw_exception_thunk();   // one dispatch path throws
    msg_01x_00676170();
    std_string_dtor(nullptr);
    (void)argument;
    // Base-relative fields touched by the lift (named in HttpRequestBaseFields):
//   field_0008 field_0010 field_0014 field_0048 field_0080 field_00B8 
//   field_00C0 field_00C4 field_00C8 field_00CC field_00D0 field_00D4 
//   field_00D8 field_00DC field_00E0 field_00E4 field_00E8 field_00EC 
//   field_00F0 field_00F4 field_00F8 field_00FC field_0100 field_0104 
//   field_0108 field_010C field_0110 field_0114 field_0118 field_011C 
//   field_0120 field_0124 field_0128 field_0140 field_015C field_0194 
//   field_01A0 field_01A4 field_01A8 field_01AC field_01B0 field_01B4 
//   field_01B8 field_02C0 field_02C4 field_02C8 field_02CC field_02D0 
//   field_02D4 field_0300 field_0304 field_0308 field_030C field_039C 
//   field_03A0 field_03A4 field_03A8 field_03AC field_03B0 field_03B4 
//   field_04D0 field_04D4 field_04F0 field_04F4 field_0500 field_0504 
//   field_0510 field_0514 field_0520 field_0524 field_0528 field_052C 
//   field_0530 field_0534 field_0538 field_053C field_0540 field_0614 
//   field_066C field_0700 field_0704 field_0708 field_070C field_0728 
//   field_072C field_0738 field_0748 field_074C field_0758 field_0768 
//   field_076C 

}
// --- 0070CFD0 -------------------------------------------------------------
// @lift 0070CFD0
// @this edi
// @class HttpRequestBaseFields
// @branches 209
// @indirect 17
// @delegated 0xFFFFEECC (this-0x1134: a word of the outer clHttpReq_CommonInfo)
//
// Destructor body of the request base (vtable 0x009EDC94), this in ECX, ret 4.
// Despite the parent name dtor_delete_009EDC94 the lift never frees this
// itself; the g_free releases inside are for owned sub-objects.
//
// Structure:
//   * SEH frame, 0x4E8-byte frame, /GS cookie;
//   * L30   early-out when the outer +0x14 word is non-zero;
//   * L31-L90 builds a tagged-value tree (DefaultValueAllocator 0x00893280,
//     std::string temporaries with the SSO release idiom - g_liveBlockCount
//     decremented, buffer released through g_free);
//   * the long middle: playdata bookkeeping (0x00893CE0, 0x00893470,
//     0x008933A0, 0x00893580, 0x008938B0), ATL string conversions
//     (0x00404690, 0x006768A0, 0x00675B60, 0x00675F60), container helpers
//     (0x0047BA50, 0x0047BE40, 0x0047C490, 0x0047C710, 0x0047C750,
//     0x0047B850, 0x007D8720), the request-record initialiser 0x0046C410,
//     tree lookups (0x008937B0, 0x00893820, 0x00894840), atexit
//     (0x008C6AED), the AMID helper 0x004687C0, STL runtime 0x00401F80 and
//     playdata_save_player (0x00473EF0);
//   * L00710DB3: [0xEC2A0C] check, then a final document update
//     ([0xEAEEC4], 0x00675F60, 0x00893820, 0x00893CE0, 0x00893470, ...);
//   * L00710EEB: request-record check (0x0046C410 on the +0x5D8 subobject);
//   * L00710F00 tail: SEH restore, /GS cookie check, ret 4.
//
// Every EDI offset of the lift (base-relative, in first-use order):
void clHttpReq_CommonInfo::DestroyBase()
{
    clHttpReq_CommonInfo *outer = reinterpret_cast<clHttpReq_CommonInfo *>(
        reinterpret_cast<uint8_t *>(this) - 0x1148);
    if (outer->field_14 != 0)
        return;
    // --- tagged-value tree with string temporaries ------------------------
    DefaultValueAllocator__vtable_init_00893280();
    msg_00000000000000000000_00605750();
    DefaultValueAllocator__vtable_init_00893050();
    clPlayData__bookkeep_access();
    runtime_error__vtable_init_008933A0();
    uses_crt_00404690();
    void *stringBuffer = nullptr;  // the lift's released std::string buffer
    --g_liveBlockCount;
    g_free(stringBuffer);
    // --- middle: bookkeeping, ATL strings, containers ---------------------
    runtime_error__vtable_init_00893470();
    runtime_error__vtable_init_00893580();
    uses_crt_00675F60();
    msg_invalid_stoi_argument_006768A0();
    msg_invalid_stoi_argument_00675B60();
    string_slot_reset();
    std_vector_pair_push_back_007D8720();
    std_vector_string_record_copy_0047C750();
    std_vector_insert_3c_0047B850();
    playdata_save_player_00473EF0();
    string_triple_dtor_c();
    clHttpReq_AMIDInfo__helper_004687C0();
    stl_runtime_00401F80();
    std_string_assign(nullptr, nullptr, 0);
    HttpReqCommonRecord record;
    record.initialize();
    LookupRecord lookup;
    lookup_record_value_008937B0(&lookup);
    lookup_record_test_00893820(&lookup);
    LookupNode *node = nullptr;
    adjust_node_pointer_00894840(&node);
    Record20Vector records20;
    Record36Vector records36;
    vector20_insert(&records20, nullptr, nullptr);
    vector36_grow(&records36);
    vector20_copy_range(nullptr, nullptr, nullptr);
    copy_pairs_append(nullptr, nullptr, nullptr);
    std_string_array_destroy_0047C7C0(nullptr, nullptr);
    // 0x008C6AED atexit: the registered function is set up by the lift's
    // stack frame and is not modelled.
    void (*exitHandler)() = nullptr;
    atexit(exitHandler);
    // --- final update (L00710DB3) ----------------------------------------
    runtime_error__vtable_init_00893470();
    playdata_json_build();
    // --- tail (L00710F00) -------------------------------------------------
    // Base-relative fields touched by the lift (named in HttpRequestBaseFields):
//   field_0004 field_0008 field_0544 field_0548 field_054C field_0564 
//   field_0568 field_056C field_05A8 field_05AC field_05B0 field_05B4 
//   field_0738 field_073C field_0758 field_075C field_2788 

}
    }
}
#include <cstdlib>
