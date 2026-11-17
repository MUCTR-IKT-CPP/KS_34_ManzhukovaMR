#pragma once
#include <unordered_map>
#include "User.h"

class InMemoryUserManager {
private:
    std::unordered_map<std::string, User> users_;
public:
    bool add(User user) {
        if (users_.find(user.getId()) != users_.end()) return false;
        
        const auto id = user.getId();
        users_.emplace(id, std::move(user));
        return true;
    }

    bool exists(const std::string& id) const { 
        return users_.find(id) != users_.end(); 
    }

    User* find(const std::string& id) {
        auto it = users_.find(id);
        return it == users_.end() ? nullptr : &it->second;
    }

    const User* find(const std::string& id) const {
        auto it = users_.find(id);
        return it == users_.end() ? nullptr : &it->second;
    }
};