#pragma once
#include "IMedia.h"

class Book : public IMedia {
private:
    std::string id_;
    std::string title_;
    std::string author_;
public:
    Book(std::string id, std::string title, std::string author)
        : id_(std::move(id)), title_(std::move(title)), author_(std::move(author)) {}

    const std::string& getId() const override { return id_; }
    const std::string& getTitle() const override { return title_; }
    std::string getType() const override { return "Book"; }

    const std::string& getAuthor() const { return author_; }
};