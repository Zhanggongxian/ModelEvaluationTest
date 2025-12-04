#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <vector>

struct Book {
    std::string name;
    std::string author;
    int stock;
    std::string isbn;
};

#endif // BOOK_H