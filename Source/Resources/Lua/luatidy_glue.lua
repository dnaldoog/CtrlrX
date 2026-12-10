-- luatidy_glue.lua
-- Returns function(src, indent) -> formatted source, or nil + error message.
-- Never returns text that differs from the input in anything but layout.

local Parser = require("ParseLua")
local Beautify = require("FormatBeautiful")

-- Counts comments, skipping anything inside quoted or long strings
local function countComments(src)
  local n, i, len = 0, 1, #src
  while i <= len do
    local c = src:sub(i, i)
    if c == '-' and src:sub(i, i + 1) == '--' then
      n = n + 1
      local eq = src:match('^%-%-%[(=*)%[', i)
      if eq then
        local _, e = src:find(']' .. eq .. ']', i, true)
        i = (e or len) + 1
      else
        local e = src:find('\n', i, true)
        i = (e or len) + 1
      end
    elseif c == '"' or c == "'" then
      local j = i + 1
      while j <= len do
        local d = src:sub(j, j)
        if d == '\\' then j = j + 2
        elseif d == c then break
        else j = j + 1 end
      end
      i = j + 1
    elseif c == '[' then
      local eq = src:match('^%[(=*)%[', i)
      if eq then
        local _, e = src:find(']' .. eq .. ']', i, true)
        i = (e or len) + 1
      else
        i = i + 1
      end
    else
      i = i + 1
    end
  end
  return n
end

return function(src, indent)
  -- bytes the formatter uses internally as markers
  if src:find("[\1\2\3]") then
    return nil, "The code contains control characters (1-3) that Lua Tidy uses internally."
  end

  local f, err = loadstring(src)
  if not f then return nil, "Code doesn't compile: " .. tostring(err) end

  local okLex, tokObj = Parser.LexLua(src)
  if not okLex then return nil, "Lexer error: " .. tostring(tokObj) end

  local okParse, ast = Parser.ParseLua(tokObj)
  if not okParse then return nil, "Parse error: " .. tostring(ast) end

  local okFmt, out, ferr = pcall(Beautify, ast, indent, tokObj:getTokenList())
  if not okFmt then return nil, "Formatter error: " .. tostring(out) end
  if not out then return nil, ferr or "Formatter failed" end

  local g, err2 = loadstring(out)
  if not g then return nil, "Formatted code doesn't compile: " .. tostring(err2) end
  if string.dump(f, true) ~= string.dump(g, true) then
    return nil, "Formatted output differs from the original, so nothing was changed."
  end
  if countComments(src) ~= countComments(out) then
    return nil, "Formatting would remove comments, so nothing was changed."
  end
  return out
end
