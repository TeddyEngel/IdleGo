#ifndef MEMORY_PERSISTENCE_STORAGE_HPP
#define MEMORY_PERSISTENCE_STORAGE_HPP

#include "persistence/IPersistenceStorage.hpp"

#include <string>
#include <unordered_map>

class MemoryPersistenceStorage : public IPersistenceStorage
{
public:
    MemoryPersistenceStorage() = default;

    bool init() override;
    void deinit() override;

    bool write(const std::string& key, const std::string& data) override;
    std::optional<std::string> read(const std::string& key) const override;
    bool exists(const std::string& key) const override;
    bool remove(const std::string& key) override;

    bool backup(const std::string& key) override;
    std::optional<std::string> readBackup(const std::string& key) const override;

    void sync() override;

    void clear() override;

private:
    std::unordered_map<std::string, std::string> _data;
    std::unordered_map<std::string, std::string> _backups;
};

#endif
