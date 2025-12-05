#ifndef BOOK_H
#define BOOK_H

#include <string>

// 图书类
class Book {
public:
    std::string name;
    std::string author;
    std::string isbn; // ISBN编号，6位纯数字
    std::string category; // 图书分类
    int stock;
    int borrowedCount; // 已借阅数量
    int alertThreshold; // 库存预警阈值，默认值为5

    Book(std::string n, std::string a, std::string i, int s) : name(n), author(a), isbn(i), stock(s), borrowedCount(0), category("未分类"), alertThreshold(5) {}
    Book(std::string n, std::string a, std::string i, int s, std::string c) : name(n), author(a), isbn(i), stock(s), borrowedCount(0), category(c), alertThreshold(5) {}
    Book(std::string n, std::string a, std::string i, int s, std::string c, int t) : name(n), author(a), isbn(i), stock(s), borrowedCount(0), category(c), alertThreshold(t) {}
};

#endif // BOOK_H
