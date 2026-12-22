Lua 5.4.7 (MIT, (c) Lua.org, PUC-Rio), from https://github.com/lua/lua tag v5.4.7.

Changes: files renamed to .cpp, so Lua errors are C++ exceptions and C++ destructors run;
`luaconf.h` defines LLONG_MAX where the toolchain does not; `lstrlib.cpp` limits pattern backtracking (`KOPPLO_MATCH_STEPS`). The io, os, debug, package and
coroutine libraries are left out.
