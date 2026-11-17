#pragma once
#include <unordered_map>
#include <vector>
#include "IMediaRepository.h"

class InMemoryMediaRepository : public IMediaRepository {
private:
    std::vector<std::shared_ptr<IMedia>> items_;
    std::unordered_map<std::string, std::size_t> index_;
public:
    bool add(std::shared_ptr<IMedia> media) override {
        if (!media) return false;
        if (index_.find(media->getId()) != index_.end()) {
            return false;
        }
        items_.push_back(std::move(media));
        index_[items_.back()->getId()] = items_.size() - 1;
        return true;
    }

    bool remove(const std::string& id) override {
        auto it = index_.find(id);
        if (it == index_.end()) return false;
        items_[it->second] = nullptr;
        index_.erase(it);
        return true;
    }

    std::optional<std::shared_ptr<IMedia>> find(const std::string& id) const override {
        auto it = index_.find(id);
        if (it == index_.end()) return std::nullopt;
        return items_[it->second];
    }

    std::vector<std::shared_ptr<IMedia>> getAll() const override {
        std::vector<std::shared_ptr<IMedia>> result;
        result.reserve(items_.size());
        for (const auto& item : items_) {
            if (item) {
                result.push_back(item);
            }
        }
        return result;
    }
};