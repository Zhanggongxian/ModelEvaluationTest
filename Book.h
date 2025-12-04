#ifndef BOOK_H
#define BOOK_H

#include <string>

// 图书类
class Book {
public:
    std::string name;
    std::string author;
    int stock;
    int borrowedCount; // 已借阅数量

    Book(std::string n, std::string a, int s) : name(n), author(a), stock(s), borrowedCount(0) {}
};

#endif // BOOK_H
