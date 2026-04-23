#include "LocalizationManager.hpp"

#include "Log.hpp"
#include <fstream>
#include <nlohmann/json.hpp>
#include <regex>
#include <sstream>

LocalizationManager& LocalizationManager::instance()
{
    static LocalizationManager instance;
    return instance;
}

LocalizationManager::LocalizationManager()
    : _pluralRule(PluralRules::getEnglishCategory)
{
}

bool LocalizationManager::loadFromFile(const std::string& filePath)
{
    std::ifstream file(filePath);
    if (!file.is_open())
    {
        LOG_ERROR("Failed to open localization file: %s", filePath.c_str());
        return false;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    return loadFromString(buffer.str());
}

bool LocalizationManager::loadFromString(const std::string& jsonContent)
{
    try
    {
        nlohmann::json json = nlohmann::json::parse(jsonContent);

        for (auto& [key, value] : json.items())
        {
            if (value.is_string())
                _translations[key] = value.get<std::string>();
            else if (value.is_object())
            {
                PluralEntry entry;
                for (auto& [pluralKey, pluralValue] : value.items())
                {
                    if (pluralValue.is_string())
                        entry.forms[pluralKey] = pluralValue.get<std::string>();
                }
                _translations[key] = entry;
            }
        }

        return true;
    }
    catch (const nlohmann::json::exception& e)
    {
        LOG_ERROR("Failed to parse localization JSON: %s", e.what());
        return false;
    }
}

void LocalizationManager::setLocale(const std::string& locale)
{
    _locale = locale;
    _pluralRule = PluralRules::getRuleForLocale(locale);
}

bool LocalizationManager::setLocaleWithFile(const std::string& locale, const std::string& filePath)
{
    clear();
    if (!loadFromFile(filePath))
        return false;
    setLocale(locale);
    return true;
}

void LocalizationManager::setPluralRule(PluralRuleFunction rule)
{
    _pluralRule = std::move(rule);
}

std::string LocalizationManager::get(const std::string& key) const
{
    auto it = _translations.find(key);
    if (it == _translations.end())
        return key;

    if (std::holds_alternative<std::string>(it->second))
        return std::get<std::string>(it->second);

    return key;
}

std::string LocalizationManager::get(const std::string& key, const std::unordered_map<std::string, std::string>& params) const
{
    return substitute(get(key), params);
}

std::string LocalizationManager::getPlural(const std::string& key, int count) const
{
    auto it = _translations.find(key);
    if (it == _translations.end())
        return key;

    if (std::holds_alternative<PluralEntry>(it->second))
    {
        const PluralEntry& entry = std::get<PluralEntry>(it->second);
        PluralCategory category = _pluralRule(count);
        std::string categoryStr = PluralRules::categoryToString(category);

        auto formIt = entry.forms.find(categoryStr);
        if (formIt != entry.forms.end())
            return formIt->second;

        auto otherIt = entry.forms.find("other");
        if (otherIt != entry.forms.end())
            return otherIt->second;
    }
    else if (std::holds_alternative<std::string>(it->second))
        return std::get<std::string>(it->second);

    return key;
}

std::string LocalizationManager::getPlural(const std::string& key, int count, const std::unordered_map<std::string, std::string>& params) const
{
    std::unordered_map<std::string, std::string> allParams = params;
    allParams["count"] = std::to_string(count);
    return substitute(getPlural(key, count), allParams);
}

bool LocalizationManager::hasKey(const std::string& key) const
{
    return _translations.find(key) != _translations.end();
}

void LocalizationManager::clear()
{
    _translations.clear();
}

std::string LocalizationManager::substitute(const std::string& text, const std::unordered_map<std::string, std::string>& params) const
{
    std::string result = text;

    for (const auto& [paramKey, paramValue] : params)
    {
        std::string placeholder = "{" + paramKey + "}";
        size_t pos = 0;
        while ((pos = result.find(placeholder, pos)) != std::string::npos)
        {
            result.replace(pos, placeholder.length(), paramValue);
            pos += paramValue.length();
        }
    }

    return result;
}
