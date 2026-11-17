#pragma once
#include <string>
#include <unordered_set>
#include "IMediaRepository.h"
#include "InMemoryUserManager.h"

class Library {
private:
    IMediaRepository& repo_;
    InMemoryUserManager& users_;
    
    std::unordered_set<std::string> borrowedIds_; 
public:
    Library(IMediaRepository& repo, InMemoryUserManager& users)
        : repo_(repo), users_(users) {}

    enum class BorrowResult {
        Success,
        UserNotFound,
        MediaNotFound,
        AlreadyBorrowed
    };

    BorrowResult borrowMedia(const std::string& userId, const std::string& mediaId) {
        if (!users_.exists(userId)) return BorrowResult::UserNotFound;

        if (!repo_.find(mediaId).has_value()) return BorrowResult::MediaNotFound;

        if (borrowedIds_.find(mediaId) != borrowedIds_.end()) {
            return BorrowResult::AlreadyBorrowed;
        }

        users_.find(userId)->addBorrowed(mediaId);
        borrowedIds_.insert(mediaId);
        return BorrowResult::Success;
    }
};