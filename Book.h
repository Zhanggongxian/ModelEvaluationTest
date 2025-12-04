#pragma once
#include <string>

struct Book {
    std::string name;
    std::string author;
    std::string isbn;
    std::string category;
    int stock;
    
    Book() : stock(0) {}
    Book(const std::string& n, const std::string& a, const std::string& i, const std::string& c, int s) 
        : name(n), author(a), isbn(i), category(c), stock(s) {}
};