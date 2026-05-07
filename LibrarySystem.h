#ifndef LIBRARYSYSTEM_H
#define LIBRARYSYSTEM_H

#include <vector>
#include "Book.h"
#include "HashTable.h"
#include "BST.h"
#include "GenreGraph.h"

class LibrarySystem {
private:
    HashTable titleIndex;
    BST titleTree;
    GenreGraph genreGraph;
    std::vector<Book> allBooks;
    int nextId;

    void initDefaultGenreGraph();
    Book* findBookByTitleGlobal(const std::string &title);

public:
    LibrarySystem();

    void addBook();
    void removeBook();
    void searchByTitle();
    void searchByAuthorOrGenre();
    void displayAllSorted();
    void recommendByGenre();
    void saveToFile(const std::string &path);
    void loadFromFile(const std::string &path);
    void mainMenu();
};

#endif
