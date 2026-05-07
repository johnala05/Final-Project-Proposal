#include "HashTable.h"
#include <functional>

HashTable::HashTable(size_t cap) : capacity(cap) {
    table.resize(capacity);
}

size_t HashTable::hashTitle(const std::string &title) const {
    std::hash<std::string> h;
    return h(title) % capacity;
}

void HashTable::insert(const Book &b) {
    size_t idx = hashTitle(b.title);
    for (auto &bk : table[idx]) {
        if (bk.title == b.title) {
            bk = b;
            return;
        }
    }
    table[idx].push_back(b);
}

Book* HashTable::find(const std::string &title) {
    size_t idx = hashTitle(title);
    for (auto &bk : table[idx]) {
        if (bk.title == title) return &bk;
    }
    return nullptr;
}

bool HashTable::remove(const std::string &title) {
    size_t idx = hashTitle(title);
    for (auto it = table[idx].begin(); it != table[idx].end(); ++it) {
        if (it->title == title) {
            table[idx].erase(it);
            return true;
        }
    }
    return false;
}
