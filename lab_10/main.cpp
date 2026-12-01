#include <chrono>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>
#include <unordered_map>
#include <utility>

class CacheException : public std::runtime_error {
public:
    explicit CacheException(const std::string& message)
        : std::runtime_error{message} {}
};

class InvalidDataError : public CacheException {
public:
    explicit InvalidDataError(std::string key)
        : CacheException{"invalid data for key: " + key},
          key_{std::move(key)} {}

    const std::string& key() const noexcept { return key_; }

private:
    std::string key_;
};

class KeyNotFoundError : public CacheException {
public:
    explicit KeyNotFoundError(std::string key)
        : CacheException{"key not found: " + key},
          key_{std::move(key)} {}

    const std::string& key() const noexcept { return key_; }

private:
    std::string key_;
};

class CacheExpiredError : public CacheException {
public:
    using Clock = std::chrono::steady_clock;

    CacheExpiredError(std::string key, Clock::time_point expiredAt)
        : CacheException{"cache entry expired: " + key},
          key_{std::move(key)},
          expiredAt_{expiredAt} {}

    const std::string& key() const noexcept { return key_; }
    Clock::time_point expiredAt() const noexcept { return expiredAt_; }

private:
    std::string key_;
    Clock::time_point expiredAt_;
};



class MemoryCache {
public:
    using Clock = std::chrono::steady_clock;

    explicit MemoryCache(std::chrono::seconds ttl = std::chrono::seconds{60})
        : ttl_{ttl} {
        if (ttl_ <= std::chrono::seconds{0}) {
            throw std::invalid_argument{
                "MemoryCache: ttl must be positive"};
        }
    }

    void put(const std::string& key, const std::string& value) {
        if (value.empty()) {
            throw InvalidDataError{key};
        }
        entries_[key] = Entry{value, Clock::now()};
    }

    std::string get(const std::string& key) const {
        const auto it = entries_.find(key);
        if (it == entries_.end()) {
            throw KeyNotFoundError{key};
        }
        if (isExpired(it->second)) {
            throw CacheExpiredError{key, expirationTime(it->second)};
        }
        return it->second.value;
    }

    void remove(const std::string& key) {
        const auto it = entries_.find(key);
        if (it == entries_.end()) {
            throw KeyNotFoundError{key};
        }
        entries_.erase(it);
    }

    std::size_t purgeExpired() noexcept {
        std::size_t removed = 0;
        for (auto it = entries_.begin(); it != entries_.end(); ) {
            if (isExpired(it->second)) {
                it = entries_.erase(it);
                ++removed;
            } else {
                ++it;
            }
        }
        return removed;
    }

    std::size_t size() const noexcept { return entries_.size(); }

    std::size_t liveSize() const noexcept {
        std::size_t alive = 0;
        for (const auto& [key, entry] : entries_) {
            (void)key;
            if (!isExpired(entry)) {
                ++alive;
            }
        }
        return alive;
    }

private:
    struct Entry {
        std::string value;
        Clock::time_point addedAt;
    };

    Clock::time_point expirationTime(const Entry& e) const noexcept {
        return e.addedAt + ttl_;
    }

    bool isExpired(const Entry& e) const noexcept {
        return Clock::now() > expirationTime(e);
    }

    std::unordered_map<std::string, Entry> entries_;
    std::chrono::seconds ttl_;
};




int main() {
    MemoryCache cache{std::chrono::seconds{1}};

    std::cout << "=== 1. Нормальная работа ===\n";
    cache.put("user", "alice");
    cache.put("role", "admin");
    std::cout << "user = " << cache.get("user") << '\n';
    std::cout << "role = " << cache.get("role") << '\n';
    std::cout << "size = " << cache.size()
              << ", live = " << cache.liveSize() << "\n\n";

    std::cout << "=== 2. InvalidDataError (пустое значение) ===\n";
    try {
        cache.put("bad", "");
    } catch (const InvalidDataError& e) {
        std::cerr << "[InvalidDataError] key=" << e.key()
                  << " | what=" << e.what() << '\n';
    }

    std::cout << "\n=== 3. KeyNotFoundError (get) ===\n";
    try {
        cache.get("missing");
    } catch (const KeyNotFoundError& e) {
        std::cerr << "[KeyNotFoundError] key=" << e.key()
                  << " | what=" << e.what() << '\n';
    }

    std::cout << "\n=== 4. KeyNotFoundError (remove) ===\n";
    try {
        cache.remove("missing");
    } catch (const KeyNotFoundError& e) {
        std::cerr << "[KeyNotFoundError] key=" << e.key()
                  << " | what=" << e.what() << '\n';
    }

    std::cout << "\n=== 5. Ожидание истечения TTL ===\n";
    std::this_thread::sleep_for(std::chrono::milliseconds{1200});

    try {
        cache.get("user");
    } catch (const CacheExpiredError& e) {
        std::cerr << "[CacheExpiredError] key=" << e.key()
                  << " | what=" << e.what() << '\n';
        const auto now = MemoryCache::Clock::now();
        const auto delta = std::chrono::duration_cast<std::chrono::milliseconds>(
            now - e.expiredAt());
        std::cerr << "    expired " << delta.count() << " ms ago\n";
    }

    std::cout << "size (physical) = " << cache.size()
              << ", live = " << cache.liveSize() << '\n';

    std::cout << "\n=== 6. Периодическая очистка ===\n";
    const std::size_t removed = cache.purgeExpired();
    std::cout << "purged entries: " << removed
              << ", cache size: " << cache.size() << '\n';

    try {
        cache.get("user");
    } catch (const KeyNotFoundError& e) {
        std::cerr << "[KeyNotFoundError after purge] key=" << e.key()
                  << " | what=" << e.what() << '\n';
    }

    std::cout << "\n=== 7. Общий обработчик CacheException ===\n";
    try {
        cache.put("role", "admin");
        cache.remove("role");
        cache.remove("role");
    } catch (const CacheException& e) {
        std::cerr << "[CacheException] " << e.what() << '\n';
    }

    std::cout << "\n=== 8. Запасной std::exception и catch(...) ===\n";
    try {
        cache.put("x", "y");
        cache.put("x", "y");
        throw "Фатальная ошибка: комп взорвался!";
    } catch (const CacheException& e) {
        std::cerr << "[CacheException] " << e.what() << '\n';
    } catch (const std::exception& e) {
        std::cerr << "[std::exception] " << e.what() << '\n';
    } catch (...) {
        std::cerr << "[unknown] something else\n";
    }

    std::cout << "\nsize = " << cache.size()
              << ", live = " << cache.liveSize() << '\n';
}