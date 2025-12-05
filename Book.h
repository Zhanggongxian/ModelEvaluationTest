#pragma once
#include <string>

struct Book {
    std::string name;
    std::string author;
    std::string isbn;
    std::string category;
    int stock;
    int alertThreshold; // 库存预警阈值，默认值为5
    
    Book() : stock(0), alertThreshold(5) {}
    Book(const std::string& n, const std::string& a, const std::string& i, const std::string& c, int s) 
        : name(n), author(a), isbn(i), category(c), stock(s), alertThreshold(5) {}
    Book(const std::string& n, const std::string& a, const std::string& i, const std::string& c, int s, int threshold) 
        : name(n), author(a), isbn(i), category(c), stock(s), alertThreshold(threshold) {}
};