# 图书管理系统

一个基于C++的简单图书管理系统，实现了管理员登录、图书信息的增删改查等功能。

## 功能特性

1. **管理员登录**：用户名admin，密码admin
2. **查看所有图书**：显示系统中所有图书的信息
3. **新增图书**：添加新的图书信息
4. **删除图书**：根据书名删除图书
5. **修改图书信息**：修改图书的作者和库存数量
6. **查询图书**：根据书名查询图书信息
7. **数据持久化**：图书信息保存在本地文件中

## 图书信息

- 图书名称
- 作者
- 库存数量

## 默认图书数据

系统初始化时会自动创建以下默认图书：
- 《三体》 - 刘慈欣 - 50本
- 《活着》 - 余华 - 30本
- 《百年孤独》 - 加西亚·马尔克斯 - 25本
- 《围城》 - 钱钟书 - 40本
- 《平凡的世界》 - 路遥 - 35本

## 构建和运行

### 使用CMake构建

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### 直接编译（Windows）

```bash
g++ -o BookManagementSystem main.cpp BookManager.cpp Admin.cpp
```

### 运行

```bash
./bin/BookManagementSystem
```

## 使用说明

1. 运行程序后，输入管理员用户名（admin）和密码（admin）登录
2. 登录成功后，选择相应的菜单选项进行操作
3. 操作完成后，选择6退出系统

## 项目结构

```
BookManagementSystem/
├── main.cpp          # 主程序文件
├── Book.h            # 图书结构体定义
├── BookManager.h     # 图书管理类头文件
├── BookManager.cpp   # 图书管理类实现
├── Admin.h           # 管理员类头文件
├── Admin.cpp         # 管理员类实现
├── CMakeLists.txt    # CMake配置文件
└── README.md         # 项目说明文档
```
