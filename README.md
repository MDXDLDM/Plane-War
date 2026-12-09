# GamePlane

> 四川大学（SCU）2023 级 大一编程实战 C++ - QT实践项目

基于 Qt 5 开发的经典飞机大战（Plane War）小游戏。

## 项目简介

玩家操控战机在滚动的背景地图中躲避敌机与子弹、发射子弹击毁敌方单位，击败 Boss 通关。项目覆盖了 C++ 基础语法、面向对象设计、Qt Widgets 事件驱动、定时器动画、资源管理等课程核心知识点。

## 功能特性

- **登录界面** — 玩家账号登录入口
- **关卡选择** — 多关卡切换，不同难度/背景
- **主战斗场景** — 玩家飞机移动、射击、碰撞检测、分数统计
- **敌方单位** — 普通敌机自动生成与 AI 开火
- **Boss 战** — 高血量 Boss，专属弹幕
- **炸弹系统** — 清屏道具
- **游戏结束界面** — 结算与重开

## 技术栈

| 类别        | 技术                          |
| ----------- | ----------------------------- |
| 语言        | C++                           |
| UI 框架     | Qt 5（core / gui / widgets / multimedia） |
| 构建工具    | qmake（`.pro`）               |
| 资源系统    | Qt 资源文件（`.qrc`）         |

## 项目结构

```
GamePlane/
├── main.cpp              # 程序入口，启动登录界面
├── config.h              # 全局常量与资源路径（地图尺寸、血量、子弹速度等）
├── GamePlane.pro         # qmake 工程文件
├── pngres.qrc            # Qt 资源打包文件
├── game.ico              # 应用图标
├── res/                  # 图片 / 音频资源
│   ├── hero_*.png        # 玩家飞机
│   ├── img-plane_*.png   # 敌机
│   ├── bullet_*.png      # 子弹
│   ├── bomb-*.png        # 炸弹动画帧
│   ├── boss.*            # Boss
│   ├── img_bg_level_*.jpg# 关卡背景
│   ├── bg.wav            # 背景音乐
│   └── bomb.wav          # 炸弹音效
├── gamelogin.*           # 登录界面
├── choose.*              # 关卡选择界面
├── gamescene.*           # 游戏主场景
├── gameend.*             # 游戏结束界面
├── plane.*               # 玩家飞机
├── enemyplane.*          # 敌机
├── boss.*                # Boss
├── bullet.*              # 子弹
├── bomb.*                # 炸弹道具
└── map.*                 # 滚动背景地图
```

`*.h` / `*.cpp` / `*.ui` 分别对应头文件、实现文件和 Qt Designer 界面文件。

## 编译与运行

> 前提：已安装 **Qt 5.x**（带 MinGW 或 MSVC 编译器）并配置好环境变量。

### 方式一：Qt Creator（推荐）

1. 打开 Qt Creator
2. `File → Open File or Project...` 选择 `GamePlane.pro`
3. 配置 Kit（选择一个 Qt 5 Desktop Kit）
4. 左下角绿色三角点击运行，或按 `Ctrl + R`

### 方式二：命令行（qmake）

```bash
# 在项目根目录下
qmake GamePlane.pro        # 生成 Makefile
mingw32-make               # 或 nmake / jom，取决于你的编译器
release\GamePlane.exe      # 运行
```

## 游戏操作

| 按键 | 功能             |
| ---- | ---------------- |
| ↑ ↓ ← → / WASD | 移动玩家飞机 |
| 空格 | 发射子弹 / 放炸弹（具体以实际实现为准） |

> 操作键位未单独抽取为配置项，如需调整请修改对应 `plane.cpp` / `gamescene.cpp` 中的键盘事件处理逻辑。

## 参数配置

游戏大部分可调数值集中在 [config.h](config.h)，常见的有：

| 宏定义             | 含义                   | 当前值 |
| ------------------ | ---------------------- | ------ |
| `Game_x` / `Game_y` | 场景尺寸（宽×高）     | 512×760 |
| `Plane_move_speed` | 玩家飞机移动速度       | 20     |
| `my_Plane_life`    | 玩家生命值             | 100    |
| `Bullet_speed`     | 子弹速度               | 5      |
| `Enemy_num`        | 同屏最大敌机数         | 20     |
| `boss_time`        | Boss 出现条件          | 200    |

修改后重新编译即可生效。

## 作业说明

本项目为 SCU 大一 C++ 课程设计的结课实践，核心考察点包括：

1. C++ 类与对象、继承、多态的使用
2. Qt Widgets 信号 / 槽机制
3. `QTimer` 驱动的游戏主循环
4. 自定义地图元素的滚动与动画
5. 资源文件（图片、音效）的集成与打包

## License

课程作业，仅供学习参考。
