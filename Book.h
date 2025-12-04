#pragma once
#include <string>

struct Book {
    std::string name;
    std::string author;
    std::string isbn;
    int stock;
    
    Book() : stock(0) {}
    Book(const std::string& n, const std::string& a, const std::string& i, int s) 
        : name(n), author(a), isbn(i), stock(s) {}
};