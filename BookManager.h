#pragma once
#include <vector>
#include <string>
#include "Book.h"

class BookManager {
private:
    std::vector<Book> books;
    const std::string DATA_FILE = "books.dat";
    
    void loadFromFile();
    void saveToFile();
    int findBookIndex(const std::string& bookName);
    
public:
    BookManager();
    ~BookManager();
    
    void addBook(const std::string& name, const std::string& author, int stock);
    bool deleteBook(const std::string& bookName);
    bool updateBook(const std::string& bookName, const std::string& newAuthor, int newStock);
    Book* findBook(const std::string& bookName);
    void showAllBooks();
    void initializeDefaultBooks();
};
