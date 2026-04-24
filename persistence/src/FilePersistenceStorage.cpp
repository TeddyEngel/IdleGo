#include "persistence/FilePersistenceStorage.hpp"

#include "Log.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>

constexpr size_t kFileSizeWarningThreshold10MB = 10 * 1024 * 1024;

FilePersistenceStorage::FilePersistenceStorage(const std::string& directory)
    : _directory(directory)
{
}

bool FilePersistenceStorage::init()
{
    try
    {
        std::filesystem::create_directories(_directory);
        return true;
    }
    catch (const std::exception& e)
    {
        LOG_ERROR("Failed to create persistence directory: %s", e.what());
        return false;
    }
}

void FilePersistenceStorage::deinit()
{
}

bool FilePersistenceStorage::write(const std::string& key, const std::string& data)
{
    try
    {
        size_t dataSize = data.size();
        if (dataSize >= kFileSizeWarningThreshold10MB)
            LOG_WARN("Save data is large: %zu bytes (warning at 10MB)", dataSize);
        else
            LOG_INFO("Save data size: %zu bytes", dataSize);

        std::string tempPath = getTempPath(key);
        std::string filePath = getFilePath(key);

        {
            std::ofstream file(tempPath);
            if (!file.is_open())
            {
                LOG_ERROR("Failed to open temp file for writing: %s", tempPath.c_str());
                return false;
            }
            file << data;
        }

        std::filesystem::rename(tempPath, filePath);
        return true;
    }
    catch (const std::exception& e)
    {
        LOG_ERROR("Failed to write persistence data: %s", e.what());
        return false;
    }
}

std::optional<std::string> FilePersistenceStorage::read(const std::string& key) const
{
    try
    {
        std::string filePath = getFilePath(key);

        std::ifstream file(filePath);
        if (!file.is_open())
            return std::nullopt;

        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }
    catch (const std::exception& e)
    {
        LOG_ERROR("Failed to read persistence data: %s", e.what());
        return std::nullopt;
    }
}

bool FilePersistenceStorage::exists(const std::string& key) const
{
    return std::filesystem::exists(getFilePath(key));
}

bool FilePersistenceStorage::remove(const std::string& key)
{
    try
    {
        std::string filePath = getFilePath(key);
        std::string backupPath = getBackupPath(key);

        bool removed = std::filesystem::remove(filePath);
        std::filesystem::remove(backupPath);

        return removed;
    }
    catch (const std::exception& e)
    {
        LOG_ERROR("Failed to remove persistence data: %s", e.what());
        return false;
    }
}

bool FilePersistenceStorage::backup(const std::string& key)
{
    try
    {
        std::string filePath = getFilePath(key);
        std::string backupPath = getBackupPath(key);

        if (!std::filesystem::exists(filePath))
            return false;

        std::filesystem::copy_file(
            filePath,
            backupPath,
            std::filesystem::copy_options::overwrite_existing
        );
        return true;
    }
    catch (const std::exception& e)
    {
        LOG_ERROR("Failed to backup persistence data: %s", e.what());
        return false;
    }
}

std::optional<std::string> FilePersistenceStorage::readBackup(const std::string& key) const
{
    try
    {
        std::string backupPath = getBackupPath(key);

        std::ifstream file(backupPath);
        if (!file.is_open())
            return std::nullopt;

        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }
    catch (const std::exception& e)
    {
        LOG_ERROR("Failed to read backup persistence data: %s", e.what());
        return std::nullopt;
    }
}

void FilePersistenceStorage::clear()
{
    try
    {
        for (const auto& entry : std::filesystem::directory_iterator(_directory))
        {
            if (entry.is_regular_file())
            {
                std::string filename = entry.path().filename().string();
                if (filename.ends_with(".json") || filename.ends_with(".json.backup") || filename.ends_with(".json.tmp"))
                    std::filesystem::remove(entry.path());
            }
        }
    }
    catch (const std::exception& e)
    {
        LOG_ERROR("Failed to clear persistence directory: %s", e.what());
    }
}

void FilePersistenceStorage::sync()
{
}

std::string FilePersistenceStorage::getFilePath(const std::string& key) const
{
    return _directory + "/" + key + ".json";
}

std::string FilePersistenceStorage::getBackupPath(const std::string& key) const
{
    return _directory + "/" + key + ".json.backup";
}

std::string FilePersistenceStorage::getTempPath(const std::string& key) const
{
    return _directory + "/" + key + ".json.tmp";
}
