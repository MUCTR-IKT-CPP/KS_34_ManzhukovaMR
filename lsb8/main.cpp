#include <iostream>
#include "InMemoryMediaRepository.h"
#include "InMemoryUserManager.h"
#include "Library.h"
#include "Book.h"
#include "Audio.h"

void printResult(Library::BorrowResult r) {
    switch (r) {
    case Library::BorrowResult::Success:
        std::cout << "Success\n";
        break;
    case Library::BorrowResult::UserNotFound:
        std::cout << "UserNotFound\n";
        break;
    case Library::BorrowResult::MediaNotFound:
        std::cout << "MediaNotFound\n";
        break;
    case Library::BorrowResult::AlreadyBorrowed:
        std::cout << "AlreadyBorrowed\n";
        break;
    }
}

void printAllMedia(const InMemoryMediaRepository& repo) {
    auto all = repo.getAll();
    std::cout << "  Total media: " << all.size() << "\n";
    for (const auto& m : all) {
        std::cout << "    - [" << m->getId() << "] " << m->getTitle()
        << " (" << m->getType() << ")\n";
    }
}

int main() {
    InMemoryMediaRepository repo;
    InMemoryUserManager users;

    std::cout << "1)Adding media\n";
    repo.add(std::make_shared<Book>("b1", "C++ Primer", "Lippman"));
    repo.add(std::make_shared<Book>("b2", "Effective C++", "Meyers"));
    repo.add(std::make_shared<Audio>("a1", "Lecture 8", 3600));
    printAllMedia(repo);

    std::cout << "\n2)Trying to add duplicate b1\n";
    bool dup = repo.add(std::make_shared<Book>("b1", "Duplicate", "X"));
    std::cout << "  Duplicate b1 added? " << std::boolalpha << dup << '\n';

    std::cout << "\n3)Finding media by id 'a1'\n";
    if (auto m = repo.find("a1")) {
        std::cout << "  Found: " << (*m)->getTitle()
        << " [" << (*m)->getType() << "]\n";
    } else {
        std::cout << "  Not found\n";
    }

    std::cout << "\n4)Finding media by id 'z9'\n";
    if (auto m = repo.find("z9")) {
        std::cout << "  Found: " << (*m)->getTitle() << '\n';
    } else {
        std::cout << "  Not found\n";
    }

    std::cout << "\n5)Removing media 'b2'\n";
    repo.remove("b2");
    std::cout << "  getAll() count after remove: " << repo.getAll().size() << '\n';
    printAllMedia(repo);

    std::cout << "\n========== ADVANCED STAGE ==========\n\n";

    std::cout << "1)Adding users\n";
    users.add(User("u1", "Alice"));
    users.add(User("u2", "Bob"));
    std::cout << "  Users u1 (Alice) and u2 (Bob) added.\n";

    Library lib(repo, users);

    std::cout << "\n2)Borrowing scenarios\n";
    std::cout << "u1 borrows b1: "; printResult(lib.borrowMedia("u1", "b1"));
    std::cout << "u2 borrows b1: "; printResult(lib.borrowMedia("u2", "b1")); // AlreadyBorrowed
    std::cout << "u3 borrows a1: "; printResult(lib.borrowMedia("u3", "a1")); // UserNotFound
    std::cout << "u1 borrows z9: "; printResult(lib.borrowMedia("u1", "z9")); // MediaNotFound
    std::cout << "u2 borrows a1: "; printResult(lib.borrowMedia("u2", "a1")); // Success


    std::cout << "\n3)Current borrowings\n";
    if (auto u1 = users.find("u1")) {
        std::cout << "  Alice (u1) borrowed: ";
        for (const auto& id : u1->getBorrowedMediaIds()) {
            std::cout << id << " ";
        }
        std::cout << '\n';
    }
    if (auto u2 = users.find("u2")) {
        std::cout << "  Bob (u2) borrowed: ";
        for (const auto& id : u2->getBorrowedMediaIds()) {
            std::cout << id << " ";
        }
        std::cout << '\n';
    }

    return 0;
}