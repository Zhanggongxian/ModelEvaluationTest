#include <iostream>
#include <fstream>
#include <string>
#include <ctime>

using namespace std;

// 测试时间戳解析函数
time_t parseTimestamp(const string& jsonLine, const string& fieldName) {
    size_t pos = jsonLine.find("\"" + fieldName + "\":");
    if (pos != string::npos) {
        // 正确的偏移量应该是字段名长度 + 3（引号、冒号、空格）
        size_t numStart = pos + fieldName.length() + 3;
        while (numStart < jsonLine.size() && !isdigit(jsonLine[numStart])) numStart++;
        size_t numEnd = numStart;
        while (numEnd < jsonLine.size() && isdigit(jsonLine[numEnd])) numEnd++;
        if (numStart < numEnd) {
            return static_cast<time_t>(stoull(jsonLine.substr(numStart, numEnd - numStart)));
        }
    }
    return 0;
}

int main() {
    // 测试数据
    string testLine = "        \"borrowTime\": 764816465,";
    
    // 测试解析
    time_t timestamp = parseTimestamp(testLine, "borrowTime");
    
    cout << "原始JSON行: " << testLine << endl;
    cout << "解析出的时间戳: " << timestamp << endl;
    
    // 转换为日期
    tm* timeinfo = localtime(&timestamp);
    cout << "对应的日期: " << (timeinfo->tm_year + 1900) << "-" 
         << (timeinfo->tm_mon + 1) << "-" << timeinfo->tm_mday << endl;
    
    // 测试当前时间戳
    time_t now = time(nullptr);
    cout << "当前时间戳: " << now << endl;
    
    tm* nowInfo = localtime(&now);
    cout << "当前日期: " << (nowInfo->tm_year + 1900) << "-" 
         << (nowInfo->tm_mon + 1) << "-" << nowInfo->tm_mday << endl;
    
    return 0;
}