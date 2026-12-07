#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include <variant>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <regex>

#include "StringUtils.h"

#define CONCAT_HIDDEN(a, b) a ## b
#define CONCAT(a, b) CONCAT_HIDDEN(a, b)

#define REGISTER_PARAM_AD(key, aliases, description) static bool CONCAT(_reg_, key) = AppParam::registerParam(#key, aliases, description);
#define REGISTER_PARAM_A(key, aliases) static bool CONCAT(_reg_, key) = AppParam::registerParam(#key, aliases);
#define REGISTER_PARAM(key) static bool CONCAT(_reg_, key) = AppParam::registerParam(#key);
#define REGISTER_PARAM_VALUE(key, value) static bool CONCAT(_reg_, key) = AppParam::registerParam(#key, {}, "", value);
#define REGISTER_PARAM_AV(key, aliases, value) static bool CONCAT(_reg_, key) = AppParam::registerParam(#key, aliases, "", value);
#define REGISTER_PARAM_ADV(key, aliases, description, value) static bool CONCAT(_reg_, key) = AppParam::registerParam(#key, aliases, description, value);

struct ParamMeta {
    std::string key;                  // e.g. "define"
    std::vector<std::string> aliases;  // e.g. {"-D"}
    std::string value;               // Holds the latest value set
    std::vector<std::string> values; // Accumulates ALL values (e.g. for multiple -D flags)
    std::string description;
    bool isSet = false;
    bool takesValue = false;
};

class AppParam {
    static size_t findSplitIndex(const std::vector<std::string>& tokens, const std::string& key)
    {
        if (key.empty())
        {
            // First non-flag positional token (e.g. the wasm_file path)
            for (size_t i = 0; i < tokens.size(); ++i)
            {
                if (!tokens[i].empty() && tokens[i][0] != L'-')
                {
                    return i;
                }
            }
            return tokens.size();
        }

        const std::string shortFlag = "-" + key;
        const std::string longFlag  = "--" + key;

        // Also check registered aliases if available
        std::vector candidates = { shortFlag, longFlag, key };
        auto itMeta = params.find(key);
        if (itMeta != params.end())
        {
            for (const auto& alias : itMeta->second.aliases)
            {
                candidates.push_back(alias);
            }
        }

        for (size_t i = 0; i < tokens.size(); ++i)
        {
            const std::string& tok = tokens[i];
            for (const auto& cand : candidates)
            {
                if (tok == cand || tok.rfind(cand + "=", 0) == 0 ||
                    (cand.size() > 1 && tok.rfind(cand, 0) == 0))
                {
                    return i;
                }
            }
        }
        return tokens.size();
    }
public:
    static void initialize(int argc, char** argv);
    static bool registerParam(const std::string& key, const std::vector<std::string>& aliases = {}, std::string description = "", bool takesValue = false);

    // Returns the latest value
    static std::string get(const std::string& key);

    // Returns ALL values registered for this parameter
    static std::vector<std::string> getValues(const std::string& key);

    // Helper specifically for -D flags: turns ["FOO", "BAR=10"] into {L"FOO": L"1", L"BAR": L"10"}
    static std::unordered_map<std::string, std::string> getDefinitions(const std::string& key);

    static const std::unordered_map<std::string, ParamMeta>& getAll();
    template<typename T>
    static T getValue(const std::string& key) {
        auto it = params.find(key);
        if (it == params.end() || it->second.values.empty()) return T();

        std::stringstream ss(it->second.values.back());
        T result;
        ss >> std::boolalpha >> result;
        if (ss.fail()) return T();
        return result;
    }

    static bool has(const std::string& key);
    static std::vector<std::string> getArray(const std::string& key);
    static std::vector<std::string> getArgumentsBeforeKey(const std::string& key);
    static std::vector<std::string> getArgumentsAfterKey(const std::string& key);

private:
    static inline std::unordered_map<std::string, ParamMeta> params;
    static inline std::unordered_map<std::string, std::string> aliasMap;
    static inline std::vector<std::string> rawTokens;
};