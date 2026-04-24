#include "persistence/WebPersistenceStorage.hpp"

#include "Log.hpp"

constexpr size_t kWebStorageWarningThreshold4MB = 4 * 1024 * 1024;
constexpr size_t kWebStorageErrorThreshold5MB = 5 * 1024 * 1024;

#ifdef __EMSCRIPTEN__
#include <emscripten.h>

EM_JS(void, js_localStorage_setItem, (const char* key, const char* value), {
    var k = UTF8ToString(key);
    var v = UTF8ToString(value);
    try {
        localStorage.setItem(k, v);
    } catch (e) {
        console.error("[Persistence] setItem failed:", e);
    }
});

EM_JS(char*, js_localStorage_getItem, (const char* key), {
    var k = UTF8ToString(key);
    var value = localStorage.getItem(k);
    if (value === null) return 0;
    var lengthBytes = lengthBytesUTF8(value) + 1;
    var stringOnWasmHeap = _malloc(lengthBytes);
    stringToUTF8(value, stringOnWasmHeap, lengthBytes);
    return stringOnWasmHeap;
});

EM_JS(void, js_localStorage_removeItem, (const char* key), {
    var k = UTF8ToString(key);
    localStorage.removeItem(k);
});

EM_JS(int, js_localStorage_hasItem, (const char* key), {
    var k = UTF8ToString(key);
    var exists = localStorage.getItem(k) !== null;
    return exists ? 1 : 0;
});

EM_JS(void, js_localStorage_clearWithPrefix, (const char* prefix), {
    var p = UTF8ToString(prefix);
    var keysToRemove = [];
    for (var i = 0; i < localStorage.length; i++) {
        var key = localStorage.key(i);
        if (key && key.startsWith(p)) {
            keysToRemove.push(key);
        }
    }
    for (var j = 0; j < keysToRemove.length; j++) {
        localStorage.removeItem(keysToRemove[j]);
    }
});
#endif

WebPersistenceStorage::WebPersistenceStorage(const std::string& prefix)
    : _prefix(prefix)
{
}

bool WebPersistenceStorage::init()
{
    return true;
}

void WebPersistenceStorage::deinit()
{
}

bool WebPersistenceStorage::write(const std::string& key, const std::string& data)
{
#ifdef __EMSCRIPTEN__
    size_t dataSize = data.size();
    if (dataSize >= kWebStorageErrorThreshold5MB)
        LOG_ERROR("Save data exceeds localStorage limit: %zu bytes (max ~5MB)", dataSize);
    else if (dataSize >= kWebStorageWarningThreshold4MB)
        LOG_WARN("Save data approaching localStorage limit: %zu bytes (warning at 4MB)", dataSize);
    else
        LOG_INFO("Save data size: %zu bytes", dataSize);

    std::string storageKey = getStorageKey(key);
    js_localStorage_setItem(storageKey.c_str(), data.c_str());
    return true;
#else
    (void)key;
    (void)data;
    return false;
#endif
}

std::optional<std::string> WebPersistenceStorage::read(const std::string& key) const
{
#ifdef __EMSCRIPTEN__
    std::string storageKey = getStorageKey(key);
    char* result = js_localStorage_getItem(storageKey.c_str());
    if (result == nullptr)
        return std::nullopt;
    std::string value(result);
    free(result);
    return value;
#else
    (void)key;
    return std::nullopt;
#endif
}

bool WebPersistenceStorage::exists(const std::string& key) const
{
#ifdef __EMSCRIPTEN__
    std::string storageKey = getStorageKey(key);
    return js_localStorage_hasItem(storageKey.c_str()) != 0;
#else
    (void)key;
    return false;
#endif
}

bool WebPersistenceStorage::remove(const std::string& key)
{
#ifdef __EMSCRIPTEN__
    std::string storageKey = getStorageKey(key);
    std::string backupKey = getBackupKey(key);
    js_localStorage_removeItem(storageKey.c_str());
    js_localStorage_removeItem(backupKey.c_str());
    return true;
#else
    (void)key;
    return false;
#endif
}

bool WebPersistenceStorage::backup(const std::string& key)
{
#ifdef __EMSCRIPTEN__
    auto data = read(key);
    if (!data.has_value())
        return false;
    std::string backupKey = getBackupKey(key);
    js_localStorage_setItem(backupKey.c_str(), data.value().c_str());
    return true;
#else
    (void)key;
    return false;
#endif
}

std::optional<std::string> WebPersistenceStorage::readBackup(const std::string& key) const
{
#ifdef __EMSCRIPTEN__
    std::string backupKey = getBackupKey(key);
    char* result = js_localStorage_getItem(backupKey.c_str());
    if (result == nullptr)
        return std::nullopt;
    std::string value(result);
    free(result);
    return value;
#else
    (void)key;
    return std::nullopt;
#endif
}

void WebPersistenceStorage::clear()
{
#ifdef __EMSCRIPTEN__
    js_localStorage_clearWithPrefix(_prefix.c_str());
#endif
}

void WebPersistenceStorage::sync()
{
}

std::string WebPersistenceStorage::getStorageKey(const std::string& key) const
{
    return _prefix + key;
}

std::string WebPersistenceStorage::getBackupKey(const std::string& key) const
{
    return _prefix + key + "_backup";
}
