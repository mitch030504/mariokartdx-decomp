// B17-net chunk2, part 2: deferred COM-string helpers, network-state teardown,
// container helpers. Structure follows the lift; SEH registration and /GS
// cookie scaffolding are elided as documented in SELFCHECK-fragment.md.
#include "mkdx/net/chunk2_network2.h"
typedef long (__attribute__((thiscall)) *VtblSlot)(void*, ...);
// Import slots used by this module (named after the PE import they hold).
extern void* (*g_sysAllocString)(const wchar_t*);                 // 0x00943540
extern void (*g_sysFreeString)(void*);                            // 0x00943538
extern void (*g_free)(void*);                                     // 0x00943480
extern unsigned long (*g_waitForSingleObject)(void*, unsigned long); // 0x009431C0
extern long (*g_releaseMutex)(void*);                             // 0x00943180
extern int (*g_closeHandle)(void*);                               // 0x009431A4
extern int (*g_winHttpCloseHandle)(void*);                        // 0x009436A8
extern int g_liveBlockCount;                                     // 0x00EAF02C
// Direct callees outside this module, by the batch's symbol-map name.
void msg_sharekerrorlog_enqueue_err_0047CCC0(int line, void* log);   // 0x0047CCC0
void throw_exception_thunk(void* info, void* type);                   // 0x008C6E44
void FastWriter__dtor_delete_009B36AC(void* writer);                  // 0x00895640
void uses_crt_00404690(void* context);                                // 0x00404690
void DefaultValueAllocator__vtable_init_00893280(void* allocator);    // 0x00893280
void std_map_node_dtor_00697950(void* node);                          // 0x00697950
void msg_map_set_t_too_long_008919C0(void* map, void* key);          // 0x008919C0
void clEventLayerSwitch__helper_0088DD80(void* node);                 // 0x0088DD80
void stl_map_erase_node(void* map, void* node);                       // 0x00891470
int string_find_char_0047BCE0(MsvcString* text, const char* ch, int count, int start); // 0x0047BCE0
void msg_invalid_string_position_004047D0(void* out, MsvcString* text, int pos, int count); // 0x004047D0
void crt_helper_004BB880(void* vector, void* value);                  // 0x004BB880
int get_field_0x14_00410100(void* object);                            // 0x00410100
// Shared /GS epilogues of the COM-string helpers.
void single_call_security_check_cookie_00480BB0();
void single_call_security_check_cookie_00480BB2();
void single_call_security_check_cookie_00480D14();
void single_call_security_check_cookie_00480D16();
void single_call_security_check_cookie_00480E84();
void single_call_security_check_cookie_00480E86();
void single_call_security_check_cookie_00480FF4();
void single_call_security_check_cookie_00480FF6();
void single_call_security_check_cookie_00481F89();
void single_call_security_check_cookie_00481F8B();
void single_call_security_check_cookie_004823EA();
void single_call_security_check_cookie_004823EC();
void single_call_security_check_cookie_0048295F();
void single_call_security_check_cookie_00482961();
// Local helpers.
static MapNode* tree_successor(MapNode* node)
{
    // inlined _Tree successor walk: right subtree, else climb parents
    if (node->right->color_15 == 0)
        return node->right;
    MapNode* parent = node->parent;
    while (node == parent->right) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}
static void release_mutex_wrapper(NetworkState* self, u32 offset)
{
    void** wrapper = (void**)((u8*)self + offset);
    wrapper[0] = (void*)0x00A111E8; // wrapper vtable written by the lift
    g_closeHandle(wrapper[1]);      // handle stored at wrapper+4
}
static void destroy_string_member(NetworkState* self, u32 buffer, u32 size, u32 capacity)
{
    u8* p = (u8*)self;
    if (*(u32*)(p + capacity) >= 0x10) {
        g_free(*(void**)(p + buffer));
        g_liveBlockCount--;
    }
    *(u32*)(p + capacity) = 0xF;
    *(u32*)(p + size) = 0;
    *(u8*)(p + buffer) = 0;
}
// The _com_error info object pushed before throw_exception_thunk.
struct ComErrorInfo {
    void* vtable; // +0x0 (0x009B3380 = _com_error::`vftable')
    u32 code;     // +0x4 (HRESULT)
    u32 field_8;  // +0x8
    u32 field_C;  // +0xC
};
// ---------------------------------------------------------------------------
// ShareK engine slots: guard, call one COM vtable slot, throw on failure.
// ---------------------------------------------------------------------------
// @lift 00481EA0
// @this ecx
// @class ShareKManager
// @delegated 0x78
// @extra 0x0
// @branches 1
// @indirect 1
bool ShareKManager::ResetInnerState()
{
    SharekObject* object = object_0; // [ecx] -> object
    if (object->flag_394 == 0 || object->inner == 0)
        return true; // shared epilogue: single_call_security_check_cookie_00481F89()
    SharekInnerObject* inner = object->inner;
    // call [inner->vtable + 0x78] with (inner, 0)
    long result = ((VtblSlot)inner->vtable[0x78 / 4])(inner, 0);
    object->field_290 = 0;
    if (result < 0) {
        ComErrorInfo info = { (void*)0x009B3380, (u32)result, 0, 0 };
        throw_exception_thunk(&info, (void*)0x00A32708);
    }
    return true; // shared epilogue: single_call_security_check_cookie_00481F8B()
}
// @lift 00482300
// @branches 1
// @indirect 1
// Convention: [ebp+8] = holder (pointer to a ShareK engine pointer),
// [ebp+0xC] = argument forwarded to the COM slot. No @this: the object is
// reached through the holder and ECX is reloaded from it mid-body.
bool CallInnerMethodWithArg(ShareKEngineHolder* holder, long arg)
{
    ShareKEngine* engine = holder->engine;
    if (engine->flag_394 == 0 || engine->com == 0)
        return true; // shared epilogue: single_call_security_check_cookie_004823EA()
    ComObject* com = (ComObject*)engine->com;
    // call [com->vtable + 0xA0] with (com, arg)
    long result = ((VtblSlot)com->vtable[0xA0 / 4])(com, arg);
    if (result < 0) {
        ComErrorInfo info = { (void*)0x009B3380, (u32)result, 0, 0 };
        throw_exception_thunk(&info, (void*)0x00A32708);
    }
    return true; // shared epilogue: single_call_security_check_cookie_004823EC()
}
// @lift 00482870
// @branches 1
// @indirect 1
// Convention: ECX = 16-bit value, EDX = ShareK object (fastcall-like, no
// stack arguments). No @this because the object enters in EDX.
bool SetInnerMethodMode(unsigned short value, SharekObject* object)
{
    if (object->flag_394 == 0 || object->inner == 0)
        return true; // shared epilogue: single_call_security_check_cookie_0048295F()
    SharekInnerObject* inner = object->inner;
    // call [inner->vtable + 0xD8] with (inner, value)
    long result = ((VtblSlot)inner->vtable[0xD8 / 4])(inner, (long)value);
    object->field_3A2 = value;
    if (result < 0) {
        ComErrorInfo info = { (void*)0x009B3380, (u32)result, 0, 0 };
        throw_exception_thunk(&info, (void*)0x00A32708);
    }
    return true; // shared epilogue: single_call_security_check_cookie_00482961()
}
// ---------------------------------------------------------------------------
// Network state teardown.
// ---------------------------------------------------------------------------
// @lift 00485520
// @branches 13
// @indirect 4
// Convention: this in ECX, copied to EDI. No @this annotation: ECX is later
// reloaded with the map head node, so an offset table keyed on ECX would lie.
void NetworkState::ClearResourceMap()
{
    g_waitForSingleObject(handle_12C, 0xFFFFFFFF); // lock the +0x128 mutex

    if (map_138.size_8 != 0) {
        MapNode* head = map_138.head_4;
        MapNode* node = head->left;
        if (node != head) {
            int liveBlocks = g_liveBlockCount;
            do {
                if (node->value != 0) {
                    g_free(node->value);
                    liveBlocks--;
                }
                node = tree_successor(node); // inlined _Tree successor walk
            } while (node != map_138.head_4);
            g_liveBlockCount = liveBlocks;
        }

        // MSVC _Tree::clear(): destroy and free every node, then reset header.
        MapNode* root = map_138.head_4->parent;
        while (root->color_15 == 0) {
            std_map_node_dtor_00697950(root->right);
            MapNode* left = root->left;
            g_liveBlockCount--;
            g_free(root);
            root = left;
        }
        MapNode* head2 = map_138.head_4;
        head2->parent = head2;
        head2->left = head2;
        head2->right = head2;
        map_138.size_8 = 0;
    }
    g_releaseMutex(handle_12C);
}
// @lift 00483BF0
// @branches 6
// @indirect 25
// Convention: this in ECX, copied to EBX. Destructor of the ShareK network
// state (vtable 0x9B36C8). Every 8-byte pair at N/N+4 is a mutex wrapper: the
// vtable at N is set to 0x00A111E8 and CloseHandle runs on N+4.
NetworkState::~NetworkState()
{
    // vtable = 0x009B36C8
    // map at +0x138: erase every node first
    {
        MapNode* head = map_138.head_4;
        stl_map_erase_node(&map_138, head->left);
        g_liveBlockCount--;
        g_free(head);
    }
    // each mutex wrapper is closed through the CloseHandle IAT slot
    // (g_closeHandle) after its vtable pointer is reset by the wrapper helper.
    for (u32 off = 0x130; off >= 0xC0; off -= 8)
        release_mutex_wrapper(this, off); // pairs 0x130/0x134 down to 0xC0/0xC4
    if (winHttpHandle_84 != 0) {
        g_winHttpCloseHandle(winHttpHandle_84);
        winHttpHandle_84 = 0;
    }
    release_mutex_wrapper(this, 0x88);
    if (handle_78 != 0) {
        g_winHttpCloseHandle(handle_78);
        handle_78 = 0;
    }
    release_mutex_wrapper(this, 0x7C);
    destroy_string_member(this, 0x5C, 0x6C, 0x70);
    destroy_string_member(this, 0x40, 0x50, 0x54);
    destroy_string_member(this, 0x24, 0x34, 0x38);
    if (handle_8 != 0) {
        g_winHttpCloseHandle(handle_8);
        handle_8 = 0;
    }
    release_mutex_wrapper(this, 0xC);
    // SEH prologue/epilogue and /GS cookie elided; 6 conditional jumps are
    // the string-capacity, handle and map-colour guards above.
}
// ---------------------------------------------------------------------------
// String / container helpers.
// ---------------------------------------------------------------------------
// @lift 00485740
// @this ecx
// @class FastWriterView
// @extra 0x0
// @branches 2
// @indirect 3
// this in ECX. Builds a temporary string from the object's first virtual
// result and assigns it to the output string at ESI ([ebp+8] is not used).
bool FastWriterView::WriteValue(MsvcString* out)
{
    // Frame: two MsvcString temporaries and a DefaultValueAllocator whose
    // vtable is 0x009B36AC; [ebp-4] is the SEH state (-1 at exit).
    MsvcString temporary;
    temporary.capacity = 0xF;
    temporary.size = 0;
    temporary.buffer[0] = 0;

    // call [inner_0->vtable + 0] with (inner_0, &temporary)
    void* self = inner_0;
    long value = ((long (__attribute__((thiscall)) *)(void*, void*))(*(void***)self)[0])(self, &temporary);

    MsvcString text;
    text.capacity = 0xF;
    text.size = 0;
    text.buffer[0] = 0;
    FastWriter__dtor_delete_009B36AC(&text); // 0x895640 builds text from temporary
    uses_crt_00404690(out);                  // assign text into the output string

    if (text.capacity >= 0x10) {
        g_free(text.buffer);
        g_liveBlockCount--;
    }
    if (temporary.capacity >= 0x10) {
        g_free(temporary.buffer);
        g_liveBlockCount--;
    }
    DefaultValueAllocator__vtable_init_00893280(&text); // release allocator
    (void)value;
    return true;
}
// @lift 00485B50
// @branches 12
// @indirect 0
// Convention: [ebp+8] = MSVC wide string (inline buffer, +0x10 size,
// +0x14 capacity), EDI = needle length. No @this.
// NOTE: the lift returns the match index when the candidate compares *less*
// than the needle at the first mismatch (the sbb/and/inc sequence leaves ZF
// set), which is preserved verbatim below; the intended relation is not
// established.
int FindWideTokenFromEnd(MsvcWString* text, int length)
{
    if (length == 0)
        return (int)text->size; // lift returns size for an empty needle
    if ((u32)length > text->size)
        return -1;
    int start = (int)(text->size - length);
    wchar_t* data = text->capacity < 8 ? text->buffer : *(wchar_t**)text;
    const wchar_t* needle = (const wchar_t*)0x009B3404;
    wchar_t* p = data + start;
    for (;;) {
        if (*p == L'D') {
            int n = length;
            wchar_t* a = p;
            const wchar_t* b = needle;
            if (n != 0) {
                do {
                    if (*a != *b)
                        break;
                    a++;
                    b++;
                    n--;
                } while (n != 0);
            }
            if (n == 0 || *a < *b) // match, or the lift's less-than path
                return (int)(p - data);
        }
        if (p == (wchar_t*)get_field_0x14_00410100(text))
            return -1;
        p--;
    }
}
// @lift 00485E40
// @branches 6
// @indirect 1
// Convention: ESI = hidden return slot for std::pair<iterator,bool>,
// [ebp+8] = map owner, [ebp+0xC] = key. No @this.
// Structure-first: the red-black insertion and rebalancing are delegated to
// the tree runtime; the observed edges and node fields are documented here.
void MapInsertHelper(void* mapOwner, void* key, void* result)
{
    MapNode* tree = *(MapNode**)((char*)mapOwner + 4);
    MapNode* head = tree;
    MapNode* node = (MapNode*)((char*)tree + 4);
    bool left = true;
    if (node->color_15 == 0) {
        MapNode* found = node;
        u32 keyValue = *(u32*)((char*)key + 0xC);
        while (true) {
            bool goLeft = keyValue < *(u32*)((char*)found + 0xC);
            left = goLeft;
            node = found;
            if (goLeft)
                found = found->left;
            else
                found = found->right;
            if (found->color_15 != 0)
                break;
        }
    }
    // insert-at-leftmost path (lift 0x485E91-0x485EC1):
    if (left) {
        if (node == head->left) {
            msg_map_set_t_too_long_008919C0(head, key);
            MapNode* inserted = *(MapNode**)result; // iterator
            *(u8*)((char*)result + 4) = 1;
            (void)inserted;
            return;
        }
    }
    if ((u32)(node->value) < *(u32*)((char*)key + 0xC)) {
        msg_map_set_t_too_long_008919C0(&head, key);
        *(MapNode**)result = node;
        *(u8*)((char*)result + 4) = 1;
        return;
    }
    if (node->value != 0) {
        clEventLayerSwitch__helper_0088DD80(&node); // rebalance hook on the erased node
    }
    g_liveBlockCount--;
    g_free(node);
    *(MapNode**)result = node;
    *(u8*)((char*)result + 4) = 0;
}
// ---------------------------------------------------------------------------
// COM string helpers: build BSTR arguments, call one engine vtable slot,
// free the BSTRs, throw on a negative HRESULT.
// ---------------------------------------------------------------------------
// @lift 00480A70
// @branches 1
// @indirect 9
// Convention: [ebp+8] = ShareKEngineHolder*; shared epilogue
// single_call_security_check_cookie_00480BB2().
void InitComStrings_00480A70(ShareKEngineHolder* holder)
{
    ShareKEngine* engine = holder->engine;
    if (engine->flag_394 == 0 || engine->com == 0)
        return; // shared epilogue: single_call_security_check_cookie_00480BB0()
    ComObject* com = (ComObject*)engine->com;
    void* b1 = g_sysAllocString(&engine->name_4);
    void* b2 = g_sysAllocString((const wchar_t*)0x009B2EF0);
    void* b3 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    void* b4 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    if (b1 == 0)
        return; // shared epilogue: single_call_security_check_cookie_00480BB0()
    long hr = ((long (__attribute__((thiscall)) *)(void*, void*, void*, void*, void*))com->vtable[0x44 / 4])(com, b1, b2, b3, b4);
    g_sysFreeString(b4);
    g_sysFreeString(b3);
    g_sysFreeString(b2);
    g_sysFreeString(b1);
    if (hr < 0) {
        ComErrorInfo info = { (void*)0x009B3380, (u32)hr, 0, 0 };
        throw_exception_thunk(&info, (void*)0x00A32708);
    }
    // shared epilogue: single_call_security_check_cookie_00480BB2()
}
// @lift 00480BD0
// @branches 1
// @indirect 9
// Convention: [ebp+8] = ShareKEngineHolder*; shared epilogue
// single_call_security_check_cookie_00480D16().
void InitComStrings_00480BD0(ShareKEngineHolder* holder)
{
    ShareKEngine* engine = holder->engine;
    if (engine->flag_394 == 0 || engine->com == 0)
        return; // shared epilogue: single_call_security_check_cookie_00480D14()
    ComObject* com = (ComObject*)engine->com;
    void* b1 = g_sysAllocString((const wchar_t*)0x009B2ED4);
    void* b2 = g_sysAllocString((const wchar_t*)0x009B3310);
    void* b3 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    void* b4 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    if (b1 == 0)
        return; // shared epilogue: single_call_security_check_cookie_00480D14()
    long hr = ((long (__attribute__((thiscall)) *)(void*, void*, void*, void*, void*))com->vtable[0x48 / 4])(com, b4, b3, b2, b1);
    g_sysFreeString(b4);
    g_sysFreeString(b3);
    g_sysFreeString(b2);
    g_sysFreeString(b1);
    if (hr < 0) {
        ComErrorInfo info = { (void*)0x009B3380, (u32)hr, 0, 0 };
        throw_exception_thunk(&info, (void*)0x00A32708);
    }
    // shared epilogue: single_call_security_check_cookie_00480D16()
}
// @lift 00480D40
// @branches 1
// @indirect 9
// Convention: [ebp+8] = ShareKEngineHolder*; shared epilogue
// single_call_security_check_cookie_00480E86().
void InitComStrings_00480D40(ShareKEngineHolder* holder)
{
    ShareKEngine* engine = holder->engine;
    if (engine->flag_394 == 0 || engine->com == 0)
        return; // shared epilogue: single_call_security_check_cookie_00480E84()
    ComObject* com = (ComObject*)engine->com;
    void* b1 = g_sysAllocString((const wchar_t*)0x009B2EF0);
    void* b2 = g_sysAllocString(&engine->name_204);
    void* b3 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    void* b4 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    if (b1 == 0)
        return; // shared epilogue: single_call_security_check_cookie_00480E84()
    long hr = ((long (__attribute__((thiscall)) *)(void*, void*, void*, void*, void*))com->vtable[0x4C / 4])(com, b1, b2, b3, b4);
    g_sysFreeString(b4);
    g_sysFreeString(b3);
    g_sysFreeString(b2);
    g_sysFreeString(b1);
    if (hr < 0) {
        ComErrorInfo info = { (void*)0x009B3380, (u32)hr, 0, 0 };
        throw_exception_thunk(&info, (void*)0x00A32708);
    }
    // shared epilogue: single_call_security_check_cookie_00480E86()
}
// @lift 00480EB0
// @branches 1
// @indirect 9
// Convention: [ebp+8] = ShareKEngineHolder*; shared epilogue
// single_call_security_check_cookie_00480FF6().
void InitComStrings_00480EB0(ShareKEngineHolder* holder)
{
    ShareKEngine* engine = holder->engine;
    if (engine->flag_394 == 0 || engine->com == 0)
        return; // shared epilogue: single_call_security_check_cookie_00480FF4()
    ComObject* com = (ComObject*)engine->com;
    void* b1 = g_sysAllocString((const wchar_t*)0x009B2EF0);
    void* b2 = g_sysAllocString((const wchar_t*)0x009B3214);
    void* b3 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    void* b4 = g_sysAllocString((const wchar_t*)0x009B0EB4);
    if (b1 == 0)
        return; // shared epilogue: single_call_security_check_cookie_00480FF4()
    long hr = ((long (__attribute__((thiscall)) *)(void*, void*, void*, void*, void*))com->vtable[0x50 / 4])(com, b1, b2, b3, b4);
    g_sysFreeString(b4);
    g_sysFreeString(b3);
    g_sysFreeString(b2);
    g_sysFreeString(b1);
    if (hr < 0) {
        ComErrorInfo info = { (void*)0x009B3380, (u32)hr, 0, 0 };
        throw_exception_thunk(&info, (void*)0x00A32708);
    }
    // shared epilogue: single_call_security_check_cookie_00480FF6()
}
// @lift 004BAE70
// @branches 4
// @indirect 2
// Convention: ECX = std::vector<std::string>* out (saved to EDI),
// [ebp+8] = const std::string* text. Splits text on '_'.
void SplitString_004BAE70(void* outVector, MsvcString* text)
{
    *(void**)((char*)outVector + 0) = 0; // vector begin
    *(void**)((char*)outVector + 4) = 0; // vector end
    *(void**)((char*)outVector + 8) = 0; // vector capacity
    char separator = '_';
    int position = string_find_char_0047BCE0(text, &separator, 1, 0);
    if (position == -1) {
        MsvcString tail;
        tail.capacity = 0xF;
        tail.size = 0;
        tail.buffer[0] = 0;
        msg_invalid_string_position_004047D0(&tail, text, (int)text->size, 0);
        crt_helper_004BB880(outVector, &tail);
        if (tail.capacity >= 0x10) {
            g_free(tail.buffer);
            g_liveBlockCount--;
        }
        return;
    }
    do {
        MsvcString part;
        part.capacity = 0xF;
        part.size = 0;
        part.buffer[0] = 0;
        msg_invalid_string_position_004047D0(&part, text, 0, position);
        crt_helper_004BB880(outVector, &part);
        if (part.capacity >= 0x10) {
            g_free(part.buffer);
            g_liveBlockCount--;
        }
        int next = string_find_char_0047BCE0(text, &separator, 1, position + 1);
        if (next == -1) {
            MsvcString tail;
            tail.capacity = 0xF;
            tail.size = 0;
            tail.buffer[0] = 0;
            msg_invalid_string_position_004047D0(&tail, text, (int)text->size - (position + 1), position + 1);
            crt_helper_004BB880(outVector, &tail);
            if (tail.capacity >= 0x10) {
                g_free(tail.buffer);
                g_liveBlockCount--;
            }
            return;
        }
        position = next;
    } while (position != -1);
}
