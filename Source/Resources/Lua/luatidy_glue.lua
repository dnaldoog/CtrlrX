local ParseLua = require("ParseLua").ParseLua
local Beautify = require("FormatBeautiful")

return function(src, indent)
  local f, err = loadstring(src)
  if not f then return nil, "Code doesn't compile: " .. tostring(err) end

  local ok, ast = ParseLua(src)
  if not ok then return nil, "Parse error: " .. tostring(ast) end

  local okFmt, out = pcall(Beautify, ast, indent)
  if not okFmt then return nil, "Formatter error: " .. tostring(out) end

  local g = loadstring(out)
  if not g or string.dump(f, true) ~= string.dump(g, true) then
    return nil, "Formatted output differs from the original, so nothing was changed."
  end
  return out
end