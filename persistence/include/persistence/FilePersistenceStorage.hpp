#ifndef FILE_PERSISTENCE_STORAGE_HPP
#define FILE_PERSISTENCE_STORAGE_HPP

#include "persistence/IPersistenceStorage.hpp"

#include <string>

class FilePersistenceStorage : public IPersistenceStorage
{
public:
    explicit FilePersistenceStorage(const std::string& directory);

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
    std::string getFilePath(const std::string& key) const;
    std::string getBackupPath(const std::string& key) const;
    std::string getTempPath(const std::string& key) const;

    std::string _directory;
};

#endif
