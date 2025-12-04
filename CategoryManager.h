#pragma once
#include <vector>
#include <string>
#include "json.hpp"

using json = nlohmann::json;

class CategoryManager {
private:
    std::vector<std::string> categories;
    const std::string DATA_FILE = "categories.json";
    
    void loadFromFile();
    int findCategoryIndex(const std::string& categoryName);
    
public:
    CategoryManager();
    ~CategoryManager();
    
    void addCategory(const std::string& categoryName);
    bool updateCategory(const std::string& oldName, const std::string& newName);
    bool categoryExists(const std::string& categoryName);
    std::vector<std::string> getAllCategories();
    void showAllCategories();
    void saveToFile();
    void initializeDefaultCategories();
};
