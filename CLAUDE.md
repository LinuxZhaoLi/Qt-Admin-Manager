# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## 项目概述

基于 Qt6 + SQLite 的轻量级桌面管理工具，适用于小型企业数据管理、设备上位机场景。

## 技术栈

- 语言: C++17+
- GUI: Qt6 (Widgets)
- 数据库: SQLite (通过 Qt SQL 模块)
- 图表: QCharts
- Excel 导出: QAxObject (Windows)
- 构建: qmake (.pro)

## 构建与运行

```bash
# 源码编译（需要 Qt6 环境）
qmake QtAdminManager.pro
make          # Linux/MinGW
nmake         # MSVC

# Windows 绿色版运行
release/QtAdminManager.exe
```

## 架构约定

- UI 层、业务逻辑层、数据访问层三层分离
- 每个窗口/对话框对应一个独立 `.cpp`/`.h` 文件对
- 数据库操作集中封装在 DAO 类中，不直接在 UI 层写 SQL
- Qt 信号/槽机制用于跨层通信，避免直接调用
- 运行日志使用 Qt 日志框架（`qInstallMessageHandler`）

## 目录结构（规划）

```
Qt-Admin-Manager/
├── src/           # 源码
│   ├── main.cpp
│   ├── ui/        # 界面类
│   ├── dao/       # 数据访问对象
│   ├── model/     # 数据模型
│   ├── service/   # 业务逻辑
│   └── utils/     # 工具类
├── resources/     # .qrc 资源文件
├── release/       # 编译产物
└── QtAdminManager.pro
```

## Spec 工作流

本项目使用 `.spec-workflow/` 进行规范化需求管理。通过 `/spec-workflow` 命令驱动开发流程：需求 → 设计 → 任务拆解 → 实现。
