# Qt 桌面后台管理系统
基于 Qt6 + SQLite 开发的轻量级桌面管理工具，适用于小型企业数据管理、设备上位机场景。

## 技术栈
C++ / Qt6 / SQLite / QCharts / QAxObject(Excel导出)

## 主要功能
1. 账号登录与权限管控
2. 业务数据增删改查、分页、多条件筛选
3. 数据可视化图表展示
4. 数据导出为 Excel 文件
5. 运行日志自动记录

## 运行方式
1. Windows：直接打开 release/ 下绿色版 exe，无需安装
2. 源码编译：Qt6 环境打开 .pro 文件编译即可

## 推送至 GitHub

### 1. 初始化 Git 仓库
```bash
cd Qt-Admin-Manager
git init
```

### 2. 创建 .gitignore
```bash
# 忽略 Qt 编译产物、build/ 目录、数据库文件、日志文件、IDE 配置
```

### 3. 提交代码
```bash
git add -A
git commit -m "init: Qt6 + SQLite 桌面后台管理系统项目骨架"
```

### 4. 在 GitHub 创建仓库
浏览器打开 https://github.com/new ，创建新仓库（例如 `Qt-Admin-Manager`），不要勾选 "Initialize this repository with a README"。

### 5. 推送至 GitHub
```bash
git remote add origin https://github.com/<你的用户名>/Qt-Admin-Manager.git
git push -u origin master
```

## 演示
[截图/视频链接]
