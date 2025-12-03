#pragma once
#include <string>

class Admin {
private:
    const std::string ADMIN_USERNAME = "admin";
    const std::string ADMIN_PASSWORD = "admin";
    
public:
    bool login(const std::string& username, const std::string& password);
};
