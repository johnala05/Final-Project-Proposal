#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>

class Book {
public:
    int id;
    std::string title;
    std::string author;
    std::string genre;
    int year;
    double rating;

    Book();
    Book(int id_, const std::string &t, const std::string &a,
         const std::string &g, int y, double r);

    void print() const;
};

#endif
