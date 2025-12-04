#include "Admin.h"

bool Admin::login(const std::string& username, const std::string& password) {
    return username == ADMIN_USERNAME && password == ADMIN_PASSWORD;
}
