#include "persistence/MemoryPersistenceStorage.hpp"

bool MemoryPersistenceStorage::init()
{
    return true;
}

void MemoryPersistenceStorage::deinit()
{
    clear();
}

bool MemoryPersistenceStorage::write(const std::string& key, const std::string& data)
{
    _data[key] = data;
    return true;
}

std::optional<std::string> MemoryPersistenceStorage::read(const std::string& key) const
{
    auto it = _data.find(key);
    if (it == _data.end())
        return std::nullopt;
    return it->second;
}

bool MemoryPersistenceStorage::exists(const std::string& key) const
{
    return _data.contains(key);
}

bool MemoryPersistenceStorage::remove(const std::string& key)
{
    _backups.erase(key);
    return _data.erase(key) > 0;
}

bool MemoryPersistenceStorage::backup(const std::string& key)
{
    auto it = _data.find(key);
    if (it == _data.end())
        return false;
    _backups[key] = it->second;
    return true;
}

std::optional<std::string> MemoryPersistenceStorage::readBackup(const std::string& key) const
{
    auto it = _backups.find(key);
    if (it == _backups.end())
        return std::nullopt;
    return it->second;
}

void MemoryPersistenceStorage::sync()
{
}

void MemoryPersistenceStorage::clear()
{
    _data.clear();
    _backups.clear();
}
