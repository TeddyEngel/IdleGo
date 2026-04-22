#ifndef INFO_POPUP_DATA_HPP
#define INFO_POPUP_DATA_HPP

#include <string>
#include <vector>

struct InfoPopupAttribute
{
    std::string label;
    std::string value;
};

struct InfoPopupProduction
{
    std::string description;
    bool isLocked = false;
    std::string lockReason;
};

struct InfoPopupBonus
{
    std::string description;
};

struct InfoPopupData
{
    std::string title;
    std::string description;
    std::string imagePath;
    std::vector<InfoPopupAttribute> attributes;
    std::vector<InfoPopupProduction> productions;
    std::string productionHeader = "Production:";
    std::vector<InfoPopupBonus> bonuses;
    int spawnX = 0;
    int spawnY = 0;
};

#endif
