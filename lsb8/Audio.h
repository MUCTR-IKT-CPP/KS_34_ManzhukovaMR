#pragma once
#include "IMedia.h"

class Audio : public IMedia {
private:
    std::string id_;
    std::string title_;
    int duration_;
public:
    Audio(std::string id, std::string title, int durationSeconds)
        : id_(std::move(id)), title_(std::move(title)), duration_(durationSeconds) {}

    const std::string& getId() const override { return id_; }
    const std::string& getTitle() const override { return title_; }
    std::string getType() const override { return "Audio"; }

    int getDurationSeconds() const { return duration_; }

};