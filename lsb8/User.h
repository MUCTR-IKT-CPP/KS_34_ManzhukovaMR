#pragma once
#include <string>
#include <vector>

class User {
private:
    std::string id_;
    std::string name_;
    std::vector<std::string> borrowed_;
public:
    User(std::string id, std::string name)
        : id_(std::move(id)), name_(std::move(name)) {}

    const std::string& getId() const { return id_; }
    const std::string& getName() const { return name_; }

    const std::vector<std::string>& getBorrowedMediaIds() const { return borrowed_; }

    void addBorrowed(const std::string& mediaId) {
        borrowed_.push_back(mediaId);
    }

    bool hasBorrowed(const std::string& mediaId) const {

        for (const auto& id : borrowed_) {
            if (id == mediaId) return true;
        }
        return false;
    }
};