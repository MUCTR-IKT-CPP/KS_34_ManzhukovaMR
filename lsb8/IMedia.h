#pragma once
#include <string>

class IMedia {
public:
    virtual ~IMedia() = default;
    virtual const std::string& getId() const = 0;
    virtual const std::string& getTitle() const = 0;
    virtual std::string getType() const = 0;
};