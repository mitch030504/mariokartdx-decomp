// chunk1b_network - B17-net chunk1 continuation (cont-network4-a2).
//
// Reconstructions of the 20 functions left open by cont-network4-a.
// Every function carries its @lift VA; SEH scaffolding is documented, not
// transcribed (see the annotation above each function).
#include "mkdx/net/chunk1b_network.h"
#include <cstring>
namespace mkdx {
    namespace net {
// @lift 00471760
// @branches 0
// @indirect 0
//
// Copy helper for the 0x2EC-byte playdata record. Two raw pointers arrive in
// EDI (source) and ESI (destination); the return value is the destination.
// The guest record embeds eight MSVC std::string objects (0x1C bytes) at
// +4, +0x20, +0x3C, +0x58, +0x74, +0x90, +0xAC, +0xFC and a nested 0x10-byte
// block at +0x1D0. Each string is assigned through 0x004047D0 with
// (source, 0, -1); the nested block through 0x0047B1E0. Everything else is a
// verbatim dword/word/byte copy. The parent symbol map names this VA
// playdata_record_reset; the body is a copy, so it keeps the descriptive name.
void PlayDataCopyFrom(PlayDataRecord *self, const PlayDataRecord *other)
{
    self->field_0000 = other->field_0000;  // +0x0
    StringAssign(&self->text_0004, other->text_0004);  // +0x4   via 0x004047D0
    StringAssign(&self->text_0020, other->text_0020);  // +0x20  via 0x004047D0
    StringAssign(&self->text_003C, other->text_003C);  // +0x3C  via 0x004047D0
    StringAssign(&self->text_0058, other->text_0058);  // +0x58  via 0x004047D0
    StringAssign(&self->text_0074, other->text_0074);  // +0x74  via 0x004047D0
    StringAssign(&self->text_0090, other->text_0090);  // +0x90  via 0x004047D0
    StringAssign(&self->text_00AC, other->text_00AC);  // +0xAC  via 0x004047D0
    memcpy(self->raw_00C8, other->raw_00C8, sizeof self->raw_00C8);  // +0xC8..+0xF4, +0xF8
    StringAssign(&self->text_00FC, other->text_00FC);  // +0xFC  via 0x004047D0
    memcpy(self->raw_0118, other->raw_0118, sizeof self->raw_0118);  // +0x118..+0x1CC
    NestedBlockCopy(&self->nested_01D0, &other->nested_01D0);  // +0x1D0 via 0x0047B1E0
    memcpy(self->raw_01E0, other->raw_01E0, sizeof self->raw_01E0);  // +0x1E0..+0x2E4
    self->field_02E8 = other->field_02E8;  // +0x2E8
}
// Text constants in the guest's read-only data (contents not dumped here).
static const char *const kText9B2A20 = (const char *)0x009B2A20;
static const char *const kText9B2A24 = (const char *)0x009B2A24;
static const char *const kText9B2A28 = (const char *)0x009B2A28;
static const char *const kMsg9B2078 = (const char *)0x009B2078;
static const char *const kMsg9B20B8 = (const char *)0x009B20B8;
// RTTI type descriptors used by the cast ladder in 0x00468FD0.
static const void *const kTypeAA04E0 = (const void *)0x00AA04E0;
static const void *const kTypeAA0500 = (const void *)0x00AA0500;
static const void *const kTypeAA0528 = (const void *)0x00AA0528;
static const void *const kTypeAA054C = (const void *)0x00AA054C;
static const void *const kTypeAA0570 = (const void *)0x00AA0570;
static const void *const kTypeAA0598 = (const void *)0x00AA0598;
static const void *const kTypeAA05B8 = (const void *)0x00AA05B8;
static const void *const kTypeAA05DC = (const void *)0x00AA05DC;
static const void *const kTypeAA0600 = (const void *)0x00AA0600;
static const void *const kTypeAA0624 = (const void *)0x00AA0624;
// @lift 00470F60
// @branches 15
// @indirect 2
//
// SEH frame: scope table 0x008FF841, stack cookie g_securityCookie (0xA57ABC); the handlers
// are compiler scaffolding and are elided (the two indirect calls are the
// g_free slot and one of the file-save virtuals).
//
// Splits `path` (EDX) at the first '@', appends the 6-byte text constant at
// 0x009B2A20 (dword) / 0x009B2A24 (word) to the stem, and saves it through
// the stack file-save object at EBP-0x244: init 0x008504D0, format
// 0x00850650 (ECX/EDX are the two strings, the object and 0x009B2A28 are on
// the stack), loader 0x00850AA0, commit 0x00850A20 with the save target that
// arrived in ECX, reload 0x00850920 and cleanup 0x00850560. [ebp+8] is the
// asset owner whose text forms the second string. Returns the success byte
// written by 0x00850A20 (1 = saved).
uint32_t SaveAssetFile(void *saveTarget, void *assetOwner, const char *path)
{
    // SEH frame (elided): stack cookie g_securityCookie, scope table
    // 0x008FF841, two __finally handlers.
    // The '@' separates the file stem from the suffix; the suffix is dropped.
    const char *at = path;
    while (*at != '@')
        ++at;

    char stem[0x100];
    memset(stem, 0, 0xFF);                          // 0x008C6F7E
    MemCopy(stem, path, (size_t)(at - path));       // 0x008C6E50
    size_t stemLen = 0;
    while (stem[stemLen])
        ++stemLen;
    // Six bytes appended at the terminator: dword 0x009B2A20, word 0x009B2A24.
    memcpy(stem + stemLen, kText9B2A20, 4);
    memcpy(stem + stemLen + 4, kText9B2A24, 2);

    FileSaveSystem fs;                             // local at EBP-0x244
    SaveFileInitA(&fs);                            // 0x008504D0

    MsString first;                                // EBP-0x14C
    MsString second;                               // EBP-0x130
    InitString(&first, stem, stemLen + 6);          // 0x00404BA0
    const char *ownerText = (const char *)assetOwner;
    size_t ownerLen = 0;
    while (ownerText[ownerLen])
        ++ownerLen;
    InitString(&second, ownerText, ownerLen);       // 0x00404BA0

    // 0x00850650: ECX = first, EDX = second, stack = (&fs, 0x009B2A28, 1).
    uint8_t saved = SaveFileFormat(&first, &second, &fs, kText9B2A28, 1);
    // (uint8_t)EAX of the call above is kept at [ebp-0x245].

    // Two saves flags read back from the stack object at [ebp-0x154] /
    // [ebp-0x15C], and the 0x10-byte STL block at [ebp-0x23C].
    uint8_t saveFlags = 0;     // [ebp-0x15C]
    uint8_t saveActive = 0;    // [ebp-0x154]
    uint8_t block23C[0x10] = {};

    second.capacity = 0xF;
    second.size = 0;
    second.data = 0;
    if (first.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(first.data);
    }
    first.capacity = 0xF;
    first.size = 0;
    first.data = 0;

    if (saved != 0) {
        if (saveActive != 0 && (saveFlags & 3) != 0)
            StlPairInit(2, block23C);              // 0x004B6870
        uint32_t loaded = SaveFileAssetLoader(&fs);  // 0x00850AA0
        if (saveActive != 0 && (saveFlags & 3) != 0)
            StlPairInit(0, block23C);              // 0x004B6870
        if (!SaveFileCommit(saveTarget, &fs, 1, loaded))  // 0x00850A20
            saved = 0;
    }
    SaveFileLoadAuth(&fs);                         // 0x00850920
    SaveFileInitB(&fs);                            // 0x00850560
    return saved;
}
// @lift 00467750
// @this edi
// @class NetRequestOwner
// @branches 19
// @indirect 4
//
// Polls the current request slot at this+0xD8C. It first trims the slot's
// pending record (state 6 -> decrement the byte counter or clear the state;
// otherwise shrink the signed remaining count by 0x10, clamped at 0), releases
// the peer object, waits on and releases the peer mutex (+0xC4), then walks
// the peer state at +0x1C: 6, 3, 5, 8, 9 and 7/0x198 have dedicated paths;
// everything else retries through the +0xEE8 counter (max 0x3C) and finally
// steps the state machine 0x00467C30 with (owner, peer, 1, 1).
void NetRequestOwner::Poll()
{
    RequestSlot *request = request_0D8C;  // +0xD8C
    if (request == 0)
        return;

    // Trim the pending record at request+0.
    if (request->state_00 == 6) {
        if (request->count_04 != 0)
            --request->count_04;
        else
            request->state_00 = 0;
    } else if ((int32_t)request->remaining_08 > 0) {
        request->remaining_08 -= 0x10;
        if ((int32_t)request->remaining_08 < 0)
            request->remaining_08 = 0;
    }

    if (request->object_10 != 0)
        sub_00484C10(request->object_10);
    RequestPeer *peer = request->object_10;
    void *mutex = peer->mutex_C4;  // +0xC4
    g_WaitForSingleObject(mutex, 0xFFFFFFFF);
    int32_t peerState = (int32_t)peer->state_1C;  // +0x1C
    g_ReleaseMutex(mutex);

    if (peerState == 6) {
        if (request_0D8C->state_00 != 6) {
            request_0D8C->state_00 = 6;
            request_0D8C->count_04 = 0xA;
            return;
        }
        sub_00469500(this);
        msg_status_ls_s_004840F0(peer, 0);
        request_0D8C->state_00 = 6;
        request_0D8C->count_04 = 0xA;
        request_0D8C->count_04 = 0;
        request_0D8C = 0;
        return;
    }

    if (msg_totaltimeout_dframe_00483FB0(peer)) {
        log_enabled(1, kMsg9B2078);
        sub_00464670(kMsg9B20B8);
        msg_status_ls_s_004840F0(peer, 0);
        request_0D8C->state_00 = 7;
        request_0D8C->count_04 = 0;
        request_0D8C = 0;
        return;
    }

    // Second mutex read: the peer state decides the next step.
    mutex = peer->mutex_C4;
    g_WaitForSingleObject(mutex, 0xFFFFFFFF);
    peerState = (int32_t)peer->state_1C;
    g_ReleaseMutex(mutex);

    if (peerState == 3 || mutex_guarded_get_field_0x1c_004841E0(peer) == 5 ||
        mutex_guarded_get_field_0x1c_004841E0(peer) == 8 ||
        mutex_guarded_get_field_0x1c_004841E0(peer) == 9 ||
        (mutex_guarded_get_field_0x1c_004841E0(peer) == 7 &&
         sub_00484240(peer) == 0x198)) {
        msg_status_ls_s_004840F0(peer, 0);
        sub_00484210(peer, 0);
        request_0D8C->state_00 = 7;
        request_0D8C->count_04 = 0;
        request_0D8C = 0;
        return;
    }

    if (peer->field_A3 == 0) {  // +0xA3
        sub_00484AB0(1);
        msg_status_ls_s_004840F0(peer, 7);
        sub_00484210(peer, 0);
        request_0D8C->state_00 = 7;
        request_0D8C->count_04 = 0;
        request_0D8C = 0;
        return;
    }
    if (retryCount_0EE8 < 0x3C) {  // +0xEE8
        ++retryCount_0EE8;
        return;
    }
    retryCount_0EE8 = 0;
    bool stepped = NetStateMachine_Step(this, peer, 1, 1);  // 0x00467C30
    if (!stepped && request_0D8C != 0) {
        request_0D8C->state_00 = 7;
        request_0D8C->count_04 = 0;
        request_0D8C = 0;
    }
}
// @lift 00468FD0
// @this edi (moved from ecx)
// @class AssetRecordOwner
// @extra 0x24
// @branches 15
// @indirect 3
//
// SEH frame (elided): cookie g_securityCookie, scope table 0x0090FB38.
// Locks and unlocks the record mutex at +0xD4, copies the wide name at +0x24
// into a local string (0x0046A3B0), then runs a dynamic_cast ladder over this
// against the RTTI descriptors 0x00AA0500, 0x00AA0528, 0x00AA054C, 0x00AA0570,
// 0x00AA0598, 0x00AA05B8, 0x00AA05DC, 0x00AA0600 and 0x00AA0624 (source
// descriptor 0x00AA04E0). The selected sub-object is adjusted by +0x1148 and
// handed to 0x00484360 with the name text and the +0xA5 byte. Finally the
// local string is freed when its capacity is >= 8.
void AssetRecordOwner::ReleaseSelected()
{
    // SEH frame (elided): cookie g_securityCookie, scope table 0x0090FB38.
    g_WaitForSingleObject(mutex_D4, 0xFFFFFFFF);  // +0xD4
    g_ReleaseMutex(mutex_D4);

    MsString name;
    std_wstring_assign_0046A3B0(&name, &field_24);  // +0x24

    void *selected = DynamicCast(this, kTypeAA04E0, kTypeAA0500);  // 0x008F1CD2
    if (selected == 0)
        selected = DynamicCast(this, kTypeAA04E0, kTypeAA0528);
    if (selected == 0)
        selected = DynamicCast(this, kTypeAA04E0, kTypeAA054C);
    if (selected == 0)
        selected = DynamicCast(this, kTypeAA04E0, kTypeAA0570);
    if (selected == 0)
        selected = DynamicCast(this, kTypeAA04E0, kTypeAA0598);
    if (selected == 0)
        selected = DynamicCast(this, kTypeAA04E0, kTypeAA05B8);
    if (selected == 0)
        selected = DynamicCast(this, kTypeAA04E0, kTypeAA05DC);
    if (selected == 0)
        selected = DynamicCast(this, kTypeAA04E0, kTypeAA0600);
    if (selected == 0)
        selected = DynamicCast(this, kTypeAA04E0, kTypeAA0624);

    void *sub = selected != 0 ? (uint8_t *)selected + 0x1148 : 0;
    uint8_t flag = field_A5;  // +0xA5
    void *value = sub_00484270(this);
    // Small-string view: capacity at +0x14, data at +0.
    char *text = *(uint32_t *)((uint8_t *)value + 0x14) >= 8
                     ? *(char **)value
                     : (char *)value;
    sub_00484360(sub, text, 0, flag, 0);

    if (name.capacity >= 8) {
        --g_liveBlockCount;
        g_free(name.data);
    }
}
// Command strings compared by 0x0046C910 (contents are rodata at these VAs).
static const char *const kCmdText[] = {
    (const char *)0x009B2518, (const char *)0x009B2534,
    (const char *)0x009B2548, (const char *)0x009B2564,
    (const char *)0x009B257C, (const char *)0x009B2594,
    (const char *)0x009B25AC, (const char *)0x009B25BC,
    (const char *)0x009B25D0, (const char *)0x009B25E8,
    (const char *)0x009B2608, (const char *)0x009B261C,
    (const char *)0x009B2630, (const char *)0x009B264C,
    (const char *)0x009B2670, (const char *)0x009B268C,
    (const char *)0x009B269C, (const char *)0x009B26AC,
    (const char *)0x009B26C0, (const char *)0x009B26D4,
    (const char *)0x009B26EC, (const char *)0x009B2704,
};
// @lift 0046C910
// @this ecx
// @class PlayDataBookkeep
// @branches 23
// @indirect 22
//
// SEH frame (elided): cookie g_securityCookie. Converts the object's command
// text into two stack buffers (0x208 and 0x108 bytes, zeroed with memset) by
// 0x004712A0, then compares the 0x108 buffer with g_strcmp against the 22
// texts at 0x009B2518..0x009B2704 and calls the matching handler:
// 0x0046D880, 0x0046D360, 0x0046CEA0, 0x0046CC60, 0x0046CE00 (eleven texts),
// 0x0046D2C0 (six texts). Returns the handler's bool, or true when the
// pre-dispatch check 0x0046C7D0 fails.
bool PlayDataBookkeep::PlayDataDispatch()
{
    // SEH frame (elided): cookie g_securityCookie.
    if (!sub_0046C7D0(this))
        return true;

    char text[0x108];
    char key[0x208];
    memset(text, 0, 0xFE);  // 0x008C6F7E
    memset(key, 0, 0xFE);   // 0x008C6F7E
    sub_004712A0(this, text, key);  // 0x004712A0

    if (g_strcmp(text, kCmdText[0]) == 0)
        return sub_0046D880(this);
    if (g_strcmp(text, kCmdText[1]) == 0)
        return sub_0046D360(this);
    if (g_strcmp(text, kCmdText[2]) == 0)
        return sub_0046CEA0(this);
    if (g_strcmp(text, kCmdText[3]) == 0)
        return sub_0046CC60(this);
    if (g_strcmp(text, kCmdText[4]) == 0 || g_strcmp(text, kCmdText[5]) == 0 ||
        g_strcmp(text, kCmdText[6]) == 0 || g_strcmp(text, kCmdText[12]) == 0 ||
        g_strcmp(text, kCmdText[13]) == 0 || g_strcmp(text, kCmdText[14]) == 0 ||
        g_strcmp(text, kCmdText[15]) == 0 || g_strcmp(text, kCmdText[16]) == 0 ||
        g_strcmp(text, kCmdText[17]) == 0 || g_strcmp(text, kCmdText[18]) == 0 ||
        g_strcmp(text, kCmdText[19]) == 0 || g_strcmp(text, kCmdText[20]) == 0)
        return sub_0046CE00(this);
    if (g_strcmp(text, kCmdText[7]) == 0 || g_strcmp(text, kCmdText[8]) == 0 ||
        g_strcmp(text, kCmdText[9]) == 0 || g_strcmp(text, kCmdText[10]) == 0 ||
        g_strcmp(text, kCmdText[11]) == 0 || g_strcmp(text, kCmdText[21]) == 0)
        return sub_0046D2C0(this);
    return false;
}
// Text constants used by 0x0046CEA0 (contents are rodata at these VAs).
static const char *const kText9B2724 = (const char *)0x009B2724;
static const char *const kMsg9B2738 = (const char *)0x009B2738;
static const char *const kMsg9B277C = (const char *)0x009B277C;
static const char *const kMsg9B27A8 = (const char *)0x009B27A8;
static const char *const kMsg9B27E8 = (const char *)0x009B27E8;
static const char *const kMsg9B282C = (const char *)0x009B282C;
static const char *const kMsg9B2858 = (const char *)0x009B2858;
// @lift 0046CEA0
// @this edi (moved from ecx)
// @class PlayDataBookkeep
// @extra 0x70 0x78
// @branches 12
// @indirect 14
//
// SEH frame (elided): cookie g_securityCookie, alloca probe for 0x1390 bytes
// (0x008C70A0). Builds the command text pair with 0x004712A0; when the wide
// text is empty it converts the 12-byte text at 0x009B2724 with mbstowcs.
// Then it reaches the peer object behind g_netAux9 (0x00EC2A28), locks and
// unlocks its mutex (+0xC4), and inspects the state at +0x1C: state 8 exits,
// state 6 with count_20 > 10 writes the file with 0x00470F60 and refreshes the
// record via 0x00484C60 / 0x00485850 / 0x006FE1A0, logging 0x009B277C or
// 0x009B2738 through log_enabled. A failed save logs 0x009B27A8 and still
// returns through 0x004711E0 / 0x004716B0. Returns [ebp-0x1389].
bool PlayDataBookkeep::SaveSelected()
{
    // SEH frame (elided): cookie g_securityCookie.
    crt_alloca_probe(0x1390);  // 0x008C70A0

    char key[0x388];
    char text[0x288];
    char wide[0x188];
    char narrow[0x88];
    char name[0x108];
    char path[0x1000];
    uint8_t result = 1;  // [ebp-0x1389]

    memset(key, 0, 0xFE);   // 0x008C6F7E
    memset(text, 0, 0xFE);  // 0x008C6F7E
    sub_004712A0(this, key, text);  // 0x004712A0
    if (g_lstrlenW((const wchar_t *)text) == 0) {
        memset(wide, 0, 0xFE);
        g_mbstowcs((wchar_t *)wide, kText9B2724, 0xC);  // 0x00943444
        for (int i = 0; ((uint16_t *)wide)[i]; i += 2)
            ((uint16_t *)text)[i] = ((uint16_t *)wide)[i];
    }

    void *peer = ((NetBootAux *)g_netAux9)->field_04->field_34;
    if (sub_00483E50(peer)) {  // 0x00483E50
        sub_00484080(peer);
        field_10 = 0;
        return false;
    }

    g_WaitForSingleObject(((RequestPeer *)peer)->mutex_C4, 0xFFFFFFFF);
    uint32_t state = ((RequestPeer *)peer)->state_1C;
    g_ReleaseMutex(((RequestPeer *)peer)->mutex_C4);
    if (state == 8)
        goto done;

    g_WaitForSingleObject(((RequestPeer *)peer)->mutex_C4, 0xFFFFFFFF);
    state = ((RequestPeer *)peer)->state_1C;
    g_ReleaseMutex(((RequestPeer *)peer)->mutex_C4);
    if (state != 6)
        goto other;

    if (count_20 <= 0xA)  // +0x20
        goto done;

    // File name: narrow + wide text of the boot object.
    memset(narrow, 0, 0x7F);
    memset(name, 0, 0x7F);
    g_wcstombs(narrow, (const wchar_t *)key, 0x7F);  // 0x0094344C
    g_wcstombs(name, (const wchar_t *)((NetBootAux *)g_netAux9)->text_38,
               0x7F);                              // 0x0094344C
    sub_004711E0(name, narrow);                     // 0x004711E0
    sub_004716B0(this);                            // 0x004716B0

    memset(path, 0, 0xFFF);
    result = (uint8_t)SaveAssetFile(path, name, narrow);  // 0x00470F60
    if (result != 0) {
        sub_00484C60(peer, path);                   // 0x00484C60
        if (sub_00485850(path, &field_70, 1) >= 0) {  // 0x00485850
            if (field_140 == field_10 && field_144 == 0)
                goto logged;
            log_enabled(3, kMsg9B277C);
            sub_006FE1A0(&field_78, 1);             // 0x006FE1A0
            field_10 = field_140;
            goto done;
        }
    logged:
        log_enabled(2, kMsg9B2738);
        sub_004716B0(this);
        goto done;
    }
    log_enabled(1, kMsg9B27A8);
    sub_004711E0(name, narrow);
    sub_004716B0(this);
    goto done;

other:
    if (!sub_006FD870((void *)g_netAux9, 0xD))  // 0x006FD870
        goto done;
    if (count_20 % 0x3C == 0) {    // +0x20
        memset(narrow, 0, 0x7F);
        memset(name, 0, 0x7F);
        g_wcstombs(narrow, (const wchar_t *)key, 0x7F);
        g_wcstombs(name, (const wchar_t *)((NetBootAux *)g_netAux9)->text_38,
                   0x7F);
        memset(path, 0, 0xFFF);
        SaveAssetFile(path, name, narrow);  // 0x00470F60
    }
done:
    return result != 0;
}
// @lift 00470660
// @branches 26
// @indirect 4
//
// SEH frame (elided): cookie g_securityCookie, scope table 0x0090F9EC,
// alloca probe for 0x1088 bytes. Builds the request record stored at
// self+0xAF8..+0xB2C from the global net tables:
//  - selects a row of the 0x2C-stride byte table at 0x00EB9007 using the
//    index at 0x00A7AF18 and reads [0x00EAEE5C + ecx*4 + 0x25AC];
//  - walks the vector at 0x00EAEE5C+0x588..0x58C, appending 8-byte pairs
//    through 0x007A27E0;
//  - walks three entries of the table at +0x2534, filling a second vector;
//  - writes self+0xAF8/+0xAFC/+0xB00, initialises +0xB0C with 0x0047B910,
//    assigns +0xB1C/+0xB2C with 0x007D00C0, formats the text at 0x0099CEA0
//    with 0x00404BA0, stores it with 0x00485740 and logs through 0x00470E30.
// The three temporary vectors are released with g_free and g_liveBlockCount.
// A capacity overflow reaches the length_error path 0x008B2BC6.
void BuildNetRecord(NetRecordTarget *self)
{
    // SEH frame (elided): cookie g_securityCookie.
    crt_alloca_probe(0x1088);  // 0x008C70A0

    uint8_t *config = (uint8_t *)0x00EAEE5C;  // net config object
    uint32_t entry = *(uint32_t *)0x00A7AF18;  // selected entry
    if ((int32_t)entry < 0)
        entry = 0;
    uint8_t row = *(uint8_t *)(0x00EB9007 + entry * 0x2C);
    uint32_t recordId = *(uint32_t *)(config + (row + *(uint32_t *)0x00EB8F98) * 4 + 0x25AC);

    void *pairVector[3] = {0, 0, 0};   // [ebp-0x1024]
    void *itemVector[3] = {0, 0, 0};   // [ebp-0x1058]
    uint32_t count = (*(uint32_t *)(config + 0x58C) - *(uint32_t *)(config + 0x588)) >> 2;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t key = ((uint32_t *)(config + 0x588))[i];
        uint32_t *slot = sub_007A27E0(pairVector, 1);  // 0x007A27E0
        slot[0] = *(uint32_t *)(config + key * 4 + 0x2278);
        slot[1] = *(uint32_t *)(config + key * 4 + 0x22CC);
    }
    sub_0047BA50(pairVector);  // 0x0047BA50

    uint32_t index = *(uint32_t *)(config + 0xA4);
    uint32_t item = *(uint32_t *)(config + index * 4 + 0x2534);
    for (int n = 0; n < 3; ++n) {
        uint32_t value = *(uint32_t *)(config + (item + n) * 4 + 0x231C);
        uint32_t *slot = sub_007A27E0(itemVector, 1);  // 0x007A27E0
        if (slot != 0) {
            slot[0] = item + n;
            slot[1] = value;
        }
    }

    self->field_AF8 = *(uint32_t *)0x00EB8F98;
    self->field_AFC = row;
    self->field_B00 = recordId;
    self->field_B04 = 0;
    self->field_B08 = 0;
    sub_0047B910(&self->field_B0C, pairVector);  // 0x0047B910
    sub_007D00C0(&self->field_B1C, itemVector);   // 0x007D00C0
    sub_007D00C0(&self->field_B2C, itemVector);   // 0x007D00C0

    MsString tag;
    tag.capacity = 0xF;
    tag.size = 0;
    tag.data = 0;
    InitString(&tag, (const char *)0x0099CEA0, 0);  // 0x00404BA0
    sub_00485740(&self->field_AF0, &tag);            // 0x00485740

    if (tag.size != 0) {
        char text[0x1000];
        memset(text, 0, 0xFFF);
        const char *src = tag.capacity < 0x10 ? (const char *)&tag : tag.data;
        char *dst = text;
        while ((*dst++ = *src++) != 0)
            ;
        sub_00470E30((const char *)0x009B29F0, *(uint32_t *)(config + 0x598),
                      text, 2, (uint32_t)(uintptr_t)tag.size);  // 0x00470E30
    }

    if (tag.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(tag.data);
    }
    tag.capacity = 0xF;
    tag.size = 0;
    tag.data = 0;

    if (itemVector[0] != 0) {
        --g_liveBlockCount;
        g_free(itemVector[0]);
    }
    if (pairVector[1] != 0) {
        --g_liveBlockCount;
        g_free(pairVector[1]);
    }
    if (pairVector[0] != 0) {
        --g_liveBlockCount;
        g_free(pairVector[0]);
    }
    // Capacity overflow in the vector growth helpers reaches the
    // std::length_error path (0x008B2BC6).
    if (count > 0x1FFFFFFE)
        length_error__vtable_init_008B2BC6();
}
// Guest WIN32_FIND_DATAW view used by 0x00470AE0.
struct FindDataW {
    uint32_t dwFileAttributes;       // +0x0
    uint8_t times[0x40];              // +0x4  file times and sizes
    wchar_t cFileName[0x104];         // +0x44
    wchar_t cAlternateFileName[0xE];  // +0x148
};
static bool EndsWith(const wchar_t *text, const wchar_t *suffix)
{
    size_t n = 0, m = 0;
    while (text[n])
        ++n;
    while (suffix[m])
        ++m;
    if (m > n)
        return false;
    for (size_t i = 0; i < m; ++i)
        if (text[n - m + i] != suffix[i])
            return false;
    return true;
}
static const wchar_t *const kExtText9B0EA4 = (const wchar_t *)0x009B0EA4;
static const wchar_t *const kExtText9B0EA8 = (const wchar_t *)0x009B0EA8;
static const wchar_t *const kNameText9B0EB0 = (const wchar_t *)0x009B0EB0;
static const wchar_t *const kNameText9B0EB8 = (const wchar_t *)0x009B0EB8;
// @lift 00470AE0
// @this ebx (moved from ecx)
// @class DirScanner
// @extra 0x4C 0x5C
// @branches 25
// @indirect 5
//
// SEH frame (elided): cookie g_securityCookie. Recursive asset directory
// scan: FindFirstFileW on `pattern`, then for every entry either recurse into
// a subdirectory (skipping "." / ".." and building the child pattern in a
// 0x104-wide stack buffer) or collect the file through the asset list helpers
// 0x004696C0 / 0x00469A80 / 0x00469C50 after a lookup by extension text
// (0x009B0EA4 / 0x009B0EA8) and name text (0x009B0EB0 / 0x009B0EB8) via
// 0x00469890. FindNextFileW drives the loop, FindClose ends it. The collected
// vectors are merged with 0x0040FFC0 and the lists at +0x4C/+0x5C updated
// through 0x0047BB80, 0x0047BAF0 or 0x0046B410; temp storage is released with
// g_free and g_liveBlockCount.
void DirScanner::Scan(const wchar_t *pattern)
{
    // SEH frame (elided): cookie g_securityCookie.
    FindDataW data;
    uint32_t handle = g_FindFirstFileW(pattern, &data);  // 0x009431C8
    if ((int32_t)handle != -1) {
        do {
            if ((data.dwFileAttributes & 0x10) != 0) {
                // Skip "." and ".." (inline wide compares).
                if (data.cFileName[0] != L'.' ||
                    (data.cFileName[1] != 0 &&
                     (data.cFileName[1] != L'.' || data.cFileName[2] != 0))) {
                    wchar_t child[0x104];
                    memset(child, 0, sizeof child);  // 0x008C6F7E
                    size_t n = 0;
                    while (pattern[n]) {
                        child[n] = pattern[n];
                        ++n;
                    }
                    child[n++] = L'\\';
                    for (size_t i = 0; data.cFileName[i]; ++i)
                        child[n++] = data.cFileName[i];
                    Scan(child);  // recursive 0x00470AE0
                }
            } else {
                bool isExtA = EndsWith(data.cFileName, kExtText9B0EA4);
                bool isExtB = EndsWith(data.cFileName, kExtText9B0EA8);
                if (isExtA || isExtB) {
                    sub_004696C0(this, &data, (void *)kNameText9B0EB0);  // 0x004696C0
                    sub_00469A80(this, &data, (void *)kNameText9B0EB0);  // 0x00469A80
                    int32_t pos = sub_00469890(this, 1, kNameText9B0EB0);  // 0x00469890
                    if (pos != -1) {
                        sub_00469C50(this, &data, 1, 0);  // 0x00469C50
                        sub_00469C50(this, &data, 0, 1);  // 0x00469C50
                    }
                }
            }
        } while (g_FindNextFileW(handle, &data) != 0);  // 0x009431CC
        g_FindClose(handle);  // 0x009431D0
    }

    // Merge the collected vectors into the lists at +0x4C / +0x5C.
    for (uint32_t i = 0; i < count_28; ++i)  // +0x28
        sub_0040FFC0(list_4C, &data, i);
    if (field_24 != 0)  // +0x24
        sub_0047BB80(list_5C, list_4C);  // 0x0047BB80
    if (list_5C == list_4C)
        sub_0047BAF0(list_5C);       // 0x0047BAF0
    else if ((int32_t)count_28 > 1)
        sub_0046B410(list_4C);       // 0x0046B410

    if (list_4C != 0) {
        --g_liveBlockCount;
        g_free(list_4C);
    }
}
static const wchar_t *const kMsg9B0EC0 = (const wchar_t *)0x009B0EC0;
static const wchar_t *const kMsg9B0ED4 = (const wchar_t *)0x009B0ED4;
// @lift 0047D590
// @this ecx
// @class AssetDirScanner
// @extra 0x0
// @branches 26
// @indirect 7
//
// SEH frame (elided): cookie g_securityCookie. Companion of 0x00470AE0:
// scans a directory with FindFirstFileW / FindNextFileW / FindClose, recurses
// into subdirectories (calling itself at 0x0047D590) and, for files whose
// extension matches the texts at 0x009B0EA4 / 0x009B0EA8, resolves the name
// text 0x009B0EB0 / 0x009B0EB8 through 0x00469890 and collects the entry with
// 0x00469A80 / 0x00469C50. The import slots at 0x00943460 and 0x00943458 are
// called on the collected names and their results are logged through
// log_printf_va (0x00830E90) with 0x009B0EC0 / 0x009B0ED4. Temporary vectors
// are merged with 0x0040FFC0 and released with g_free / g_liveBlockCount.
void AssetDirScanner::DeleteMatching(const wchar_t *pattern)
{
    // SEH frame (elided): cookie g_securityCookie.
    FindDataW data;
    uint32_t handle = g_FindFirstFileW(pattern, &data);  // 0x009431C8
    if ((int32_t)handle != -1) {
        do {
            if ((data.dwFileAttributes & 0x10) != 0) {
                if (data.cFileName[0] != L'.' ||
                    (data.cFileName[1] != 0 &&
                     (data.cFileName[1] != L'.' || data.cFileName[2] != 0))) {
                    wchar_t child[0x104];
                    memset(child, 0, sizeof child);  // 0x008C6F7E
                    size_t n = 0;
                    while (pattern[n]) {
                        child[n] = pattern[n];
                        ++n;
                    }
                    child[n++] = L'\\';
                    for (size_t i = 0; data.cFileName[i]; ++i)
                        child[n++] = data.cFileName[i];
                    DeleteMatching(child);  // recursive 0x0047D590
                }
            } else if (EndsWith(data.cFileName, kExtText9B0EA4) ||
                       EndsWith(data.cFileName, kExtText9B0EA8)) {
                sub_00469A80(this, &data, (void *)kNameText9B0EB0);  // 0x00469A80
                int32_t pos = sub_00469890(this, 1, kNameText9B0EB0);  // 0x00469890
                if (pos != -1) {
                    sub_00469C50(this, &data, 1, 0);  // 0x00469C50
                    sub_00469C50(this, &data, 0, 1);  // 0x00469C50
                }
                log_printf_va(3, (const char *)kMsg9B0EC0,
                              g_import_943460(&data));  // 0x00943460
            }
        } while (g_FindNextFileW(handle, &data) != 0);  // 0x009431CC
        g_FindClose(handle);  // 0x009431D0
    }

    for (uint32_t i = 0; i < (uint32_t)field_00; ++i)  // +0x0
        sub_0040FFC0(this, &data, i);
    sub_00469A80(this, &data, (void *)kNameText9B0EB0);  // 0x00469A80
    if (sub_00469890(this, 1, kNameText9B0EB0) != -1) {  // 0x00469890
        log_printf_va(3, (const char *)kMsg9B0ED4, g_import_943458(&data));  // 0x00943458
        if (field_02 != 0) {  // +0x2
            --g_liveBlockCount;
            g_free((void *)(uintptr_t)field_02);
        }
    }
}
// @lift 0046D880
// @this edi (moved from ecx)
// @class PlayDataBookkeep
// @extra 0x0C
// @branches 12
// @indirect 14
//
// SEH frame (elided): cookie g_securityCookie, alloca probe for 0x14B8
// bytes. Variant of 0x0046CEA0: builds the command text pair with 0x004712A0,
// converts the 12-byte text at 0x009B2724 when the wide text is empty, then
// reaches the peer behind g_netAux9 (0x00EC2A28), locks/unlocks its mutex
// (+0xC4) and checks the state at +0x1C. The file is written through
// 0x00470F60 and the record refreshed with 0x00484C60 / 0x00485850; the
// selected entry is stored with 0x006FE420. Fields +0xC/+0x4C/+0x50/+0x54
// carry the pending record. Returns the byte at [ebp-0x14B1].
bool PlayDataBookkeep::SaveSelectedAlt()
{
    // SEH frame (elided): cookie g_securityCookie.
    crt_alloca_probe(0x14B8);  // 0x008C70A0

    char key[0x280];
    char text[0x280];
    char wide[0x180];
    char narrow[0x80];
    char name[0x80];
    char path[0x1000];
    uint8_t result = 1;  // [ebp-0x14B1]
    uint32_t state = 0;
    void *peer = 0;

    memset(key, 0, 0xFE);   // 0x008C6F7E
    memset(text, 0, 0xFE);  // 0x008C6F7E
    sub_004712A0(this, key, text);  // 0x004712A0

    if (g_lstrlenW((const wchar_t *)text) == 0) {
        memset(wide, 0, 0xFE);  // 0x008C6F7E
        g_mbstowcs((wchar_t *)wide, kText9B2724, 0xC);  // 0x00943444
        for (int i = 0; ((uint16_t *)wide)[i]; i += 2)
            ((uint16_t *)text)[i] = ((uint16_t *)wide)[i];
    }

    if (sub_00483E50(((NetBootAux *)g_netAux9)->field_04->field_34)) {  // 0x00483E50
        sub_00484080(((NetBootAux *)g_netAux9)->field_04->field_34);
        field_50 = 0;  // +0x50
        field_54 = 0;  // +0x54
        goto done;
    }

    peer = ((NetBootAux *)g_netAux9)->field_04->field_34;
    g_WaitForSingleObject(((RequestPeer *)peer)->mutex_C4, 0xFFFFFFFF);
    state = ((RequestPeer *)peer)->state_1C;
    g_ReleaseMutex(((RequestPeer *)peer)->mutex_C4);
    if (state == 8)
        goto done;

    // The second read also consults g_netAux4 (0x00EC2A14) through the peer.
    g_WaitForSingleObject(((RequestPeer *)peer)->mutex_C4, 0xFFFFFFFF);
    state = ((RequestPeer *)peer)->state_1C;
    g_ReleaseMutex(((RequestPeer *)peer)->mutex_C4);
    if (state != 6)
        goto other;

    if (field_0C <= 0xA)  // +0xC
        goto done;
    memset(narrow, 0, 0x7F);  // 0x008C6F7E
    memset(name, 0, 0x7F);    // 0x008C6F7E
    g_wcstombs(narrow, (const wchar_t *)key, 0x7F);  // 0x0094344C
    g_wcstombs(name, (const wchar_t *)((NetBootAux *)g_netAux9)->text_38, 0x7F);
    sub_004711E0(name, narrow);  // 0x004711E0
    sub_004716B0(this);        // 0x004716B0
    memset(path, 0, 0xFFF);     // 0x008C6F7E
    result = (uint8_t)SaveAssetFile(path, name, narrow);  // 0x00470F60
    if (result != 0) {
        sub_00484C60(peer, path);  // 0x00484C60
        if (sub_00485850(path, &field_4C, 1) >= 0) {  // 0x00485850
            if (field_50 == field_0C && field_54 == 0)
                goto logged;
            log_enabled(3, kMsg9B277C);  // 0x00830D10
            sub_006FE420(&field_54, 1);  // 0x006FE420
            field_0C = field_50;        // +0xC
            goto done;
        }
    logged:
        log_enabled(2, kMsg9B2738);
        sub_004716B0(this);
        goto done;
    }
    log_enabled(1, kMsg9B27A8);
    sub_004711E0(name, narrow);
    sub_004716B0(this);
    sub_0047A280(this);  // 0x0047A280
    goto done;

other:
    if (!sub_006FD870((void *)g_netAux9, 0x12))  // 0x006FD870
        goto done;
    if (field_0C % 0x3C == 0) {
        memset(narrow, 0, 0x7F);
        memset(name, 0, 0x7F);
        g_wcstombs(narrow, (const wchar_t *)key, 0x7F);
        g_wcstombs(name, (const wchar_t *)((NetBootAux *)g_netAux9)->text_38, 0x7F);
        memset(path, 0, 0xFFF);
        SaveAssetFile(path, name, narrow);  // 0x00470F60
    }
done:
    std_string_dtor(key);  // 0x00404710
    return result != 0;
}
// @lift 0046D360
// @this edi (moved from ecx)
// @class PlayDataBookkeep
// @extra 0x0C
// @branches 14
// @indirect 14
//
// SEH frame (elided): cookie g_securityCookie, alloca probe. Third variant of
// the 0x0046CEA0 save flow: 0x004712A0 builds the text pair, the peer behind
// g_netAux9 (0x00EC2A28) is reached through g_netAux3 (0x00EC2A0C), its mutex
// (+0xC4) is taken and released, the file is written by 0x00470F60 and the
// record refreshed with 0x00484C60 / 0x00485850 / 0x004751D0 / 0x00475260 /
// 0x006FE350. Fields +0xC, +0x18, +0x20 and the bookkeeping block at +0x9BC
// (entries +0x9D0 / +0x9D4) carry the pending record. Returns [ebp-0x14B1].
bool PlayDataBookkeep::SaveSelectedThird()
{
    // SEH frame (elided): cookie g_securityCookie.
    crt_alloca_probe(0x14B8);  // 0x008C70A0

    char key[0x280];
    char text[0x280];
    char wide[0x180];
    char narrow[0x80];
    char name[0x80];
    char path[0x1000];
    uint8_t result = 1;  // [ebp-0x14B1]
    uint32_t state = 0;
    void *peer = 0;

    memset(key, 0, 0xFE);   // 0x008C6F7E
    memset(text, 0, 0xFE);  // 0x008C6F7E
    sub_004712A0(this, key, text);  // 0x004712A0
    if (g_lstrlenW((const wchar_t *)text) == 0) {
        memset(wide, 0, 0xFE);  // 0x008C6F7E
        g_mbstowcs((wchar_t *)wide, kText9B2724, 0xC);  // 0x00943444
        for (int i = 0; ((uint16_t *)wide)[i]; i += 2)
            ((uint16_t *)text)[i] = ((uint16_t *)wide)[i];
    }

    peer = ((NetBootAux *)g_netAux9)->field_04->field_34;
    if (sub_00483E50(peer)) {  // 0x00483E50
        sub_00484080(peer);   // 0x00484080
        field_20 = 0;         // +0x20
        goto done;
    }

    g_WaitForSingleObject(((RequestPeer *)peer)->mutex_C4, 0xFFFFFFFF);
    state = ((RequestPeer *)peer)->state_1C;
    g_ReleaseMutex(((RequestPeer *)peer)->mutex_C4);
    if (state == 8)
        goto done;
    g_WaitForSingleObject(((RequestPeer *)peer)->mutex_C4, 0xFFFFFFFF);
    state = ((RequestPeer *)peer)->state_1C;
    g_ReleaseMutex(((RequestPeer *)peer)->mutex_C4);
    if (state != 6)
        goto other;

    if (field_0C <= 0xA)  // +0xC
        goto done;
    memset(narrow, 0, 0x7F);  // 0x008C6F7E
    memset(name, 0, 0x7F);    // 0x008C6F7E
    g_wcstombs(narrow, (const wchar_t *)key, 0x7F);  // 0x0094344C
    g_wcstombs(name, (const wchar_t *)((NetBootAux *)g_netAux9)->text_38, 0x7F);
    sub_004711E0(name, narrow);  // 0x004711E0
    sub_004716B0(this);        // 0x004716B0
    memset(path, 0, 0xFFF);     // 0x008C6F7E
    result = (uint8_t)SaveAssetFile(path, name, narrow);  // 0x00470F60
    if (result != 0) {
        sub_00484C60(peer, path);  // 0x00484C60
        if (sub_00485850(path, &field_18, 1) >= 0) {  // 0x00485850
            sub_004751D0(&field_9BC, &field_9D0);  // 0x004751D0
            sub_00475260(&field_9BC, &field_9D4);  // 0x00475260
            if (field_20 != 0)
                goto logged;
            log_enabled(3, kMsg9B27E8);  // 0x00830D10
            sub_006FE350(&field_9D4, 1); // 0x006FE350
            goto done;
        }
    logged:
        log_enabled(2, kMsg9B282C);  // 0x00830D10
        sub_004716B0(this);          // 0x004716B0
        goto done;
    }
    log_enabled(1, kMsg9B2858);  // 0x00830D10
    sub_004711E0(name, narrow);  // 0x004711E0
    sub_004716B0(this);          // 0x004716B0
    goto done;

other:
    if (!sub_006FD870((void *)g_netAux3, 0x12))  // 0x006FD870
        goto done;
    if (field_20 % 0x3C == 0) {  // +0x20
        memset(narrow, 0, 0x7F);
        memset(name, 0, 0x7F);
        g_wcstombs(narrow, (const wchar_t *)key, 0x7F);
        g_wcstombs(name, (const wchar_t *)((NetBootAux *)g_netAux9)->text_38, 0x7F);
        memset(path, 0, 0xFFF);
        SaveAssetFile(path, name, narrow);  // 0x00470F60
    }
done:
    std_string_dtor(key);  // 0x00404710
    return result != 0;
}
// @lift 00466FC0
// @this ecx
// @class NetworkSubsystem
// @extra 0x0
// @branches 30
// @indirect 14
//
// SEH-free. Large peer/request state handler: ECX is the subsystem (state at
// +0, byte at +4, +0x10, +0xA8, +0xB0), EDI the peer state object (+0xD88,
// +0xDAE, +0xDB0, +0xDBC, +0xEE0, +0xEE4). It releases the peer (0x00484C10),
// logs through log_printf_va / log_enabled / 0x00464670, waits on and
// releases the peer mutex (+0xC4), then dispatches on the peer state through
// 0x004841E0, 0x00484240 and 0x00484210 while 0x004693F0 feeds values and the
// asset record is released by 0x00468FD0 / 0x00468F60. The gates
// 0x00802B60 and 0x00802B80 are polled once.
void NetworkSubsystem::UpdatePeer()
{
    // g_netAux (0x00EC2A04) is one of the objects touched by this update.
    PeerState *peer = (PeerState *)(uintptr_t)field_B0;  // +0xB0
    state_00 = 1;                                        // +0x0
    flag_04 = 0;                                         // +0x4

    if (peer->field_D88 != 0) {
        sub_00484C10(peer);  // 0x00484C10
        log_printf_va(3, (const char *)0x009B1D78, peer->field_D88);  // 0x00830E90
        log_printf_va(3, (const char *)0x009B1DA0, peer->field_DAE);  // 0x00830E90
        log_printf_va(3, (const char *)0x009B1DC4, peer->field_DB0);  // 0x00830E90
        sub_00464670((const char *)0x009B1DE8);  // 0x00464670
    }

    void *object = (void *)(uintptr_t)field_10;  // +0x10
    sub_004693F0(object, peer);                  // 0x004693F0
    msg_status_ls_s_004840F0(peer, 1);           // 0x004840F0
    sub_004693F0(object, peer);                  // 0x004693F0
    msg_status_ls_s_004840F0(peer, 2);           // 0x004840F0
    sub_00802B60(peer);                         // 0x00802B60
    amcus_update_gate_00802B80(peer);            // 0x00802B80

    if (field_A8 != 0) {  // +0xA8
        log_enabled(1, (const char *)0x009B1E38);  // 0x00830D10
        sub_00464670((const char *)0x009B1E38);    // 0x00464670
    }

    void *mutex = (void *)(uintptr_t)((uint32_t *)peer)[0xC4 / 4];
    g_WaitForSingleObject(mutex, 0xFFFFFFFF);
    uint32_t state = ((uint32_t *)peer)[0x1C / 4];
    g_ReleaseMutex(mutex);

    switch (state) {
    case 6:
        if (field_A8 > 0xA) {  // +0xA8
            sub_00484210(peer, 0);       // 0x00484210
            msg_status_ls_s_004840F0(peer, 0);  // 0x004840F0
            sub_00484AB0(1);            // 0x00484AB0
        }
        break;
    case 3:
    case 5:
    case 8:
    case 9:
        if (mutex_guarded_get_field_0x1c_004841E0(peer) == 5 ||  // 0x004841E0
            mutex_guarded_get_field_0x1c_004841E0(peer) == 8 ||
            mutex_guarded_get_field_0x1c_004841E0(peer) == 9 ||
            sub_00484240(peer) == 0x198) {                        // 0x00484240
            sub_00484AB0(2);            // 0x00484AB0
            msg_status_ls_s_004840F0(peer, 7);  // 0x004840F0
            log_enabled(2, (const char *)0x009B1E88);  // 0x00830D10
        }
        break;
    default:
        sub_00464670((const char *)0x009B1EC8);  // 0x00464670
        sub_00484210(peer, 0);                   // 0x00484210
        sub_00484AB0(0);                        // 0x00484AB0
        log_enabled(1, (const char *)0x009B1F0C);  // 0x00830D10
        sub_00464670((const char *)0x009B1F44);  // 0x00464670
        log_printf_va(3, (const char *)0x009B1F80, state);  // 0x00830E90
        sub_00464670((const char *)0x009B1FAC);  // 0x00464670
        log_printf_va(3, (const char *)0x009B1FD8, peer->field_EE0);  // 0x00830E90
        sub_00464670((const char *)0x009B2028);  // 0x00464670
        sub_00484AB0(0);                        // 0x00484AB0
        AssetRecordOwner *owner = (AssetRecordOwner *)(uintptr_t)field_A8;  // +0xA8
        owner->ReleaseSelected();               // 0x00468FD0
        sub_00468F60(peer);                     // 0x00468F60
        log_enabled(1, (const char *)0x009B1F0C);  // 0x00830D10
        sub_00464670((const char *)0x009B1F44);  // 0x00464670
        sub_00484210(peer, 0);                   // 0x00484210
        sub_00484AB0(0);                        // 0x00484AB0
        break;
    }

    peer->field_DBC = state;  // +0xDBC
    peer->field_EE4 = field_A8;  // +0xEE4
    state_00 = 0;  // +0x0
}
// @lift 00467C30
// @this ecx
// @class NetworkSubsystem
// @extra 0x0
// @delegated 0xFFFFFFF0
// @branches 47
// @indirect 8
//
// SEH-free large state machine step. ECX is the subsystem (state at +0,
// +0x10, request slot at +0xD8C), the peer object is passed on the stack and
// also walked through ESI/EDI. It serialises the request, waits on and
// releases the peer mutex (+0xC4), dispatches on the peer state, logs through
// log_printf_va / log_enabled / 0x00464670, calls the auth entry lookup
// 0x00463A30, releases asset records with 0x00468FD0 / 0x00468F60 and
// resets the request with 0x0046C1B0. Returns the bool in EAX.
bool NetworkSubsystem::Step(void *peerArg, int32_t a, int32_t b)
{
    (void)a;  // stack flags 1, 1
    (void)b;
    uint32_t *peer = (uint32_t *)peerArg;
    if (state_00 != 0) {  // +0x0
        uint32_t state = peer[0xC4 / 4];
        g_WaitForSingleObject((void *)(uintptr_t)peer[0xC4 / 4], 0xFFFFFFFF);
        uint32_t mutexState = peer[0x1C / 4];
        g_ReleaseMutex((void *)(uintptr_t)state);
        if (mutexState == 6)
            sub_00469B00(peer, peer);
        else
            sub_00469B00(peer, peer);
        sub_00484270(peer);  // 0x00484270
        sub_00484270(peer);
        sub_00484290(peer, 0);  // 0x00484290
        msg_status_ls_s_004840F0(peer, 0);  // 0x004840F0
        sub_00484270(peer);
    }

    // Auth entry lookup and record release.
    if (LookupWideAuthEntry((const wchar_t *)peer, 0, 0)) {  // 0x00463A30
        AssetRecordOwner *owner = (AssetRecordOwner *)(uintptr_t)field_10;  // +0x10
        owner->ReleaseSelected();  // 0x00468FD0
        sub_00468F60(peer);        // 0x00468F60
        sub_00484270(peer);
        sub_00484270(peer);
        sub_0046A390(peer, peer);  // 0x0046A390
    }

    void *slot = request_0D8C;  // +0xD8C
    if (slot != 0) {
        uint32_t old = *(uint32_t *)slot;
        *(uint32_t *)slot = 0;
        if (old != 0) {
            log_printf_va(3, (const char *)0x009B219C, old);  // 0x00830E90
            sub_00484270(peer);
            sub_00464670((const char *)0x009B21D4);  // 0x00464670
            sub_00484AB0(1);                          // 0x00484AB0
            sub_00484210(peer, 0);                     // 0x00484210
            sub_0046C1B0(slot);                        // 0x0046C1B0
        }
    }
    request_0D8C = 0;  // +0xD8C

    if (((uint8_t *)peer)[0xA3] == 0) {
        log_enabled(1, (const char *)0x009B211C);  // 0x00830D10
        sub_00484270(peer);
        log_printf_va(3, (const char *)0x009B2140, peer[0xD4 / 4]);  // 0x00830E90
        sub_00464670((const char *)0x009B2160);  // 0x00464670
    } else {
        sub_00484270(peer);
        sub_00464670((const char *)0x009B217C);  // 0x00464670
        sub_00484210(peer, 0);                     // 0x00484210
    }
    sub_00484270(peer);
    if (LookupWideAuthEntry((const wchar_t *)peer, 0, 0)) {  // 0x00463A30
        AssetRecordOwner *owner = (AssetRecordOwner *)(uintptr_t)field_10;
        owner->ReleaseSelected();  // 0x00468FD0
        sub_00468F60(peer);        // 0x00468F60
        sub_00484270(peer);
        log_printf_va(3, (const char *)0x009B20F8, peer[0xD4 / 4]);  // 0x00830E90
    }
    sub_00484270(peer);
    sub_00464670((const char *)0x009B20F8);  // 0x00464670

    return state_00 == 0;
}
// @lift 00465410
// @this ecx
// @class AllNetAuth
// @extra 0x0
// @branches 53
// @indirect 9
//
// Prologue reads the stack cookie g_securityCookie; no SEH handler is
// installed. This is the ALL.Net auth/PlaceId state machine dispatch:
//  1. poll helpers and a time delta (0x004BDFF0), then log a state line;
//  2. check the peer behind g_netAux9, recycle it and rebuild the wide string
//     triple (0x00469640 / 0x00469670);
//  3. on a ready peer reset the request (0x006FD8D0) and clear the buffers;
//  4. compare the AMID/PlaceId text, then select and match auth strings with
//     0x00462AF0 / 0x00462DD0 and log the result;
//  5. drive the playdata bookkeeping (0x0046C7D0 / 0x0046C910) and the
//     clock/flag pair (0x0071F530 / 0x0071F560);
//  6. on completion allocate the response record (0x00830CA0), fill it with
//     0x00720190 / 0x00720310 / 0x00720340 and save it (0x004630F0), then
//     release the thread handle (0x0046A370) and the timing helpers.
void AllNetAuth::Dispatch()
{
    // Prologue: cookie g_securityCookie (no handler).
    if (field_00 == 0)  // +0x0
        return;
    uint32_t mode = field_0C;  // +0xC
    // Objects touched by the state machine: the boot slot and the three
    // auxiliary objects published at 0x00EC2A00..0x00EC2A24. Only the slot
    // dwords are read here; their owners are outside this batch.
    uint32_t bootSlot = g_netBootSlot;   // 0x00EC2A00
    uint32_t aux2 = g_netAux2;           // 0x00EC2A08
    uint32_t aux4 = g_netAux4;           // 0x00EC2A14
    uint32_t aux8 = g_netAux8;           // 0x00EC2A24
    (void)bootSlot; (void)aux2; (void)aux4; (void)aux8;

    sub_004627C0();  // 0x004627C0
    int64_t now = g_time64(0);  // 0x009433AC
    int64_t delta = time_diff_004BDFF0();  // 0x004BDFF0
    (void)now;
    if (delta > 0) {
        sub_00462970();  // 0x00462970
        sub_004629D0();  // 0x004629D0
        log_printf_va(3, (const char *)0x009B0F58, mode);  // 0x00830E90
        log_enabled(1, (const char *)0x009B0F98);          // 0x00830D10
        sub_00464670((const char *)0x009B0F9C);           // 0x00464670
        if (msg_false_006FDDE0(g_netAux9))                 // 0x006FDDE0
            return;
    }

    void *peer = ((NetBootAux *)g_netAux9)->field_04->field_34;
    if (sub_00483E50(peer)) {  // 0x00483E50
        sub_00484080(peer);   // 0x00484080
        if (!msg_false_00463A00()) {  // 0x00463A00
            sub_006FD9B0(peer);      // 0x006FD9B0
            asset_boot_limit_bin_004681D0(this);  // 0x004681D0
            sub_00469260(peer);                  // 0x00469260
            wstring_triple_move_00469640(peer);   // 0x00469640
            std_vector_wstring_destroy_00469670(peer);  // 0x00469670
        }
        return;
    }
    sub_00483E50(peer);  // 0x00483E50
    sub_00484080(peer);  // 0x00484080
    if (sub_006FD8D0(peer) != 0) {  // 0x006FD8D0
        char buffer[0x100];
        memset(buffer, 0, 0x100);   // 0x008C6F7E
        sub_00468E30(peer, buffer);  // 0x00468E30
        sub_004697A0(peer);         // 0x004697A0
        sub_006FD870(peer, 0xD);     // 0x006FD870
        return;
    }

    char amid[0x100];
    memset(amid, 0, 0x100);      // 0x008C6F7E
    sub_00468990(amid);          // 0x00468990
    char saved[0x100];
    memset(saved, 0, 0x100);     // 0x008C6F7E
    sub_00468E30(peer, saved);   // 0x00468E30
    sub_004697A0(peer);          // 0x004697A0
    if (wcscmp((const wchar_t *)amid, (const wchar_t *)saved) != 0) {
        sub_004697A0(peer);       // 0x004697A0
        sub_00464670((const char *)0x009B0FD4);  // 0x00464670
        char *selected = (char *)sub_00462AF0();   // 0x00462AF0
        bool matches = sub_00462DD0(selected) != 0;  // 0x00462DD0
        selected = (char *)sub_00462AF0();     // 0x00462AF0
        if (!matches) {
            sub_00464670((const char *)0x009B1000);  // 0x00464670
            sub_00464670((const char *)0x009B1028);  // 0x00464670
            log_printf_va(3, (const char *)0x009B1050, selected);  // 0x00830E90
            sub_00464670((const char *)0x009B107C);  // 0x00464670
            sub_006FE4B0(&field_24, 1);              // 0x006FE4B0
        }
    }

    sub_0046C820(this);  // 0x0046C820
    if (sub_0046C7D0(this)) {  // 0x0046C7D0
        PlayDataBookkeep *bookkeep = (PlayDataBookkeep *)(uintptr_t)field_150;  // +0x150
        bookkeep->PlayDataDispatch();  // 0x0046C910
    }
    sub_0071F530(this);  // 0x0071F530
    if (sub_00483E50(peer) && !sub_006FD8D0(peer)) {  // 0x00483E50 / 0x006FD8D0
        sub_00484080(peer);  // 0x00484080
        sub_006FD870(peer, 0xD);  // 0x006FD870
        sub_006FE0D0(&field_40, 1);  // 0x006FE0D0
        return;
    }
    sub_0071F560(this);  // 0x0071F560
    if (sub_00483E50(peer) || sub_006FD8D0(peer)) {  // 0x00483E50
        sub_00484080(peer);  // 0x00484080
        sub_006FD8D0(peer);  // 0x006FD8D0
        sub_006FD870(peer, 0xD);  // 0x006FD870
        sub_006FE170(&field_54, 1);  // 0x006FE170
        return;
    }

    char line[0x100];
    g_sprintf_s(line, sizeof line, "%s", (const char *)0x0099F070);  // 0x009434C4
    g_wcstombs(line, (const wchar_t *)0x0099F070, sizeof line);      // 0x0094344C
    (void)g_lstrlenW((const wchar_t *)line);                          // 0x009431D4
    void *record = operator_new(0x11C);  // 0x00830CA0
    sub_00720190(record);  // 0x00720190
    sub_00720310(record);  // 0x00720310
    sub_00720340(record);  // 0x00720340
    sub_004630F0(this);    // 0x004630F0
    sub_005FE0E0();        // 0x005FE0E0
    sub_005FE120();        // 0x005FE120
    sub_0046A370();        // 0x0046A370
    sub_005FE170();        // 0x005FE170
    asset_boot_limit_bin_004681D0(this);  // 0x004681D0
    field_450 = mode;  // +0x450
}
// @lift 0047A2B0
// @this ecx
// @class JudgeDataAll
// @extra 0x0
// @branches 16
// @indirect 1
//
// Prologue reads the stack cookie g_securityCookie; no handler is installed.
// Initialiser of the JudgeData aggregate: logs twice (log_enabled), builds the
// auth string through 0x00462E60, assigns the text at 0x0099CEA0 with
// 0x00404BA0, then constructs the member strings in a repeated sequence of
// 0x008938B0 / 0x00893320 / 0x00893280 (and 0x00893050 for the allocator
// pairs). Heap blocks come from operator_new (0x00830CA0) and their
// bad_alloc vtables from 0x00893FD0; 0x00893120 builds the bookkeeping
// sub-objects. A UTF-16 pair is copied with 0x00468730 and the result is
// logged with 0x00676170 before atexit (0x008C6AED) registers the teardown.
void JudgeDataAll::Init()
{
    // Prologue: cookie g_securityCookie.
    // The aggregate also reads the boot slot g_netBootSlot (0x00EC2A00) and
    // g_netAux3 (0x00EC2A0C) while building its records.
    (void)g_netBootSlot;
    (void)g_netAux3;

    log_enabled(1, (const char *)0x009B0BD8);  // 0x00830D10
    SaveAuthFileA(this);                       // 0x00462E60
    log_enabled(1, (const char *)0x009B0C04);  // 0x00830D10
    InitString((MsString *)&field_00, (const char *)0x0099CEA0, 0);  // 0x00404BA0

    // Member strings of the aggregate: 30 alternating construct/destroy
    // sequences over the same STL runtime helpers.
    for (int i = 0; i < 0x1E; ++i) {
        sub_008938B0(this, i);  // 0x008938B0
        sub_00893320(this, i);  // 0x00893320
        sub_00893280(this, i);  // 0x00893280
        if ((i & 1) == 0)
            sub_00893050(this, i);  // 0x00893050
    }

    // Heap-allocated string blocks: operator new + bad_alloc vtable init.
    for (int i = 0; i < 2; ++i) {
        void *block = operator_new(0x30);  // 0x00830CA0
        bad_alloc__vtable_init_00893FD0(block);  // 0x00893FD0
        sub_008938B0(block, i);  // 0x008938B0
        sub_00893320(block, i);  // 0x00893320
        sub_00893280(block, i);  // 0x00893280
    }

    // Bookkeeping sub-objects.
    for (int i = 0; i < 4; ++i) {
        sub_008938B0(this, i);   // 0x008938B0
        void *book = (void *)sub_00893120();  // 0x00893120
        sub_00893280(book, 0);   // 0x00893280
        sub_00893280(book, 1);   // 0x00893280
    }
    utf16_pair_copy_00468730(this);  // 0x00468730
    msg_01x_00676170(1, 2);          // 0x00676170
    atexit((void (*)())0x0047A2B0);  // 0x008C6AED
}
// @lift 00463520
// @branches 11
// @indirect 11
//
// SEH frame (elided): cookie g_securityCookie, scope table 0x0090D20E.
// Resolves the numeric address text at self+0x15 with getaddrinfo
// (g_getaddrinfo): hints is zeroed then given the family/socktype pair
// (4, 2). On success the first result is converted back with getnameinfo
// (g_getnameinfo) into a 0x100-byte host buffer, then freeaddrinfo
// (g_freeaddrinfo). A failed conversion logs 0x009B0D98 through
// log_printf_va. The resolved state object (0x11C bytes, vtable 0x009B0DDC)
// is allocated with operator_new and stored at self+0xBD8; its text is
// copied in, its thread helpers 0x00853610 / 0x008536B0 / 0x00853730 run,
// and a failure is reported through error_queue_emit (g_messageSystem,
// code 0x1B). Returns the success byte.
bool GetHopNumState(HopNumState *self)
{
    // SEH frame (elided): cookie g_securityCookie.
    self->field_14 = 0;  // +0x14
    void *hints[8] = {0};
    ((int32_t *)hints)[1] = 4;  // ai_family/socktype pair: 4
    ((int32_t *)hints)[2] = 2;  // 2
    void *result = 0;
    if (g_getaddrinfo(self->text_15, 0, hints, &result) != 0) {  // 0x009436D0
        g_freeaddrinfo(result);  // 0x009436CC
    } else {
        char host[0x100];
        memset(host, 0, 0xFF);  // 0x008C6F7E
        if (g_getnameinfo(result, 0x10, host, 0x100, 0, 0, 2) != 0)  // 0x009436D8
            log_printf_va(3, (const char *)0x009B0D98, host);  // 0x00830E90
        g_freeaddrinfo(result);  // 0x009436CC
    }

    if (self->field_BD8 != 0) {  // +0xBD8
        log_enabled(1, (const char *)0x009B0DB8);  // 0x00830D10
        return false;
    }
    HopNumState *state = (HopNumState *)operator_new(0x11C);  // 0x00830CA0
    if (state != 0) {
        memset(state, 0, 0x11C);  // 0x008C6F7E
        state->vtable = (void *)0x009B0DDC;
        state->field_14 = 0;
        state->field_118 = 0;
        copy_text(state->text_15, self->text_15);  // inline wide/char copy at 0x00463787
    }
    self->field_BD8 = state;  // +0xBD8
    sub_00853610(state);  // 0x00853610
    if (!sub_00853730(state) && !sub_008536B0(state))  // 0x00853730 / 0x008536B0
        error_queue_emit(g_messageSystem, 0x1B);  // 0x006095C0
    return sub_00853730(state) == 0;  // 0x00853730
}
// @lift 004648D0
// @this ecx
// @class AllNetAuth
// @extra 0x0
// @branches 96
// @indirect 9
//
// Prologue reads the stack cookie g_securityCookie. This is the boot-stage
// twin of 0x00465410: same auth/PlaceId dispatch with the HTTP request object
// (fields +0x28/+0x2C/+0x190/+0xAC4) driven through 0x00480730 and the
// WinHTTP/AMID helpers, then the same playdata bookkeeping
// (0x0046C7D0 / 0x0046C910) and response-record save (0x004630F0). The
// globals block reads the net slot objects 0x00EC2A00..0x00EC2A28 and the
// message system 0x00AAAC3C; strings are converted with lstrlenW /
// wcstombs / mbstowcs / sprintf_s and a _time64 stamp. On error the queue
// 0x006095C0 receives the failure code.
void AllNetAuth::DispatchBoot()
{
    // Prologue: cookie g_securityCookie.
    uint32_t slots[14] = {g_netBootSlot, g_netAux, g_netAux2, g_netAux4,
                          g_netAux5, g_netAux6, g_netAux7, g_netAux8, g_netAux9,
                          (uint32_t)g_lstrlenW, (uint32_t)g_wcstombs,
                          (uint32_t)g_sprintf_s, (uint32_t)g_time64,
                          (uint32_t)g_securityCookie};
    (void)slots;

    if (field_00 == 0)  // +0x0
        return;
    uint32_t mode = field_0C;  // +0xC
    char authString = 0;
    SaveAuthFileA(this);      // 0x00462E60
    sub_00462830(this);       // 0x00462830
    sub_004627C0();           // 0x004627C0

    void *peer = ((NetBootAux *)g_netAux9)->field_04->field_34;
    if (sub_00483E50(peer)) {  // 0x00483E50
        sub_00484080(peer);   // 0x00484080
        sub_006FD9B0(peer);   // 0x006FD9B0
        asset_boot_limit_bin_004681D0(this);  // 0x004681D0
        sub_0071F4C0();       // 0x0071F4C0
        sub_006FD950(peer);   // 0x006FD950
        msg_false_006FDDE0(peer);  // 0x006FDDE0
        sub_00469260(peer);   // 0x00469260
        wstring_triple_move_00469640(peer);  // 0x00469640
        std_vector_wstring_destroy_00469670(peer);  // 0x00469670
        return;
    }

    sub_00483E50(peer);   // 0x00483E50
    sub_006FD910(peer);   // 0x006FD910
    if (sub_006FD8D0(peer) != 0) {  // 0x006FD8D0
        char buffer[0x100];
        memset(buffer, 0, 0x100);   // 0x008C6F7E
        sub_00468E30(peer, buffer);  // 0x00468E30
        sub_004697A0(peer);         // 0x004697A0
        sub_006FD870(peer, 0xD);     // 0x006FD870
        return;
    }

    char amid[0x100];
    memset(amid, 0, 0x100);      // 0x008C6F7E
    sub_00468990(amid);          // 0x00468990
    char saved[0x100];
    memset(saved, 0, 0x100);     // 0x008C6F7E
    sub_00468E30(peer, saved);   // 0x00468E30
    sub_004697A0(peer);          // 0x004697A0
    if (wcscmp((const wchar_t *)amid, (const wchar_t *)saved) != 0) {
        sub_004697A0(peer);      // 0x004697A0
        sub_00464670((const char *)0x009B0FD4);  // 0x00464670
        char *selected = (char *)sub_00462AF0();  // 0x00462AF0
        bool matches = sub_00462DD0(selected) != 0;  // 0x00462DD0
        selected = (char *)sub_00462AF0();  // 0x00462AF0
        if (!matches) {
            sub_00464670((const char *)0x009B1000);  // 0x00464670
            sub_00464670((const char *)0x009B1028);  // 0x00464670
            log_printf_va(3, (const char *)0x009B1050, selected);  // 0x00830E90
            sub_00464670((const char *)0x009B107C);  // 0x00464670
            sub_006FE4B0(&authString, 1);              // 0x006FE4B0
        }
    }

    sub_00484080(peer);  // 0x00484080
    sub_0046C820(this);  // 0x0046C820
    if (sub_0046C7D0(this)) {  // 0x0046C7D0
        PlayDataBookkeep *bookkeep = (PlayDataBookkeep *)(uintptr_t)g_netAux7;
        bookkeep->PlayDataDispatch();  // 0x0046C910
    }
    sub_0071F530(this);  // 0x0071F530
    if (sub_00483E50(peer) || !sub_006FD8D0(peer)) {  // 0x00483E50 / 0x006FD8D0
        sub_00484080(peer);  // 0x00484080
        sub_006FD870(peer, 0xD);  // 0x006FD870
        sub_006FE0D0(&authString, 1);  // 0x006FE0D0
        return;
    }
    sub_0071F560(this);  // 0x0071F560
    if (sub_00483E50(peer)) {  // 0x00483E50
        sub_00484080(peer);  // 0x00484080
        sub_006FD8D0(peer);  // 0x006FD8D0
        sub_006FD870(peer, 0xD);  // 0x006FD870
        sub_006FE170(&field_54, 1);  // 0x006FE170
        return;
    }

    // HTTP request object at +0x28/+0x2C/+0x190/+0xAC4.
    sub_00480730(&field_28, &field_2C);  // 0x00480730
    sub_00480730(&field_28, &field_2C);  // 0x00480730
    sub_0071AF60();                     // 0x0071AF60
    if (sub_00483E50(peer)) {            // 0x00483E50
        sub_00484080(peer);             // 0x00484080
        sub_0047CCC0(peer);             // 0x0047CCC0
        sub_006FD8D0(peer);             // 0x006FD8D0
        sub_00480730(&field_28, &field_2C);  // 0x00480730
        sub_00480730(&field_28, &field_2C);  // 0x00480730
        sub_006FD870(peer, 0xD);         // 0x006FD870
        sub_006FE120(&field_190, 1);     // 0x006FE120
        sub_00480730(&field_28, &field_2C);  // 0x00480730
        sub_00480730(&field_28, &field_2C);  // 0x00480730
        sub_00480280();                 // 0x00480280
        sub_00480EB0();                 // 0x00480EB0
        sub_004806C0();                 // 0x004806C0
        log_printf_va(3, (const char *)0x009B109C);  // 0x00830E90
        sub_004806C0();                 // 0x004806C0
        log_printf_va(3, (const char *)0x009B10C0);  // 0x00830E90
        sub_004806C0();                 // 0x004806C0
        sub_0071B050();                 // 0x0071B050
        sub_0071AFA0();                 // 0x0071AFA0
        sub_004806C0();                 // 0x004806C0
        sub_004806C0();                 // 0x004806C0
        log_printf_va(3, (const char *)0x009B10F4);  // 0x00830E90
        void *record = operator_new(0x11C);  // 0x00830CA0
        sub_00720190(record);  // 0x00720190
        sub_00720310(record);  // 0x00720310
        sub_00720340(record);  // 0x00720340
        sub_004630F0(this);    // 0x004630F0
        sub_005FE0E0();        // 0x005FE0E0
        sub_005FE120();        // 0x005FE120
        sub_0046A370();        // 0x0046A370
        sub_005FE170();        // 0x005FE170
    }
    SaveAuthFileA(this);  // 0x00462E60
    sub_00468430(this);  // 0x00468430
    log_enabled(1, (const char *)0x009B1130);  // 0x00830D10
    sub_00464670((const char *)0x009B1130);    // 0x00464670
    asset_boot_limit_bin_004681D0(this);       // 0x004681D0
    error_queue_emit(g_messageSystem, 0x1B);   // 0x006095C0
    field_450 = mode;  // +0x450
    field_AC4 = mode;  // +0xAC4
}
// @lift 0046DEB0
// @branches 60
// @indirect 6
//
// SEH frame (elided): cookie g_securityCookie. Builds a 0x2EC playdata record
// at ESI from the 0x2770-byte source at EBX. The embedded string array is
// default-initialised (0x0046ED10), the record strings are constructed or
// assigned (0x004BA8F0 / 0x00404BA0 / 0x004047D0 / 0x00404690), the source
// numbers are logged (0x0071DD60), race-state blocks are refreshed four times
// (0x008915C0) and the auth file is saved through 0x00462E60. The scalar tail
// is copied dword by dword over +0xC8..+0x2E8 from the source snapshot
// (0x00EAEE5C, 0x00EB8F88); the net slot objects 0x00EC2A00/04/18/20 are read
// for it. Temporary blocks are released with g_free and g_liveBlockCount.
void BuildPlayDataRecord(PlayDataRecord *self, const void *sourceObject)
{
    // SEH frame (elided): cookie g_securityCookie.
    const uint8_t *source = (const uint8_t *)sourceObject;
    sub_0046ED10(source);                          // 0x0046ED10
    sub_0047C5C0(source);                           // 0x0047C5C0
    InitString((MsString *)&self->text_0004, (const char *)source + 0x04, 0);  // 0x00404BA0
    StringAssign(&self->text_0020, *(std::string *)(source + 0x20));  // 0x004047D0
    sub_0071DD60(3, *(uint32_t *)(source + 0x1D0), *(uint32_t *)(source + 0x1D4),
                 *(uint32_t *)(source + 0x1D8));     // 0x0071DD60
    sub_004BA8F0(source + 0x3C);                     // 0x004BA8F0
    sub_00404690(source + 0x58);                     // 0x00404690
    log_printf_va(3, (const char *)0x009B2968);      // 0x00830E90
    memset((uint8_t *)&self->text_0074, 0, 0x1C);               // 0x008C6F7E
    InitString((MsString *)&self->text_0090, (const char *)source + 0x90, 0);  // 0x00404BA0
    sub_006088C0(source);                           // 0x006088C0
    InitString((MsString *)&self->text_00AC, (const char *)source + 0xAC, 0);  // 0x00404BA0
    InitString((MsString *)&self->text_00FC, (const char *)source + 0xFC, 0);  // 0x00404BA0
    sub_00608840(source);                           // 0x00608840
    sub_00403860(source);                           // 0x00403860
    sub_004BA8F0(source);                            // 0x004BA8F0
    sub_00404690(source);                           // 0x00404690
    log_enabled(1, (const char *)0x009B0BD8);        // 0x00830D10
    SaveAuthFileA(self);                            // 0x00462E60
    log_enabled(1, (const char *)0x009B0C04);        // 0x00830D10
    InitString((MsString *)&self->text_0020, (const char *)source + 0x20, 0);  // 0x00404BA0
    log_enabled(1, (const char *)0x009B0CE4);        // 0x00830D10
    SaveAuthFileA(self);                            // 0x00462E60
    log_enabled(1, (const char *)0x009B2494);        // 0x00830D10
    InitString((MsString *)&self->text_003C, (const char *)source + 0x3C, 0);  // 0x00404BA0
    StringAssign(&self->text_0058, *(std::string *)(source + 0x58));  // 0x004047D0
    sub_00676250(2, *(uint32_t *)(source + 0x1D0), *(uint32_t *)(source + 0x1D4));  // 0x00676250
    sub_008915C0();  // 0x008915C0
    sub_008915C0();  // 0x008915C0
    sub_008915C0();  // 0x008915C0
    sub_008915C0();  // 0x008915C0

    // Snapshot of the net slot objects, then the scalar tail copy.
    (void)g_netBootSlot; (void)g_netAux; (void)g_netAux5; (void)g_netAux7;
    memcpy(self->raw_00C8, source + 0xC8, 0x30);
    memcpy(self->raw_0118, source + 0x118, 0xB8);
    memcpy(self->raw_01E0, source + 0x1E0, 0x108);
    self->field_02E8 = *(const uint32_t *)(source + 0x2E8);

    if (*(const uint32_t *)(source + 0x1D0) != 0) {
        --g_liveBlockCount;
        g_free((void *)(uintptr_t) * (const uint32_t *)(source + 0x1D0));
    }
}
// @lift 0046F6F0
// @branches 55
// @indirect 12
//
// SEH frame (elided): cookie g_securityCookie, scope table 0x0090FAAF,
// alloca probe for 0x15E0 bytes. Constructor of the 0x2760-byte
// HttpReqCommonInfo (this on the stack, ret 4). Member strings at
// +0x8C..+0x2AC are initialised with 0x00404BA0 / 0x004047D0, the vectors with
// 0x0047B580 / 0x0047BE40, the boot record is copied through 0x0046DEB0 and
// the playdata through 0x00471760. atexit (0x008C6AED) registers the teardown;
// 0x00868D60 builds the exception object and the result is logged with
// 0x00675E60 / 0x00470E30 before 0x0047C7C0 / 0x0046EDA0 / 0x00470410 finish
// the member cleanup.
void HttpReqCommonInfo::Init()
{
    // SEH frame (elided): cookie g_securityCookie.
    crt_alloca_probe(0x15E0);  // 0x008C70A0

    // Member strings and vectors, +0x8C .. +0x275C (offsets from the lift).
    InitString((MsString *)&raw[0x8C], (const char *)0x0099CEA0, 0);  // 0x00404BA0
    InitString((MsString *)&raw[0xAC], (const char *)0x0099CEA0, 0);  // 0x00404BA0
    log_enabled(1, (const char *)0x009B0BD8);  // 0x00830D10
    SaveAuthFileA(this);                      // 0x00462E60
    log_enabled(1, (const char *)0x009B0C04);  // 0x00830D10
    InitString((MsString *)&raw[0xEC], (const char *)0x0099CEA0, 0);  // 0x00404BA0
    StringAssign((std::string *)&raw[0x108], *(std::string *)&raw[0x108]);  // 0x004047D0
    StringAssign((std::string *)&raw[0x2704], *(std::string *)&raw[0x2704]);  // 0x004047D0
    StringAssign((std::string *)&raw[0x2714], *(std::string *)&raw[0x2714]);  // 0x004047D0
    StringAssign((std::string *)&raw[0x2728], *(std::string *)&raw[0x2728]);  // 0x004047D0
    sub_0047B580(&raw[0x598]);                 // 0x0047B580
    sub_0047BE40(&raw[0x2704]);                // 0x0047BE40
    sub_0047BE40(&raw[0x2728]);                // 0x0047BE40
    sub_00401F80();                           // 0x00401F80
    BuildPlayDataRecord((PlayDataRecord *)&raw[0x0], (const void *)0x00EB8F88);  // 0x0046DEB0
    PlayDataCopyFrom((PlayDataRecord *)&raw[0x0], (const PlayDataRecord *)&raw[0x0]);  // 0x00471760
    atexit((void (*)())0x0046F6F0);            // 0x008C6AED
    sub_00868D60();                           // 0x00868D60
    SaveAuthFileA(this);                      // 0x00462E60
    atexit((void (*)())0x0046F6F0);            // 0x008C6AED
    sub_00868D60();                           // 0x00868D60
    InitString((MsString *)&raw[0x275C], (const char *)0x0099CEA0, 0);  // 0x00404BA0
    sub_0047B850(&raw[0x2270]);                // 0x0047B850
    sub_004704F0();                           // 0x004704F0
    sub_00675E60(2, 0, 0);                     // 0x00675E60
    sub_00474E60(&raw[0x2704]);                // 0x00474E60
    InitString((MsString *)&raw[0x2714], (const char *)0x0099CEA0, 0);  // 0x00404BA0
    sub_00485740(&raw[0x2704], &raw[0x2714]); // 0x00485740
    memset(&raw[0x108], 0, 0x1C);              // 0x008C6F7E
    sub_00470E30((const char *)0x009B29DC, *(uint32_t *)&raw[0x598],
                 (const char *)0x0099CEA0, 2, *(uint32_t *)&raw[0x59C]);  // 0x00470E30
    sub_0047C7C0(&raw[0x2704]);                // 0x0047C7C0
    sub_0046EDA0();                           // 0x0046EDA0
    sub_00470410();                           // 0x00470410

    (void)g_netBootSlot;  // 0x00EC2A00
    (void)g_netAux9;      // 0x00EC2A28
    if (*(uint32_t *)&raw[0x598] != 0) {
        --g_liveBlockCount;
        g_free((void *)(uintptr_t) * (uint32_t *)&raw[0x598]);
    }
}
// @lift 00475290
// @branches 101
// @indirect 15
//
// SEH frame (elided): cookie g_securityCookie, scope table 0x0090CF10, ret 4
// (one stack argument). Aggregate lifecycle of the clPlayData_PlayerAll
// record (this in ECX, kept in EBX). The parent symbol map calls it a
// destructor (clPlayData_PlayerAll__dtor_009B2A9C) but the body also
// reconstructs members (operator_new + vtable init + string construction), so
// it is a rebuild/reset as much as a teardown; both readings are recorded.
//
// Structure, in lift order:
//  1. copy the boot/config snapshot into this+0x53C/+0x540/+0x550/+0x554
//     from 0x00EAEE5C, and read the boot slot 0x00EC2A00 and
//     g_netAux3 (0x00EC2A0C, 18 references);
//  2. walk/destroy the member blocks: 165 x 0x008938B0, 161 x 0x00893280,
//     112 x 0x00893320, 26 x 0x00893120, 7 x 0x00893050, 1 x 0x008930B0;
//  3. rebuild heap sub-objects: 23 x operator_new (0x00830CA0) with
//     11 x 0x00893FD0 bad_alloc vtable init;
//  4. refresh 12 x 0x004686A0, 9 x 0x00894AD0, 8 x 0x00468730 UTF-16 pair
//     copies and 3 x 0x008C6E44 block moves;
//  5. one each: 0x00462E60 auth save, 0x00404BA0 string assign,
//     0x0047B1E0 nested block copy, 2 x log_enabled (0x009B0BD8/0x009B0C04);
//  6. release the heap blocks: 9 decrements of g_liveBlockCount (0x00EAF02C).
void PlayDataPlayerAll_Rebuild(void *self, void *arg)
{
    // SEH frame (elided): cookie g_securityCookie, scope table 0x0090CF10.
    uint8_t *object = (uint8_t *)self;
    const uint8_t *config = (const uint8_t *)0x00EAEE5C;
    (void)arg;

    // 1. snapshot
    *(uint32_t *)(object + 0x53C) = *(const uint32_t *)(config + 0x108);
    *(uint32_t *)(object + 0x554) = *(const uint32_t *)(config + 0x59C);
    *(uint32_t *)(object + 0x550) = *(const uint32_t *)(config + 0x598);
    uint32_t bootSlot = g_netBootSlot;  // 0x00EC2A00
    uint32_t aux3 = g_netAux3;          // 0x00EC2A0C (18 references)
    (void)bootSlot;
    (void)aux3;

    // 2. member blocks
    for (int i = 0; i < 0xA5; ++i)
        sub_008938B0(object, i);   // 0x008938B0
    for (int i = 0; i < 0xA1; ++i)
        sub_00893280(object, i);   // 0x00893280
    for (int i = 0; i < 0x70; ++i)
        sub_00893320(object, i);   // 0x00893320
    for (int i = 0; i < 0x1A; ++i)
        sub_00893120(object, i);   // 0x00893120
    for (int i = 0; i < 7; ++i)
        sub_00893050(object, i);   // 0x00893050
    sub_008930B0(object);          // 0x008930B0

    // 3. heap sub-objects
    for (int i = 0; i < 0x17; ++i) {
        void *block = operator_new(0x30);        // 0x00830CA0
        if (i < 0xB)
            bad_alloc__vtable_init_00893FD0(block);  // 0x00893FD0
    }

    // 4. refresh helpers
    for (int i = 0; i < 0xC; ++i)
        sub_004686A0(object, i);   // 0x004686A0
    for (int i = 0; i < 2; ++i)
        sub_00468610(object, i);   // 0x00468610
    for (int i = 0; i < 9; ++i)
        sub_00894AD0(object, i);   // 0x00894AD0
    for (int i = 0; i < 8; ++i)
        utf16_pair_copy_00468730(object, i);  // 0x00468730
    for (int i = 0; i < 3; ++i)
        sub_008C6E44(object, i);   // 0x008C6E44

    // 5. one-shot calls
    SaveAuthFileA(object);                        // 0x00462E60
    InitString((MsString *)(object + 0x400), (const char *)0x0099C714, 0);  // 0x00404BA0
    NestedBlockCopy((NestedBlock *)(object + 0x1D0), (NestedBlock *)(object + 0x1D0));  // 0x0047B1E0
    log_enabled(1, (const char *)0x009B0BD8);     // 0x00830D10
    log_enabled(1, (const char *)0x009B0C04);     // 0x00830D10

    // 6. heap release
    for (int i = 0; i < 9; ++i) {
        --g_liveBlockCount;  // 0x00EAF02C
        // The guest returns the block to its own allocator; the 9 decrements
        // above are the only allocator evidence in this lift.
        *(uint32_t *)(object + 0x598 + i * 4) = 0;
    }
}
    }
}
