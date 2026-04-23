#ifndef LOCALIZATION_MANAGER_HPP
#define LOCALIZATION_MANAGER_HPP

#include "PluralRules.hpp"

#include <functional>
#include <string>
#include <unordered_map>
#include <variant>

class LocalizationManager
{
public:
    using PluralRuleFunction = std::function<PluralCategory(int)>;

    static LocalizationManager& instance();

    bool loadFromFile(const std::string& filePath);
    bool loadFromString(const std::string& jsonContent);

    void setLocale(const std::string& locale);
    bool setLocaleWithFile(const std::string& locale, const std::string& filePath);
    const std::string& getLocale() const { return _locale; }

    void setPluralRule(PluralRuleFunction rule);

    std::string get(const std::string& key) const;
    std::string get(const std::string& key, const std::unordered_map<std::string, std::string>& params) const;
    std::string getPlural(const std::string& key, int count) const;
    std::string getPlural(const std::string& key, int count, const std::unordered_map<std::string, std::string>& params) const;

    bool hasKey(const std::string& key) const;

    void clear();

private:
    LocalizationManager();
    ~LocalizationManager() = default;

    LocalizationManager(const LocalizationManager&) = delete;
    LocalizationManager& operator=(const LocalizationManager&) = delete;

    std::string substitute(const std::string& text, const std::unordered_map<std::string, std::string>& params) const;

    struct PluralEntry
    {
        std::unordered_map<std::string, std::string> forms;
    };

    using TranslationValue = std::variant<std::string, PluralEntry>;

    std::unordered_map<std::string, TranslationValue> _translations;
    std::string _locale = "en";
    PluralRuleFunction _pluralRule;
};

#endif
