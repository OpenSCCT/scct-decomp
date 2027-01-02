// used_shader_set.cpp -- the set of the shaders the game has used, which the exit code empties
//
// The set is a static object of the function that records the shaders. It is a static object of the file here, as only
// its exit code is wanted.
#include <set>
#include "../core/files.h"

static std::set<DWORD> s_knownShaders;      // 0x1123035c
