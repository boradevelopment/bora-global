#include "AppParam.h"

#include <utility>
#include "Utilities.h"


// inline std::unordered_map<std::string, ParamMeta> AppParam::params;
// inline std::unordered_map<std::string, std::string> AppParam::aliasMap;
bool AppParam::registerParam(const std::string& key, const std::vector<std::string>& aliases, std::string description, bool takesValue) {
    ParamMeta meta;
    meta.key = key;
    meta.aliases = aliases;
    meta.description = std::move(description);
    meta.takesValue = takesValue;
    params[key] = meta;
    if (key.length() >= 4) aliasMap["--" + key] = key;
    else aliasMap["-" + key] = key;

    for (const auto& alias : aliases) {
        aliasMap[alias] = key;
    }
    return true;
}

void AppParam::initialize(int argc, char** argv)
{
    for (int i = 1; i < argc; ++i)
    {
        if (argv[i] == nullptr)
        {
            continue;
        }
        rawTokens.emplace_back(argv[i]);

        const std::string rawArg = argv[i];
        std::string arg = rawArg;
        std::string matchedKey;
        std::string attachedVal;
        bool isAttached = false;
        bool hasEqualSign = false;
        size_t eqPos = arg.find('=');

        if (eqPos != std::string::npos)
        {
            hasEqualSign = true;
            arg = rawArg.substr(0, eqPos);
        }
        auto itAlias = aliasMap.find(arg);
        if (itAlias != aliasMap.end())
        {
            matchedKey = itAlias->second;
        }
        else
        {
            for (const auto& [alias, key] : aliasMap)
            {
                if (alias.length() > 1 && arg.rfind(alias, 0) == 0)
                {
                    matchedKey = key;
                    attachedVal = arg.substr(alias.length());
                    isAttached = true;
                    break;
                }
            }
        }

        if (!matchedKey.empty())
        {
            ParamMeta& meta = params[matchedKey];
            meta.isSet = true;

            std::string valToStore;
            if (isAttached)
            {
                valToStore = attachedVal;
            }
            else if (hasEqualSign)
            {
                valToStore = rawArg.substr(eqPos + 1);
            }
            else if (meta.takesValue && i + 1 < argc && argv[i + 1] != nullptr && argv[i + 1][0] != '-')
            {
                valToStore = argv[++i];
            }
            else
            {
                valToStore = "1";
            }

            meta.values.push_back(valToStore);
            meta.value = valToStore;
        }
        else
        {
            ParamMeta& posMeta = params[""];
            posMeta.key = "";
            posMeta.isSet = true;

            const std::string& posVal = rawArg;
            posMeta.values.push_back(posVal);

            if (posMeta.value.empty())
            {
                posMeta.value = posVal;
            }
        }
    }
}

std::string AppParam::get(const std::string& key) {
    auto it = params.find(key);
    if (it != params.end()) return it->second.value;
    return "";
}

std::vector<std::string> AppParam::getValues(const std::string& key) {
    auto it = params.find(key);
    if (it != params.end()) return it->second.values;
    return {};
}

std::unordered_map<std::string, std::string> AppParam::getDefinitions(const std::string& key) {
    std::unordered_map<std::string, std::string> defs;
    auto rawValues = getValues(key);

    for (const auto& v : rawValues) {
        auto eqPos = v.find(L'=');
        if (eqPos != std::string::npos) {
            std::string macroName = v.substr(0, eqPos);
            std::string macroVal = v.substr(eqPos + 1);
            defs[macroName] = macroVal;
        } else {
            // E.g. -DFOO defaults to FOO = 1
            defs[v] = "1";
        }
    }
    return defs;
}

bool AppParam::has(const std::string& key) {
    auto it = params.find(key);
    return it != params.end() && it->second.isSet;
}

const std::unordered_map<std::string, ParamMeta>& AppParam::getAll() {
    return params;
}
std::vector<std::string> AppParam::getArray(const std::string& key) {
    auto it = params.find(key);
    if (it == params.end()) return {};

    std::string raw = it->second.value;

    if (raw.empty()) return {};

    // Remove outer brackets
    if (raw.front() == '[' && raw.back() == ']')
        raw = raw.substr(1, raw.size() - 2);

    std::vector<std::string> result;

    std::regex re(R"((\".*?\"|\S+))"); // Match quoted strings or non-whitespace tokens
    auto begin = std::sregex_iterator(raw.begin(), raw.end(), re);
    auto end = std::sregex_iterator();

    for (auto i = begin; i != end; ++i) {
        std::string token = (*i)[1].str();

        // Remove quotes if present
        if (!token.empty() && token.front() == L'"' && token.back() == L'"') {
            token = token.substr(1, token.size() - 2);
        }

        result.push_back(token);
    }

    return result;
}

namespace
{

} // namespace

std::vector<std::string> AppParam::getArgumentsBeforeKey(const std::string& key)
{
    const size_t idx = findSplitIndex(rawTokens, key);
    return std::vector(rawTokens.begin(), rawTokens.begin() + idx);
}

std::vector<std::string> AppParam::getArgumentsAfterKey(const std::string& key)
{
    const size_t idx = findSplitIndex(rawTokens, key);
    if (idx >= rawTokens.size())
    {
        return {};
    }

    // Skip the matched key token itself
    const size_t startAfter = idx + 1;
    if (startAfter >= rawTokens.size())
    {
        return {};
    }

    return std::vector(rawTokens.begin() + startAfter, rawTokens.end());
}
