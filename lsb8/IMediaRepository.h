#pragma once
#include <memory>
#include <optional>
#include <vector>
#include "IMedia.h"

class IMediaRepository {
public:
    virtual ~IMediaRepository() = default;
    virtual bool add(std::shared_ptr<IMedia> media) = 0;
    virtual bool remove(const std::string& id) = 0;
    virtual std::optional<std::shared_ptr<IMedia>> find(const std::string& id) const = 0;
    virtual std::vector<std::shared_ptr<IMedia>> getAll() const = 0;
};