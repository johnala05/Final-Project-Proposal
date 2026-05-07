#include "LibrarySystem.h"
#include <iostream>
#include <limits>
#include <fstream>
#include <sstream>
#include <algorithm>

// ---------------- Private Helpers ----------------

void LibrarySystem::initDefaultGenreGraph() {
    genreGraph.addEdge("Fantasy", "Science Fiction");
    genreGraph.addEdge("Fantasy", "Adventure");
    genreGraph.addEdge("Mystery", "Thriller");
    genreGraph.addEdge("Romance", "Drama");
    genreGraph.addEdge("Non-Fiction", "Biography");
    genreGraph.addEdge("Non-Fiction", "History");
}

Book* LibrarySystem::findBookByTitleGlobal(const std::string &title) {
    for (auto &b : allBooks) {
        if (b.title == title) return &b;
    }
    return nullptr;
}

// ---------------- Constructor ----------------

LibrarySystem::LibrarySystem() : titleIndex(211), nextId(1) {
    initDefaultGenreGraph();
}

// ---------------- Public Methods ----------------

void LibrarySystem::addBook() {
    std::string title, author, genre;
    int year;
    double rating;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Enter title: ";
    std::getline(std::cin, title);
    std::cout << "Enter author: ";
    std::getline(std::cin, author);
    std::cout << "Enter genre: ";
    std::getline(std::cin, genre);
    std::cout << "Enter year: ";
    std::cin >> year;
    std::cout << "Enter rating (0-5): ";
    std::cin >> rating;

    Book b(nextId++, title, author, genre, year, rating);
    allBooks.push_back(b);
    titleIndex.insert(b);
    titleTree.insert(b);

    std::cout << "Book added.\n";
}

void LibrarySystem::removeBook() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string title;
    std::cout << "Enter title to remove: ";
    std::getline(std::cin, title);

    bool removedFromHash = titleIndex.remove(title);
    bool removedFromVector = false;

    for (auto it = allBooks.begin(); it != allBooks.end(); ++it) {
        if (it->title == title) {
            allBooks.erase(it);
            removedFromVector = true;
            break;
        }
    }

    if (removedFromHash && removedFromVector) {
        std::cout << "Book removed (BST not updated in this simple version).\n";
    } else {
        std::cout << "Book not found.\n";
    }
}

void LibrarySystem::searchByTitle() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string title;
    std::cout << "Enter title to search: ";
    std::getline(std::cin, title);

    Book* b = findBookByTitleGlobal(title);
    if (b) {
        std::cout << "Book found:\n";
        b->print();
    } else {
        std::cout << "Book not found.\n";
    }
}

void LibrarySystem::searchByAuthorOrGenre() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string query;
    std::cout << "Enter author or genre: ";
    std::getline(std::cin, query);

    bool found = false;
    for (const auto &b : allBooks) {
        if (b.author == query || b.genre == query) {
            std::cout << "------------------------\n";
            b.print();
            found = true;
        }
    }
    if (!found) {
        std::cout << "No books found for that author/genre.\n";
    }
}

void LibrarySystem::displayAllSorted() {
    std::cout << "Books in alphabetical order by title:\n";
    titleTree.inorderPrint();
}

void LibrarySystem::recommendByGenre() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string baseGenre;
    std::cout << "Enter a genre you like: ";
    std::getline(std::cin, baseGenre);

    auto related = genreGraph.getRelatedGenresBFS(baseGenre, 2);
    if (related.empty()) {
        std::cout << "No related genres known. Try another genre.\n";
        return;
    }

    std::cout << "Related genres: ";
    for (const auto &g : related) std::cout << g << " ";
    std::cout << "\nRecommended books:\n";

    bool found = false;
    for (const auto &b : allBooks) {
        if (b.genre == baseGenre ||
            std::find(related.begin(), related.end(), b.genre) != related.end()) {
            std::cout << "------------------------\n";
            b.print();
            found = true;
        }
    }
    if (!found) {
        std::cout << "No books found in related genres.\n";
    }
}

void LibrarySystem::saveToFile(const std::string &path) {
    std::ofstream out(path);
    if (!out) {
        std::cout << "Could not open file for writing.\n";
        return;
    }
    for (const auto &b : allBooks) {
        out << b.id << "|" << b.title << "|" << b.author << "|"
            << b.genre << "|" << b.year << "|" << b.rating << "\n";
    }
    std::cout << "Library saved.\n";
}

void LibrarySystem::loadFromFile(const std::string &path) {
    std::ifstream in(path);
    if (!in) {
        std::cout << "Could not open file for reading.\n";
        return;
    }
    allBooks.clear();
    std::string line;
    int maxId = 0;

    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> parts;

        while (std::getline(ss, token, '|')) {
            parts.push_back(token);
        }

        if (parts.size() != 6) continue;

        int id = std::stoi(parts[0]);
        std::string title = parts[1];
        std::string author = parts[2];
        std::string genre = parts[3];
        int year = std::stoi(parts[4]);
        double rating = std::stod(parts[5]);

        Book b(id, title, author, genre, year, rating);
        allBooks.push_back(b);
        titleIndex.insert(b);
        titleTree.insert(b);

        if (id > maxId) maxId = id;
    }

    nextId = maxId + 1;
    std::cout << "Library loaded.\n";
}

void LibrarySystem::mainMenu() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n===== Smart Library System =====\n";
        std::cout << "1. Add Book\n";
        std::cout << "2. Remove Book\n";
        std::cout << "3. Search by Title\n";
        std::cout << "4. Search by Author/Genre\n";
        std::cout << "5. Display All (Sorted by Title)\n";
        std::cout << "6. Recommend by Genre\n";
        std::cout << "7. Save to File\n";
        std::cout << "8. Load from File\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: removeBook(); break;
            case 3: searchByTitle(); break;
            case 4: searchByAuthorOrGenre(); break;
            case 5: displayAllSorted(); break;
            case 6: recommendByGenre(); break;
            case 7: {
                std::string path;
                std::cout << "Enter file path: ";
                std::cin >> path;
                saveToFile(path);
                break;
            }
            case 8: {
                std::string path;
                std::cout << "Enter file path: ";
                std::cin >> path;
                loadFromFile(path);
                break;
            }
            case 0:
                std::cout << "Goodbye.\n";
                break;
            default:
                std::cout << "Invalid choice.\n";
        }
    }
}
