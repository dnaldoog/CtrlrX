#pragma once
#include "stdafx.h"

namespace luatidy
{
    // Returns true on success. On failure errorOut is filled and the caller should leave the text alone.
    bool tryBeautifyLuaSource (const juce::String& source,
                               const juce::String& indentUnit,
                               juce::String& resultOut,
                               juce::String& errorOut);
}