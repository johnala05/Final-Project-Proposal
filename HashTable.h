#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <vector>
#include <list>
#include <string>
#include "Book.h"

class HashTable {
private:
    std::vector<std::list<Book>> table;
    size_t capacity;

    size_t hashTitle(const std::string &title) const;

public:
    HashTable(size_t cap = 101);

    void insert(const Book &b);
    Book* find(const std::string &title);
    bool remove(const std::string &title);
};

#endif
