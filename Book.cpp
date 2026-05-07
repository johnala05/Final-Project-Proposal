#include "Book.h"

Book::Book() : id(-1), year(0), rating(0.0) {}

Book::Book(int id_, const std::string &t, const std::string &a,
           const std::string &g, int y, double r)
    : id(id_), title(t), author(a), genre(g), year(y), rating(r) {}

void Book::print() const {
    std::cout << "ID: " << id << "\n"
              << "Title: " << title << "\n"
              << "Author: " << author << "\n"
              << "Genre: " << genre << "\n"
              << "Year: " << year << "\n"
              << "Rating: " << rating << "\n";
}
