#ifndef I_PERSISTENCE_STORAGE_HPP
#define I_PERSISTENCE_STORAGE_HPP

#include <optional>
#include <string>

class IPersistenceStorage
{
public:
    virtual ~IPersistenceStorage() = default;

    virtual bool init() = 0;
    virtual void deinit() = 0;

    virtual bool write(const std::string& key, const std::string& data) = 0;
    virtual std::optional<std::string> read(const std::string& key) const = 0;
    virtual bool exists(const std::string& key) const = 0;
    virtual bool remove(const std::string& key) = 0;

    virtual bool backup(const std::string& key) = 0;
    virtual std::optional<std::string> readBackup(const std::string& key) const = 0;

    virtual void clear() = 0;

    virtual void sync() = 0;
};

#endif
