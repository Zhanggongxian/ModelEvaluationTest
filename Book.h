#pragma once
#include <string>

struct Book {
    std::string name;
    std::string author;
    int stock;
    
    Book() : stock(0) {}
    Book(const std::string& n, const std::string& a, int s) 
        : name(n), author(a), stock(s) {}
};
