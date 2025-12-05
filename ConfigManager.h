#pragma once
#include <string>
#include "json.hpp"

using json = nlohmann::json;

class ConfigManager {
private:
    const std::string CONFIG_FILE = "config.json";
    int defaultBorrowDays; // 默认借阅天数
    
    // 从文件加载配置
    void loadFromFile();
    
public:
    ConfigManager();
    
    // 获取默认借阅天数
    int getDefaultBorrowDays() const;
    
    // 设置默认借阅天数
    void setDefaultBorrowDays(int days);
    
    // 保存配置到文件
    void saveToFile();
};
