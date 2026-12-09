--
-- Beautifier
--
-- Returns a beautified version of the code, including comments
-- (comments live in the tokens' LeadingWhite lists; see emitLeading below)
--

local parser = require "ParseLua"
local ParseLua = parser.ParseLua
local util = require "Util"
local lookupify = util.lookupify

local LowerChars =
    lookupify {
    "a",
    "b",
    "c",
    "d",
    "e",
    "f",
    "g",
    "h",
    "i",
    "j",
    "k",
    "l",
    "m",
    "n",
    "o",
    "p",
    "q",
    "r",
    "s",
    "t",
    "u",
    "v",
    "w",
    "x",
    "y",
    "z"
}
local UpperChars =
    lookupify {
    "A",
    "B",
    "C",
    "D",
    "E",
    "F",
    "G",
    "H",
    "I",
    "J",
    "K",
    "L",
    "M",
    "N",
    "O",
    "P",
    "Q",
    "R",
    "S",
    "T",
    "U",
    "V",
    "W",
    "X",
    "Y",
    "Z"
}
local Digits = lookupify {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"}

local PRESERVE_BLANK_LINES = true -- keep (at most) one blank line wherever the source had one

-- Private marker bytes, removed again before the result is returned.
-- (The glue script refuses sources that already contain them.)
local TRAIL_OPEN, TRAIL_CLOSE, BLANK = "\1", "\2", "\3"

local COMMENT_CLOSERS = lookupify {"end", "else", "elseif", "until"}

local function tokenPosLess(a, b)
    if (a.Line or 0) ~= (b.Line or 0) then
        return (a.Line or 0) < (b.Line or 0)
    end
    return (a.Char or 0) < (b.Char or 0)
end

-- Collects the tokens of a statement header and of its expressions,
-- but NOT the tokens of nested statement bodies (formatStatlist deals with those).
local WALK_SKIP = {Scope = true, Variable = true, Body = true, Tokens = true, Semicolon = true, LeadingWhite = true}
local function walkTokens(node, acc, visited)
    if type(node) ~= "table" or visited[node] then
        return
    end
    visited[node] = true
    if node.AstType and node.Tokens then
        for _, t in ipairs(node.Tokens) do
            acc[#acc + 1] = t
        end
    end
    for k, v in pairs(node) do
        if type(v) == "table" and not WALK_SKIP[k] then
            walkTokens(v, acc, visited)
        end
    end
end

-- The `end` / `else` / `elseif` / `until` keywords of a statement, in source order
local function closerTokens(tokens)
    local list = {}
    for _, t in ipairs(tokens or {}) do
        if t.Type == "Keyword" and COMMENT_CLOSERS[t.Data] then
            list[#list + 1] = t
        end
    end
    return list
end

local function firstTokenOfExpr(e)
    while e do
        if e.Base then
            e = e.Base
        elseif e.AstType == "BinopExpr" then
            e = e.Lhs
        else
            return e.Tokens and e.Tokens[1]
        end
    end
end

local function firstTokenOf(stat)
    local t = stat.AstType
    if t == "AssignmentStatement" then
        return firstTokenOfExpr(stat.Lhs[1])
    elseif t == "CallStatement" then
        return firstTokenOfExpr(stat.Expression)
    end
    return stat.Tokens and stat.Tokens[1]
end

local function hasComment(tok)
    for _, w in ipairs(tok.LeadingWhite or {}) do
        if w.Type == "Comment" then
            return true
        end
    end
    return false
end

-- Reads the comments out of a token's leading whitespace.
--   items:      { text = "-- foo", same = <on the same line as the previous code>, blank = <blank line before it> }
--   tokenBlank: a blank line separates the last comment (or the previous code) from the token itself
local function scanLeading(tok)
    local items, nl = {}, 0
    for _, w in ipairs(tok.LeadingWhite or {}) do
        if w.Type == "Whitespace" then
            if w.Data == "\n" then
                nl = nl + 1
            end
        elseif w.Type == "Comment" then
            local same = (#items == 0 and nl == 0)
            items[#items + 1] = {
                text = (w.Data:gsub("[ \t\r]+$", "")),
                same = same,
                blank = (not same) and nl >= 2
            }
            nl = 0
        end
    end
    return items, nl >= 2
end

-- Returns the beautified source, or nil and a message.
--   ast        result of ParseLua
--   indentUnit "\t", "    ", ... (default four spaces)
--   tokenList  optional, the lexer's token list; when given, the result is refused
--              if a comment could not be placed
local function Format_Beautify(ast, indentUnit, tokenList)
    indentUnit = indentUnit or "    "
    local formatStatlist, formatExpr
    local indent = 0
    local EOL = "\n"
    local claimed = {} -- tokens whose comments have already been written out

    local function getIndentation()
        return string.rep(indentUnit, indent)
    end

    -- Writes the comments in front of `tok`. A comment on the same line as the previous code becomes a
    -- marker line which is glued onto the end of the previous output line once everything is formatted.
    local function emitLeading(tok, allowBlankBeforeToken)
        if not tok or claimed[tok] then
            return ""
        end
        claimed[tok] = true
        local items, tokenBlank = scanLeading(tok)
        local out = ""
        for _, it in ipairs(items) do
            if it.same then
                out = out .. TRAIL_OPEN .. it.text .. TRAIL_CLOSE .. EOL
            else
                if PRESERVE_BLANK_LINES and it.blank then
                    out = out .. BLANK
                end
                out = out .. getIndentation() .. it.text .. EOL
            end
        end
        if PRESERVE_BLANK_LINES and allowBlankBeforeToken and tokenBlank then
            out = out .. BLANK
        end
        return out
    end

    -- Comments in odd places (inside an argument list, between operands, ...) are moved above the statement
    local function hoistComments(stat)
        local acc = {}
        walkTokens(stat, acc, {})
        table.sort(acc, tokenPosLess)
        local out = ""
        for _, t in ipairs(acc) do
            if not claimed[t] and hasComment(t) then
                claimed[t] = true
                for _, it in ipairs((scanLeading(t))) do
                    out = out .. getIndentation() .. it.text .. EOL
                end
            end
        end
        return out
    end

    local function formatBlock(body, closer)
        indent = indent + 1
        local s = formatStatlist(body, closer)
        indent = indent - 1
        if s:sub(-2) == "\n\n" then
            s = s:sub(1, -2) -- no blank line in front of `end`
        end
        return s
    end

    local function joinStatementsSafe(a, b, sep)
        sep = sep or ""
        local aa, bb = a:sub(-1, -1), b:sub(1, 1)
        if UpperChars[aa] or LowerChars[aa] or aa == "_" then
            if not (UpperChars[bb] or LowerChars[bb] or bb == "_" or Digits[bb]) then
                --bb is a symbol, can join without sep
                return a .. b
            elseif bb == "(" then
                --prevent ambiguous syntax
                return a .. sep .. b
            else
                return a .. sep .. b
            end
        elseif Digits[aa] then
            if bb == "(" then
                --can join statements directly
                return a .. b
            else
                return a .. sep .. b
            end
        elseif aa == "" then
            return a .. b
        else
            if bb == "(" then
                --don't want to accidentally call last statement, can't join directly
                return a .. sep .. b
            else
                return a .. b
            end
        end
    end

    -- Table constructors are written on one line, unless they contain comments:
    -- then every entry gets its own line so the comments stay next to their entries.
    local function constructorHasComments(expr)
        local acc = {}
        walkTokens(expr, acc, {})
        for _, t in ipairs(acc) do
            if t ~= expr.Tokens[1] and not claimed[t] and hasComment(t) then
                return true
            end
        end
        return false
    end

    local function formatConstructorMultiline(expr)
        local toks = expr.Tokens
        local j = 2 -- toks[1] is the opening brace; comments in front of it belong to the enclosing statement
        local function take()
            local t = toks[j]
            j = j + 1
            return t
        end
        local out = "{" .. EOL
        indent = indent + 1
        local n = #expr.EntryList
        for i = 1, n do
            local entry = expr.EntryList[i]
            local first, text
            if entry.Type == "Key" then
                first = take() -- [
                take() -- ]
                take() -- =
                text = "[" .. formatExpr(entry.Key) .. "] = " .. formatExpr(entry.Value)
            elseif entry.Type == "KeyString" then
                first = take() -- name
                take() -- =
                text = entry.Key .. " = " .. formatExpr(entry.Value)
            else
                first = firstTokenOfExpr(entry.Value)
                text = formatExpr(entry.Value)
            end
            local sep = toks[j]
            if sep and sep.Type == "Symbol" and (sep.Data == "," or sep.Data == ";") then
                j = j + 1
            end
            out = out .. emitLeading(first, true) .. getIndentation() .. text .. (i < n and "," or "") .. EOL
        end
        out = out .. emitLeading(toks[#toks], false) -- comments in front of the closing brace
        indent = indent - 1
        return out .. getIndentation() .. "}"
    end

    formatExpr = function(expr)
        local out = string.rep("(", expr.ParenCount or 0)
        if expr.AstType == "VarExpr" then
            if expr.Variable then
                out = out .. expr.Variable.Name
            else
                out = out .. expr.Name
            end
        elseif expr.AstType == "NumberExpr" then
            out = out .. expr.Value.Data
        elseif expr.AstType == "StringExpr" then
            out = out .. expr.Value.Data
        elseif expr.AstType == "BooleanExpr" then
            out = out .. tostring(expr.Value)
        elseif expr.AstType == "NilExpr" then
            out = joinStatementsSafe(out, "nil")
        elseif expr.AstType == "BinopExpr" then
            out = joinStatementsSafe(out, formatExpr(expr.Lhs)) .. " "
            out = joinStatementsSafe(out, expr.Op) .. " "
            out = joinStatementsSafe(out, formatExpr(expr.Rhs))
        elseif expr.AstType == "UnopExpr" then
            out = joinStatementsSafe(out, expr.Op) .. (#expr.Op ~= 1 and " " or "")
            out = joinStatementsSafe(out, formatExpr(expr.Rhs))
        elseif expr.AstType == "DotsExpr" then
            out = out .. "..."
        elseif expr.AstType == "CallExpr" then
            out = out .. formatExpr(expr.Base)
            out = out .. "("
            for i = 1, #expr.Arguments do
                out = out .. formatExpr(expr.Arguments[i])
                if i ~= #expr.Arguments then
                    out = out .. ", "
                end
            end
            out = out .. ")"
        elseif expr.AstType == "TableCallExpr" then
            out = out .. formatExpr(expr.Base) .. " "
            out = out .. formatExpr(expr.Arguments[1])
        elseif expr.AstType == "StringCallExpr" then
            out = out .. formatExpr(expr.Base) .. " "
            out = out .. expr.Arguments[1].Data
        elseif expr.AstType == "IndexExpr" then
            out = out .. formatExpr(expr.Base) .. "[" .. formatExpr(expr.Index) .. "]"
        elseif expr.AstType == "MemberExpr" then
            out = out .. formatExpr(expr.Base) .. expr.Indexer .. expr.Ident.Data
        elseif expr.AstType == "Function" then
            -- anonymous function
            out = out .. "function("
            if #expr.Arguments > 0 then
                for i = 1, #expr.Arguments do
                    out = out .. expr.Arguments[i].Name
                    if i ~= #expr.Arguments then
                        out = out .. ", "
                    elseif expr.VarArg then
                        out = out .. ", ..."
                    end
                end
            elseif expr.VarArg then
                out = out .. "..."
            end
            out = out .. ")" .. EOL
            local closers = closerTokens(expr.Tokens)
            out = joinStatementsSafe(out, formatBlock(expr.Body, closers[1]))
            out = joinStatementsSafe(out, getIndentation() .. "end")
        elseif expr.AstType == "ConstructorExpr" and constructorHasComments(expr) then
            out = out .. formatConstructorMultiline(expr)
        elseif expr.AstType == "ConstructorExpr" then
            out = out .. "{ "
            for i = 1, #expr.EntryList do
                local entry = expr.EntryList[i]
                if entry.Type == "Key" then
                    out = out .. "[" .. formatExpr(entry.Key) .. "] = " .. formatExpr(entry.Value)
                elseif entry.Type == "Value" then
                    out = out .. formatExpr(entry.Value)
                elseif entry.Type == "KeyString" then
                    out = out .. entry.Key .. " = " .. formatExpr(entry.Value)
                end
                if i ~= #expr.EntryList then
                    out = out .. ", "
                end
            end
            out = out .. " }"
        elseif expr.AstType == "Parentheses" then
            out = out .. "(" .. formatExpr(expr.Inner) .. ")"
        end
        out = out .. string.rep(")", expr.ParenCount or 0)
        return out
    end

    local formatStatement = function(statement)
        local out = ""
        if statement.AstType == "AssignmentStatement" then
            out = getIndentation()
            for i = 1, #statement.Lhs do
                out = out .. formatExpr(statement.Lhs[i])
                if i ~= #statement.Lhs then
                    out = out .. ", "
                end
            end
            if #statement.Rhs > 0 then
                out = out .. " = "
                for i = 1, #statement.Rhs do
                    out = out .. formatExpr(statement.Rhs[i])
                    if i ~= #statement.Rhs then
                        out = out .. ", "
                    end
                end
            end
        elseif statement.AstType == "CallStatement" then
            out = getIndentation() .. formatExpr(statement.Expression)
        elseif statement.AstType == "LocalStatement" then
            out = getIndentation() .. out .. "local "
            for i = 1, #statement.LocalList do
                out = out .. statement.LocalList[i].Name
                if i ~= #statement.LocalList then
                    out = out .. ", "
                end
            end
            if #statement.InitList > 0 then
                out = out .. " = "
                for i = 1, #statement.InitList do
                    out = out .. formatExpr(statement.InitList[i])
                    if i ~= #statement.InitList then
                        out = out .. ", "
                    end
                end
            end
        elseif statement.AstType == "IfStatement" then
            local closers = closerTokens(statement.Tokens) -- closers[i] ends the body of clause i
            out = getIndentation() .. joinStatementsSafe("if ", formatExpr(statement.Clauses[1].Condition))
            out = joinStatementsSafe(out, " then") .. EOL
            out = joinStatementsSafe(out, formatBlock(statement.Clauses[1].Body, closers[1]))
            for i = 2, #statement.Clauses do
                local st = statement.Clauses[i]
                if st.Condition then
                    out = joinStatementsSafe(out, getIndentation() .. "elseif ")
                    out = joinStatementsSafe(out, formatExpr(st.Condition))
                    out = joinStatementsSafe(out, " then") .. EOL
                else
                    out = joinStatementsSafe(out, getIndentation() .. "else") .. EOL
                end
                out = joinStatementsSafe(out, formatBlock(st.Body, closers[i]))
            end
            out = joinStatementsSafe(out, getIndentation() .. "end") .. EOL
        elseif statement.AstType == "WhileStatement" then
            local closers = closerTokens(statement.Tokens)
            out = getIndentation() .. joinStatementsSafe("while ", formatExpr(statement.Condition))
            out = joinStatementsSafe(out, " do") .. EOL
            out = joinStatementsSafe(out, formatBlock(statement.Body, closers[1]))
            out = joinStatementsSafe(out, getIndentation() .. "end") .. EOL
        elseif statement.AstType == "DoStatement" then
            local closers = closerTokens(statement.Tokens)
            out = getIndentation() .. joinStatementsSafe(out, "do") .. EOL
            out = joinStatementsSafe(out, formatBlock(statement.Body, closers[1]))
            out = joinStatementsSafe(out, getIndentation() .. "end") .. EOL
        elseif statement.AstType == "ReturnStatement" then
            out = getIndentation() .. "return "
            for i = 1, #statement.Arguments do
                out = joinStatementsSafe(out, formatExpr(statement.Arguments[i]))
                if i ~= #statement.Arguments then
                    out = out .. ", "
                end
            end
        elseif statement.AstType == "BreakStatement" then
            out = getIndentation() .. "break"
        elseif statement.AstType == "RepeatStatement" then
            local closers = closerTokens(statement.Tokens)
            out = getIndentation() .. "repeat" .. EOL
            out = joinStatementsSafe(out, formatBlock(statement.Body, closers[1]))
            out = joinStatementsSafe(out, getIndentation() .. "until ")
            out = joinStatementsSafe(out, formatExpr(statement.Condition)) .. EOL
        elseif statement.AstType == "Function" then
            local closers = closerTokens(statement.Tokens)
            if statement.IsLocal then
                out = "local "
            end
            out = joinStatementsSafe(out, "function ")
            out = getIndentation() .. out
            if statement.IsLocal then
                out = out .. statement.Name.Name
            else
                out = out .. formatExpr(statement.Name)
            end
            out = out .. "("
            if #statement.Arguments > 0 then
                for i = 1, #statement.Arguments do
                    out = out .. statement.Arguments[i].Name
                    if i ~= #statement.Arguments then
                        out = out .. ", "
                    elseif statement.VarArg then
                        out = out .. ",..."
                    end
                end
            elseif statement.VarArg then
                out = out .. "..."
            end
            out = out .. ")" .. EOL
            out = joinStatementsSafe(out, formatBlock(statement.Body, closers[1]))
            out = joinStatementsSafe(out, getIndentation() .. "end") .. EOL
        elseif statement.AstType == "GenericForStatement" then
            local closers = closerTokens(statement.Tokens)
            out = getIndentation() .. "for "
            for i = 1, #statement.VariableList do
                out = out .. statement.VariableList[i].Name
                if i ~= #statement.VariableList then
                    out = out .. ", "
                end
            end
            out = out .. " in "
            for i = 1, #statement.Generators do
                out = joinStatementsSafe(out, formatExpr(statement.Generators[i]))
                if i ~= #statement.Generators then
                    out = joinStatementsSafe(out, ", ")
                end
            end
            out = joinStatementsSafe(out, " do") .. EOL
            out = joinStatementsSafe(out, formatBlock(statement.Body, closers[1]))
            out = joinStatementsSafe(out, getIndentation() .. "end") .. EOL
        elseif statement.AstType == "NumericForStatement" then
            local closers = closerTokens(statement.Tokens)
            out = getIndentation() .. "for "
            out = out .. statement.Variable.Name .. " = "
            out = out .. formatExpr(statement.Start) .. ", " .. formatExpr(statement.End)
            if statement.Step then
                out = out .. ", " .. formatExpr(statement.Step)
            end
            out = joinStatementsSafe(out, " do") .. EOL
            out = joinStatementsSafe(out, formatBlock(statement.Body, closers[1]))
            out = joinStatementsSafe(out, getIndentation() .. "end") .. EOL
        elseif statement.AstType == "LabelStatement" then
            out = getIndentation() .. "::" .. statement.Label .. "::" .. EOL
        elseif statement.AstType == "GotoStatement" then
            out = getIndentation() .. "goto " .. statement.Label .. EOL
        else
            print("Unknown AST Type: ", statement.AstType)
        end
        return out
    end

    -- A statement together with the comments that belong to it. Returns text that ends with EOL.
    local function formatStatementWithComments(stat)
        if stat.AstType == "Eof" then
            -- comments after the last statement hang off the end-of-file token
            return emitLeading(stat.Tokens and stat.Tokens[1], false)
        end
        local lead = emitLeading(firstTokenOf(stat), true)
        local text = formatStatement(stat) -- also claims the comments inside nested bodies and constructors
        return lead .. hoistComments(stat) .. text .. EOL
    end

    formatStatlist = function(statList, closerToken)
        local out = ""
        for _, stat in ipairs(statList.Body) do
            local piece = formatStatementWithComments(stat)
            if out == "" then
                piece = piece:gsub("^" .. BLANK, "") -- no blank line at the top of a block or file
            end
            out = joinStatementsSafe(out, piece)
        end
        if closerToken then
            -- comments in front of `end` / `else` / `elseif` / `until` stay inside the block
            local tail = emitLeading(closerToken, false)
            if out == "" then
                tail = tail:gsub("^" .. BLANK, "")
            end
            out = out .. tail
        end
        return out
    end

    local result = formatStatlist(ast)

    if tokenList then
        for _, t in ipairs(tokenList) do
            if hasComment(t) and not claimed[t] then
                return nil, "A comment on line " .. tostring(t.Line) .. " could not be placed."
            end
        end
    end

    -- glue same-line comments onto the end of the preceding line (keeping any blank lines that followed it)
    result = result:gsub("(\n+)" .. TRAIL_OPEN .. "([^" .. TRAIL_CLOSE .. "]*)" .. TRAIL_CLOSE, function(nl, c)
        return " " .. c .. nl:sub(2)
    end)
    -- a same-line comment with no code in front of it (start of the file)
    result = result:gsub("^" .. TRAIL_OPEN .. "([^" .. TRAIL_CLOSE .. "]*)" .. TRAIL_CLOSE, "%1")
    -- one blank line wherever the source had one
    result = result:gsub("\n*" .. BLANK, "\n\n")
    -- exactly one newline at the end of the file
    result = result:gsub("\n+$", "\n")
    return result
end

return Format_Beautify
