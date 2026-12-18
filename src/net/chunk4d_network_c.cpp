// chunk4d_network_c - the two SEH-framed bodies of this slice.
// The SEH registration (fs:[0] chains, scope tables 0x914086 / 0x91728B and
// the handler addresses) is compiler scaffolding and is elided, as in the
// pilot. Both functions are real standalone functions (ret 0), not fragments.
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 007602F0
// @branches 21
// @indirect 9
// @delegatedGlobals 0x00A57ABC
// ---------------------------------------------------------------------------
// allnet_auth_update - services the All.Net auth update.
//
// Shape:
//   1. lock the auth device mutex, sample device->field_1C, unlock; repeat the
//      sample when the first value was positive, and remember whether it was 8;
//   2. if the update record is idle, either flag the owner (+0x2C/+0x2D) or
//      build an auth request from the 0xA8-byte scene entries at
//      [0xEAEE5C+0x568] and hand it to 0x6FE050;
//   3. otherwise poll the device again and decide whether a request is due;
//   4. for every pending entry, copy a 0x9C-byte request image into the global
//      record table at [g_authRecords + 0xE8 + i*0x9C] and notify 0x674B30;
//   5. tear the temporary strings down (0x854E70 is the labelled trail call).
//
// The request image is opaque: every store is by offset, with the source
// offset in the comment. Only the std::string at +0x20 and the three float
// fields at +0x88/+0x8C/+0x90 have a recovered shape.
void allnet_auth_update(AuthUpdate *self)
{
    uint8_t errorFlag = 0;          // frame +0x07
    uint32_t saved1C = 0;           // frame +0x08
    AuthManagerStub *manager = g_authManager;                // 0x760330
    AuthDevice *device = *(AuthDevice **)(manager->field_0C + 0x20); // 0x760335

    errorFlag = helper_clTestModeMenuEventCheck_00483E50(); // 0x76033F

    WaitForSingleObject((void *)device->mutex_C4, 0xFFFFFFFFu); // 0x760363
    saved1C = device->field_1C;                              // 0x76036B
    ReleaseMutex((void *)device->mutex_C4);                  // 0x760379
    if (saved1C == 8)                                        // 0x760386
        errorFlag |= 1;                                     // 0x760396

    WaitForSingleObject((void *)device->mutex_C4, 0xFFFFFFFFu); // 0x76039B
    saved1C = device->field_1C;                              // 0x7603A3
    ReleaseMutex((void *)device->mutex_C4);                  // 0x7603AB
    if ((int32_t)saved1C > 0) {                              // 0x7603AF
        WaitForSingleObject((void *)device->mutex_C4, 0xFFFFFFFFu); // 0x7603BE
        saved1C = device->field_1C;                          // 0x7603C6
        ReleaseMutex((void *)device->mutex_C4);              // 0x7603CE
        if ((int32_t)saved1C < 6)                            // 0x7603D5
            goto existing;
    }

    if (self->state_2C != 0)                                 // 0x7603E1
        goto requestDue;
    if (g_authSession != 0 &&                               // 0x7603EB
        g_authSession->flag_F3C == 0 &&                     // 0x7603F5
        manager->flag_09 != 0) {                            // 0x760404
        self->state_2C = 1;                                 // 0x76040D
        *(uint8_t *)(self->handle_28 + 0xF0) = 1;           // 0x760413
        goto finish;
    }

    {   // ---- build the request image (0x76041F .. 0x7605C0) ----------------
        AuthScene *scene = g_sceneManager;                  // 0x76041F
        AuthRequest req;                                    // [esp+0x24]
        MsvcString name;                                    // [esp+0x44] = req+0x20
        init_string(&name);                                 // 0x76042A..32
        request_reset(&req);                                // 0x760470..80
        at(req, 0x08) = scene->field_108;                    // 0x7604D4
        std_string_assign(&name, (const char *)0x99CEA0, 0); // 0x760484
        std_string_assign(&name, (const char *)0x99CEA0, 0); // 0x760495
        std_string_assign(&name, (const char *)0x9B24AC, 3); // 0x7604A8
        at(req, 0x00) = scene->field_100;                    // 0x7604FC
        at(req, 0x04) = scene->field_104;                    // 0x760506
        at(req, 0x14) = scene->field_D4;                     // 0x76051B
        msg_invalid_string_position_004047D0(&name, (const char *)(scene + 0x38)); // 0x76051F
        {
            const char *text = msg_called_clallnetauthmanager_00462AF0(); // 0x7604D8
            std_string_assign(&name, text, string_length(text)); // 0x7604F1
        }
        {   // 0x760537: selector object of the request table
            uint32_t *obj = (uint32_t *)g_EAEEC4;
            uint32_t index = *(uint32_t *)(*obj);
            (void)g_authSelectors_996908[index];            // 0x760540
        }
        at(req, 0x10) = (uint32_t)clHttpReq_CommonInfo__destroy(0x12C); // 0x760555
        at(req, 0x14) = (uint32_t)clHttpReq_CommonInfo__destroy(0x12C); // 0x76056B
        at(req, 0x18) = (uint32_t)clHttpReq_CommonInfo__destroy(0x12C); // 0x760581
        self->flag_2D = network__member_006FE050(manager, &req); // 0x760599
        self->state_2C = 1;                                 // 0x7605A9
        clHttpReq_CloneBattleInfo__release_00705260(&name); // 0x7605AD
        *(uint8_t *)(self->handle_28 + 0xF0) = 1;           // 0x7605B9
        goto finish;
    }

existing:                                                   // 0x7605C5
    if (self->flag_2D != 0 && self->state_2C != 0) {         // 0x7605C9
        AuthDevice *dev = *(AuthDevice **)(g_authManager->field_0C + 0x20);
        WaitForSingleObject((void *)dev->mutex_C4, 0xFFFFFFFFu); // 0x7605EA
        uint32_t value = dev->field_1C;                      // 0x7605F2
        ReleaseMutex((void *)dev->mutex_C4);                 // 0x7605F6
        if (value == 6)                                     // 0x7605FC
            goto requestDue;
    }
    if (errorFlag == 0)                                     // 0x760601
        goto noRequest;

requestDue:                                                 // 0x76060C
    race_setting_slots_reset_006731F0(g_sceneManager);       // 0x760611
    {
        AuthScene *scene = g_sceneManager;                   // 0x760616
        int32_t count = (int32_t)(scene->count_56C - scene->count_568) / 0x9C; // 0x760632 (0x30C30C31 magic)
        if (count > 0) {                                    // 0x760624
            uint32_t dstOffset = 0;                          // frame +0x18
            uint32_t srcOffset = 0;                          // frame +0x20
            for (int32_t i = 0; i < count; ++i) {            // 0x760632 loop
                int32_t srcCount = (int32_t)(scene->count_56C - scene->count_568) / 0x9C;
                if (srcCount <= 0)                       // 0x76064F
                    break;
                AuthEntry *src = (AuthEntry *)(scene->base_568 + srcOffset); // 0x76067A
                if (src == 0)                            // 0x760684
                    break;
                AuthRequest image;                       // [esp+0x24]
                race_setting_record_init(&image);        // 0x76068E
                // The entry starts with a std::string; its image is copied as text.
                const char *s = src->str_00.c_str();      // 0x7606C7
                char *d = (char *)&image + 0x20;
                for (;;) { char ch = *s++; *d++ = ch; if (ch == 0) break; } // 0x7606D5
                at(image, 0x44) = src->field_90;          // 0x7606C0
                at(image, 0x48) = src->field_7C;          // 0x760744
                at(image, 0x4C) = src->field_44;          // 0x7606E9
                at(image, 0x50) = src->field_48;          // 0x7606E2
                at(image, 0x54) = src->field_60;          // 0x7606F0
                at(image, 0x58) = src->field_5C;          // 0x7606F7
                at(image, 0x60) = src->field_4C;          // 0x7606FE
                at(image, 0x64) = src->field_50;          // 0x760708
                at(image, 0x68) = src->field_54;          // 0x760712
                at(image, 0x6C) = src->field_58;          // 0x76071C
                at(image, 0x70) = src->field_64;          // 0x760726
                at(image, 0x74) = src->field_68;          // 0x760730
                at(image, 0x78) = src->field_6C;          // 0x76073A
                atf(image, 0x88) = (float)src->int_80 * g_authScale; // 0x760769
                atf(image, 0x8C) = (float)src->int_84 * g_authScale; // 0x760778
                atf(image, 0x90) = (float)src->int_88 * g_authScale; // 0x760785
                at(image, 0x94) = src->field_8C;          // 0x760792
                // 0x27-dword copy (rep movsd) into the global record table.
                uint32_t *dst = (uint32_t *)(g_authRecords + 0xE8 + dstOffset); // 0x760760
                for (int k = 0; k < 0x27; ++k)            // 0x7607A2
                    dst[k] = image.words[k];
                srcOffset += 0xA8;                       // 0x7607AE
                dstOffset += 0x9C;                       // 0x7607B6
            }
        }
        get_field_0x4_00674B30(scene->field_9C, scene->field_D4, 0); // 0x7607DB
        CHandle__helper_006FD7F0(g_authManager);             // 0x7607E5
        if (g_authSession != 0)                              // 0x7607EA
            network__member_00464760(g_authSession);         // 0x7607F4
    }
    goto done;

noRequest:                                                  // 0x7607FB
    if (self->flag_2D != 0)                                  // 0x7607FB
        goto finish;
    race_setting_slots_reset_006731F0(g_sceneManager);       // 0x760806
    get_field_0x4_00674B30(g_sceneManager->field_9C,
                           g_sceneManager->field_D4, 0);    // 0x760820

done:                                                       // 0x760825
    clonekart_log_write();                                  // 0x760825
    self->field_34 = 3;                                     // 0x76082D
    self->state_2C = 0;                                     // 0x760834
    *(uint8_t *)(self->handle_28 + 0xF1) = 1;               // 0x760838

finish:                                                     // 0x76083F
    alias_of_screen_label_append_00854E70(0x9F510C, 0x94, 0x14); // 0x76084B
    __security_check_cookie(g_securityCookie);              // 0x76086E
}
// ---------------------------------------------------------------------------
// @lift 007667F0
// @branches 14
// @indirect 8
// @delegatedGlobals 0x00A57ABC
// ---------------------------------------------------------------------------
// network__member_007667F0 - submits the pending All.Net auth request.
//
// Under g_authObject's mutex it snapshots 0x108 dwords of the object at
// +0xD3C into the frame, then packs two 0x108-byte entries into a dword vector
// (eight dwords per block, reserved through 0x61F910) and calls 0x6FE210 with
// the two staged strings and the vector. The count at +0xD0C decides whether
// anything is submitted; the temporary strings are freed through the global
// block counter. SEH elided.
void network__member_007667F0()
{
    if (g_authObject == 0)                                  // 0x766824
        return;

    MsvcString requestText;                                 // [ebp-0x48]
    init_string(&requestText);                              // 0x76684B..59
    {
        uint32_t text = helper_clHttpReq_AMIDInfo_006088C0(g_sceneManager->field_108,
                                                            g_amidInfo); // 0x766842
        std_string_assign(&requestText, (const char *)text, string_length((const char *)text)); // 0x76686E
    }
    MsvcString bodyText;                                    // [ebp-0x2C]
    init_string(&bodyText);                                 // 0x766887..91
    {
        const char *s = msg_called_clallnetauthmanager_00462AF0(); // 0x76687E
        std_string_assign(&bodyText, s, string_length(s));   // 0x7668A6
    }
    bool started = true;                                    // [ebp-4] byte

    uint32_t alloc = import_009433AC(0);                     // 0x7668CE

    WaitForSingleObject((void *)g_authObject->mutex_CFC, 0xFFFFFFFFu); // 0x7668F2
    int32_t pending = g_authObject->count_D0C;               // 0x7668FA
    ReleaseMutex((void *)g_authObject->mutex_CFC);           // 0x766901
    if (pending <= 0) {                                     // 0x766909
        log_printf_va(0x9F5A30, 3);                          // 0x766AC5
        goto releaseStrings;
    }

    {
        uint8_t snapshot[0x420];                            // [ebp-0x468]
        face_detect__reset_records_0042D320(snapshot);       // 0x766927
        WaitForSingleObject((void *)g_authObject->mutex_CFC, 0xFFFFFFFFu); // 0x766943
        memcpy(snapshot, g_authObject->snapshot_D3C, 0x420); // 0x766956 rep movsd
        ReleaseMutex((void *)g_authObject->mutex_CFC);       // 0x76695F

        uint32_t authEnv = g_sceneManager->field_108;        // 0x76683C [ebp-0x494]
        uint32_t arg490 = g_sceneManager->field_598;         // 0x7668C2
        uint32_t arg48C = g_sceneManager->field_59C;         // 0x7668C8
        uint32_t arg488 = alloc;                             // 0x7668E6
        uint32_t arg484 = 0;                                 // 0x7668EC edx after the import (role not established)
        uint32_t arg498 = g_sceneManager->field_26EC;        // 0x766921

        uint32_t *blocksBegin = 0;                           // [ebp-0x478]
        uint32_t *blocksEnd = 0;                             // [ebp-0x474]
        uint32_t *blocksCap = 0;                             // [ebp-0x470]
        uint32_t blocksCount = 0;                            // [ebp-0x47C]
        uint8_t *entry = snapshot + 0x10;                    // ebx = ebp-0x458
        for (int block = 0; block < 2; ++block) {            // 0x766997
            uint32_t staged[8];                             // [ebp-0x4B8]
            staged[1] = *(uint32_t *)(entry - 0x04);         // 0x76699A
            staged[2] = *(uint32_t *)(entry);                // 0x7669A2
            staged[3] = *(uint32_t *)(entry + 0x08);         // 0x7669AB
            staged[4] = *(uint32_t *)(entry - 0x0C);         // 0x7669B4
            staged[5] = *(uint32_t *)(entry - 0x08);         // 0x7669C3
            staged[6] = *(uint32_t *)(entry + 0x04);         // 0x7669D2
            staged[7] = blocksCount;                        // 0x7669BD
            // staged[0] is not written on this path in the original either.
            uint32_t *cursor = staged;                       // lea ecx
            if ((uint32_t)cursor < (uint32_t)blocksEnd &&    // 0x7669DA
                (uint32_t)blocksBegin <= (uint32_t)cursor) { // 0x7669DE
                uint32_t distance = (uint32_t)(cursor - blocksBegin); // 0x7669E2
                if (blocksBegin == blocksCap)               // 0x7669E4
                    std_vector_reserve_0061F910(&blocksBegin); // 0x7669EE
                uint32_t *slot = (uint32_t *)((distance & 0xFFFFFFE0u) +
                                              (uint32_t)blocksBegin); // 0x7669FF..A02
                if (blocksEnd != 0) {                       // 0x766A04
                    for (int k = 0; k < 8; ++k)              // 0x766A2F rep movsd
                        slot[k] = staged[k];
                }
            }
            blocksCount += 1;                               // 0x766A3E
            blocksEnd = (uint32_t *)((uint8_t *)blocksEnd + 0x20); // 0x766A3F
            entry += 0x108;                                 // 0x766A42
        }

        network__member_006FE210(
            g_authManager,                                  // 0x766A9C push [0xec2a28]
            authEnv,                                        // 0x766A9B
            &requestText,                                   // 0x766A9A
            &bodyText,                                      // 0x766A90
            arg490, arg48C, arg488, arg484, arg498,          // 0x766A86..76
            blocksBegin);                                   // 0x766A6F
        if (blocksBegin != 0) {                             // 0x766AA8
            --g_liveBlockCount;                             // 0x766AAC
            free(blocksBegin);                              // 0x766AB3
        }
    }

releaseStrings:                                             // 0x766ACA
    if (bodyText.capacity_14 >= 0x10) {                      // 0x766AF5
        --g_liveBlockCount;                                 // 0x766AFD
        free(bodyText.buffer_00);                           // 0x766B04
    }
    reset_string(&bodyText);                                // 0x766B0D..1B
    if (requestText.capacity_14 >= 0x10) {                   // 0x766B1F
        --g_liveBlockCount;                                 // 0x766B27
        free(requestText.buffer_00);                        // 0x766B2E
    }
    started = false;
    (void)started;
    __security_check_cookie(g_securityCookie);              // 0x766B4A
}
    }
}
