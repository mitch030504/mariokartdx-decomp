// ---------------------------------------------------------------------------
// clNetGameInput.cpp - the five snapshot getters
//
// All five are the same shape (lift 0x00716510..0x00716590):
//     index = this->player_index * 7;      // 0x1C bytes / 4
//     base  = [[0x00EC2A40]];
//     return base[index * 4 + <field>];
// The catalog names them dtor/vslotN from call-graph guesses; the bodies are
// getters, so they are named by the field they read.
// ---------------------------------------------------------------------------
#include "mkdx/game/input/clNetGameInput.h"
namespace mkdx {
// 0x00716510
// @lift 00716510
// @this ecx
// @class clNetGameInput
// @branches 0
// @indirect 0
float clNetGameInput::GetAnalog0()
{
    return g_jvsSnapshot->players[player_index].analog_00;
}
// 0x00716530
// @lift 00716530
// @this ecx
// @class clNetGameInput
// @branches 0
// @indirect 0
float clNetGameInput::GetAnalog1()
{
    return g_jvsSnapshot->players[player_index].analog_04;
}
// 0x00716550
// @lift 00716550
// @this ecx
// @class clNetGameInput
// @branches 0
// @indirect 0
float clNetGameInput::GetAnalog2()
{
    return g_jvsSnapshot->players[player_index].analog_08;
}
// 0x00716590
// @lift 00716590
// @this ecx
// @class clNetGameInput
// @branches 0
// @indirect 0
uint8_t clNetGameInput::GetSwitch0()
{
    return g_jvsSnapshot->players[player_index].switch_0C;
}
// 0x00716570
// @lift 00716570
// @this ecx
// @class clNetGameInput
// @branches 0
// @indirect 0
uint8_t clNetGameInput::GetSwitch1()
{
    return g_jvsSnapshot->players[player_index].switch_0D;
}
}
