/*
  ==============================================================================

    CtrlrLuaTidy.cpp
    Created: 6 Dec 2026 5:04:42pm
    Author:  zan64

  ==============================================================================
*/
#include "stdafx.h"
#include "CtrlrLuaTidy.h"
// plus whatever header you normally use to get lua.h / lauxlib.h / lualib.h

namespace
{
    // Loads a BinaryData resource and registers it as package.preload[modName]
    bool preloadModule (lua_State* L, const char* modName, const char* resourceName)
    {
        int size = 0;
        const char* data = BinaryData::getNamedResource (resourceName, size);
        if (data == nullptr) return false;
        if (luaL_loadbuffer (L, data, (size_t) size, modName) != 0) return false;

        lua_getglobal (L, "package");
        lua_getfield (L, -1, "preload");
        lua_pushvalue (L, -3);          // copy of the loaded chunk
        lua_setfield (L, -2, modName);  // package.preload[modName] = chunk
        lua_pop (L, 3);                 // preload, package, chunk
        return true;
    }
}

bool luatidy::tryBeautifyLuaSource (const juce::String& source, const juce::String& indentUnit,
                                    juce::String& resultOut, juce::String& errorOut)
{
    lua_State* L = luaL_newstate();   // private state: isolated from any panel's globals
    if (L == nullptr) { errorOut = "Could not create Lua state"; return false; }
    luaL_openlibs (L);

    bool ok = false;

    // Adjust the module names and resource names to match the files you actually added
    if (! preloadModule (L, "Scope",           "Scope_lua")
     || ! preloadModule (L, "Util",            "Util_lua")
     || ! preloadModule (L, "ParseLua",        "ParseLua_lua")
     || ! preloadModule (L, "FormatBeautiful", "FormatBeautiful_lua"))
    {
        errorOut = "Lua tidy resources are missing";
    }
    else
    {
        int glueSize = 0;
        const char* glue = BinaryData::getNamedResource ("luatidy_glue_lua", glueSize);

        if (glue != nullptr
            && luaL_loadbuffer (L, glue, (size_t) glueSize, "luatidy_glue") == 0
            && lua_pcall (L, 0, 1, 0) == 0)          // glue returns the format function
        {
            lua_pushlstring (L, source.toRawUTF8(),     source.getNumBytesAsUTF8());
            lua_pushlstring (L, indentUnit.toRawUTF8(), indentUnit.getNumBytesAsUTF8());

            if (lua_pcall (L, 2, 2, 0) == 0)
            {
                if (lua_isstring (L, -2))
                {
                    size_t len = 0;
                    const char* s = lua_tolstring (L, -2, &len);
                    resultOut = juce::String::fromUTF8 (s, (int) len);
                    ok = true;
                }
                else
                {
                    errorOut = lua_isstring (L, -1) ? juce::String::fromUTF8 (lua_tostring (L, -1))
                                                    : juce::String ("Unknown formatter failure");
                }
            }
            else
                errorOut = juce::String::fromUTF8 (lua_tostring (L, -1));
        }
        else if (errorOut.isEmpty())
            errorOut = (lua_gettop (L) > 0 && lua_isstring (L, -1))
                         ? juce::String::fromUTF8 (lua_tostring (L, -1))
                         : juce::String ("Could not load the Lua tidy script");
    }

    lua_close (L);
    return ok;
}