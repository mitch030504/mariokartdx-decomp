// chunk4d_network_o - 008AD810, the record-to-byte-stream serializer.
// The guest appends command bytes to g_stream_EC5C00 with a length counter at
// 0xEC6278. The per-field bit tests are kept; the record is addressed by
// offset (base 0xEC678F, stride 0x638).
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 008AD810
// @branches 54
// @indirect 0
// ---------------------------------------------------------------------------
// network__member_008AD810: serializes record [ebp+8] (a byte index) into the
// global byte stream. Returns 0 on success, negative error codes:
//   0xFFFFFFF5 no stream, 0xFFFFFFF4 bad index, 0xFFFFFFED helper mismatch,
//   0xFFFFFFF0 stream overflow.
uint32_t network__member_008AD810(uint8_t index)
{
    uint8_t *stream = (uint8_t *)(uintptr_t)0x00EC5C00;
    uint32_t *length = (uint32_t *)(uintptr_t)0x00EC6278;
    if (stream[0] == 0)                          // 0x8AD81F
        return 0xFFFFFFF5u;
    if (index > stream[0])                      // 0x8AD82D
        return 0xFFFFFFF4u;
    if (*(uint32_t *)(uintptr_t)0x00EC6298 == 0xA3C1) { // 0x8AD841
        network__helper_008AF120();              // 0x8AD849
        if (*(uint32_t *)(uintptr_t)0x00EC6294 == 0xA3C1) // 0x8AD84E
            return 0xFFFFFFEDu;
    }

    uint8_t *rec = (uint8_t *)(uintptr_t)(0x00EC678F + (uint32_t)index * 0x638); // 0x8AD864
    auto emit = [&](uint8_t value) {
        stream[*length] = value;                 // 0x8AD875 pattern: [len + 0xEC5C01]
        ++*length;
    };

    *(uint8_t *)(uintptr_t)0x00EC6261 = index;   // 0x8AD875
    stream[1] = 0xE0;                            // 0x8AD87B
    stream[2] = index;                          // 0x8AD882
    *length = 3;                                // 0x8AD888
    if (rec[1] != 0 && rec[2] != 0) {            // 0x8AD890/89A
        stream[6] = (uint8_t)((rec[2] + 7) >> 3); // 0x8AD8A7
        stream[4] = 0x20;                        // 0x8AD8B1
        stream[5] = rec[1];                      // 0x8AD8B8
        *length = 6;                            // 0x8AD8BE
    }

    if (rec[2] != 0) {                           // 0x8AD8CA
        emit(0x21);                             // 0x8AD8D2
        emit(rec[2]);                           // 0x8AD8E4
        ++*length;                              // 0x8AD8F2 (reserved byte)
        for (uint32_t n = 0; n < rec[2]; ++n) {  // 0x8ADAA4
            uint8_t *e = rec + 0x35 + n * 0x1C;  // ecx = rec+0x4D
            uint32_t state = *(uint32_t *)(e + 0x08); // [ecx-0x10]
            switch (state) {
            case 0:
                if (*(uint16_t *)(e + 0x18) != 0) { // 0x8AD93E
                    uint16_t v = *(uint16_t *)(e + 0x12); // 0x8AD943
                    if (*(uint16_t *)(e + 0x18) > v)  // 0x8AD94A
                        *(uint16_t *)(e + 0x18) = v;  // 0x8AD94C
                    uint16_t sum = *(uint16_t *)(e + 0x16) + *(uint16_t *)(e + 0x18); // 0x8AD953
                    uint16_t limit = *(uint16_t *)(e + 0x14); // 0x8AD956
                    if (sum < limit) {       // 0x8AD960
                        int16_t scaled = (int16_t)(*(int16_t *)e * (int16_t)limit); // 0x8AD966 imul si,di
                        *(uint16_t *)(e + 0x12) = (uint16_t)(scaled - sum); // 0x8AD96A
                        *(uint16_t *)(e + 0x16) = sum; // 0x8AD96D
                        *(uint16_t *)(e + 0x18) = 0;   // 0x8AD977
                    } else {
                        uint16_t count = 0;      // 0x8AD980
                        do { sum = (uint16_t)(sum - limit); ++count; } // 0x8AD982
                        while (sum >= limit);    // 0x8AD988
                        *(uint16_t *)(e + 0x04) += count; // 0x8AD98A [ecx-0x14]
                        *(uint16_t *)(e + 0x16) = sum;    // 0x8AD991
                    }
                }
                if (*(uint16_t *)(e + 0x02) != 0) { // 0x8AD999
                    uint16_t v = (uint16_t)(*(uint16_t *)e + *(uint16_t *)(e + 0x02)); // 0x8AD9A2
                    *(uint16_t *)(e + 0x10) = v;  // 0x8AD9AA [ecx-8]
                    if (v > 0x3FFF) {           // 0x8AD9B1
                        *(uint16_t *)(e + 0x02) = 0; // 0x8AD9B5
                    } else {
                        *(uint32_t *)(e + 0x08) = 1; // 0x8AD9BB
                        goto entryState;
                    }
                } else {
                    uint16_t v = *(uint16_t *)(e + 0x04); // 0x8AD9C4
                    if (v != 0) {
                        uint16_t cur = *(uint16_t *)(e + 0x10); // 0x8AD9CD
                        if (cur < v) *(uint16_t *)(e + 0x04) = cur; // 0x8AD9D6
                        v = *(uint16_t *)(e + 0x04);
                        if (v != 0) {
                            *(uint16_t *)(e + 0x10) = (uint16_t)(cur - v); // 0x8AD9E5
                            *(uint32_t *)(e + 0x08) = 2; // 0x8AD9E9
                        }
                    }
                }
                break;
            case 3: *(uint32_t *)(e + 0x08) = 7; break; // 0x8AD928
            case 1: *(uint32_t *)(e + 0x08) = 8; break; // 0x8AD91C
            default: break;
            }
        entryState:                             // 0x8AD9F0
            {
                uint32_t st = *(uint32_t *)(e + 0x08);
                uint8_t value;
                if (st == 1) {                  // 0x8AD9F3
                    emit(0x35);                 // 0x8AD9F8
                    emit((uint8_t)(index + 1)); // 0x8ADA0D
                    emit(e[0x03]);              // 0x8ADA22 [ecx-0x15]
                    value = e[0x02];            // 0x8ADA28 [ecx-0x16]
                    *(uint32_t *)(e + 0x08) = 3; // 0x8ADA2C
                } else if (st == 2) {           // 0x8ADA35
                    emit(0x30);                 // 0x8ADA3A
                    emit((uint8_t)(index + 1)); // 0x8ADA4F
                    emit(e[0x05]);              // 0x8ADA64 [ecx-0x13]
                    value = e[0x04];            // 0x8ADA6A [ecx-0x14]
                    *(uint32_t *)(e + 0x08) = 4; // 0x8ADA6E
                } else {
                    goto nextEntry;
                }
                emit(value);                    // 0x8ADA80
                ++*length;                      // 0x8ADA8C reserved
            }
        nextEntry:
            ;
        }
    }

    if (rec[3] != 0) { emit(0x22); emit(rec[3]); } // 0x8ADADA..E1
    if (rec[4] != 0) { emit(0x23); emit(rec[4]); } // 0x8ADADA..E1

    if (rec[5] != 0) {                            // 0x8ADB07
        emit(0x24);                             // 0x8ADB10
        ++*length;                              // 0x8ADB1D
    }

    if (rec[6] > 0) {                            // 0x8ADB30
        for (int i = 0; i < (int)rec[6]; ++i) {   // 0x8ADBD0
            emit(0x25);                         // 0x8ADB34
            emit((uint8_t)(i + 1));              // 0x8ADB48
        }
    }

    if (*(uint16_t *)(rec + 0x0B) != 0) {         // 0x8ADB65
        emit(0x26);                             // 0x8ADB6A
        emit((uint8_t)(((uint32_t)*(uint16_t *)(rec + 0x0B) + 7) >> 3)); // 0x8ADB82
    }

    if (rec[8] != 0) {                            // 0x8ADB99
        emit(0x32);                             // 0x8ADB9D
        emit((uint8_t)((rec[8] + 7) >> 3));      // 0x8ADBB8
    }

    if (rec[9] != 0) {                            // 0x8ADBF3
        emit(0x33);                             // 0x8ADBF7
        emit(rec[9]);                           // 0x8ADC09
        for (uint32_t i = 0; i < rec[9]; ++i) {   // 0x8ADC30
            emit(rec[0x20B + i * 2 + 1]);        // 0x8ADC34
            emit(rec[0x20B + i * 2]);            // 0x8ADC48
        }
    }

    if (rec[0x0D] != 0 && rec[0x221] != 0 && rec[0x221] < 0x80) { // 0x8ADC5F..75
        emit(0x34);                             // 0x8ADC77
        emit(rec[0x221]);                       // 0x8ADC89
        for (uint32_t i = 0; i < rec[0x221]; ++i) // 0x8ADCA3
            emit(rec[0x222 + i]);               // 0x8ADCAA
    }

    if (rec[0x0E] != 0) { emit(0x70); emit(3); } // 0x8ADCED..CDB
    if (rec[0x10] != 0) {                         // 0x8ADCED
        uint32_t n = serial_queue_write_008AFE60(rec + 0x505, stream + 1, *length); // 0x8ADD03
        *length = n;                            // 0x8ADD0B
    }

    if (rec[0x0F] != 0) {                         // 0x8ADD10
        uint32_t count = rec[0x0F];
        for (uint32_t i = 0; i < count; ++i) {    // 0x8ADD30
            emit(0x74);                         // 0x8ADD30
            emit(0x11);                         // 0x8ADD41
            emit((uint8_t)(i + 1));              // 0x8ADD56
        }
        for (uint32_t i = 0; i < count; ++i) {    // 0x8ADD80
            emit(0x74);                         // 0x8ADD80
            emit(0x12);                         // 0x8ADD91
            emit((uint8_t)(i + 1));              // 0x8ADDA8
            emit(rec[0x2A5 + i * 6 + 1]);        // 0x8ADDBF
            emit(rec[0x2A5 + i * 6]);            // 0x8ADDD5
        }
    }

    if (rec[-4] != 0 && *(uint32_t *)(rec + 0x2DD) != 0) { // 0x8ADDF1 / 8ADDFF
        emit(0x70); emit(0x18); emit(0x50); emit(0x4C); // 0x8ADE0C..44
        uint16_t v = *(uint16_t *)(rec + 0x2D9);  // 0x8ADE50
        if (v > 0xFF) {                          // 0x8ADE63
            emit(2); emit((uint8_t)(v >> 8));    // 0x8ADE71..88
        } else {
            emit(0x14);                         // 0x8ADE68
        }
        emit(rec[0x2D9]);                       // 0x8ADE9F
        uint8_t b = rec[0x2DB];                  // 0x8ADEAA
        ++*length;                              // 0x8ADEB0
        if (b != 0) {                           // 0x8ADEB6
            emit(0x70); emit(0x18); emit(0x50); emit(0x4C); // 0x8ADEBA..F0
            ++*length;                          // 0x8ADEFC
            emit(0x80);                         // 0x8ADF01
            emit(b);                            // 0x8ADF13
            ++*length;                          // 0x8ADF1F
        }
    }

    *length = network__member_008B05F0(rec + 0x2E1, stream + 1); // 0x8ADF2F
    uint8_t header0 = stream[2];                 // 0x8ADF34
    uint8_t count = (uint8_t)(stream[2] - 2);     // 0x8ADF42
    stream[3] = count;                          // 0x8ADF44
    uint8_t sum = header0;                      // 0x8ADF34 cl
    uint8_t *p = &stream[3];                     // 0x8ADF49 edx = 0xEC5C03
    if (count != 0) {                            // 0x8ADF4E
        uint32_t n = count;
        do { sum += *p++; --n; } while (n != 0); // 0x8ADF53
    }
    *p = sum;                                   // 0x8ADF59
    if ((int32_t)*length < 0x100) {               // 0x8ADF5B
        jvs_frame_builder();                    // 0x8ADF72
        ++*(uint32_t *)(uintptr_t)0x00EC6708;     // 0x8ADF77
        return *length;                         // 0x8ADF7D
    }
    return 0xFFFFFFF0u;                          // 0x8ADF68
}
    }
}
