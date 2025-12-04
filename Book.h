#ifndef BOOK_H
#define BOOK_H

#include <string>

// 图书类
class Book {
public:
    std::string name;
    std::string author;
    std::string isbn; // ISBN编号，6位纯数字
    int stock;
    int borrowedCount; // 已借阅数量

    Book(std::string n, std::string a, std::string i, int s) : name(n), author(a), isbn(i), stock(s), borrowedCount(0) {}
};

#endif // BOOK_H
