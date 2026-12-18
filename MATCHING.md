# Matching against the original binary

The original `MK_AGP3_FINAL.exe` v1.18.16 was built with **Visual C++ 2010 SP1**
(VC10): PE linker 10.0, MSVCR100 imports, VC10 CRT markers, security cookie
`0xBB40E64E`, Rich header build **40219** -> `cl.exe 16.00.40219.01`.

A byte-match harness was set up on a real Windows Server 2022 VM with both
official toolsets: VS2022 Build Tools (`cl 19.44`) and the VC10 SP1 compiler
(`cl 16.00.40219.01`, Microsoft KB2519277 package + Windows SDK 7.1 ISO).

Baseline against the original PE (per-function alignment by `@lift` VA,
relocation-aware comparison, cross-checked with objdiff-cli):

| | VS2022 cl 19.44 | VC10 cl 16.00 |
|---|---:|---:|
| translation units compiled | 584 / 1,460 | 310 / 1,460 |
| functions aligned | 1,878 | 939 |
| exact instruction sequence | 51 | 29 |
| byte-identical | 42 | 22 |

On the 938 functions both compilers built, mean similarity is **35.6 %**
(VS2022) vs **43.4 %** (VC10); VC10 is closer on 588 and further on 209.
So the original compiler is measurably the right one, but the current source
is readable C++17 rather than match-style C++: that is now the limiting factor.
True matching needs per-function rewrites that are C++03-compatible and
compiled with VC10 against the SDK 7.1 headers.

This is a starting point, not a claim that any function is matched yet.
