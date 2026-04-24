#ifndef WEB_PERSISTENCE_STORAGE_HPP
#define WEB_PERSISTENCE_STORAGE_HPP

#include "persistence/IPersistenceStorage.hpp"

#include <string>
#include <unordered_map>

class WebPersistenceStorage : public IPersistenceStorage
{
public:
    explicit WebPersistenceStorage(const std::string& prefix = "game_");

    bool init() override;
    void deinit() override;

    bool write(const std::string& key, const std::string& data) override;
    std::optional<std::string> read(const std::string& key) const override;
    bool exists(const std::string& key) const override;
    bool remove(const std::string& key) override;
    bool backup(const std::string& key) override;
    std::optional<std::string> readBackup(const std::string& key) const override;
    void clear() override;
    void sync() override;

private:
    std::string getStorageKey(const std::string& key) const;
    std::string getBackupKey(const std::string& key) const;

    std::string _prefix;
};

#endif
