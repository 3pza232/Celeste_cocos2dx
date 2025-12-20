# Celeste_cocos2dx

使用 Cocos2d-x 4.0 复刻的《蔚蓝》(Celeste)。

### 环境准备
- **Cocos2d-x 4.0**: 你需要获取引擎源码。
  1.  从官方仓库克隆或下载。
  2.  将 Cocos2d-x `examples/` 目录中的整个 `cocos2d`（引擎库）文件夹复制到**本项目的根目录**，确保路径 `Celeste_cocos2dx/cocos2d/` 存在。
- 安装有 C++ 工作负载的 Visual Studio 版本（仅 Windows 需要）。
- gcc,g++ ninja (Linux)

### 项目结构
```
Celeste_cocos2dx/
├── Classes/      # 游戏源代码
├── Resources/    # 游戏资源（图像、音频）
├── cocos2d/      # Cocos2d-x 4.0 引擎库（必须从官方示例中复制此文件夹！）
├── proj.win32/   # Windows 项目文件目录
├── proj.linux/   # Linux 项目文件目录
├── CMakeLists.txt
└── .cocos-project.json
```

### 编译与运行
```bash
#### **Windows (Visual Studio)**
mkdir build
cd build
# 使用您系统上安装的 Visual Studio 版本生成项目文件。
# 示例：
#   - Visual Studio 2019 使用："Visual Studio 16 2019"
#   - Visual Studio 2022 使用："Visual Studio 17 2022"
cmake .. -G "Visual Studio 17 2022" -A Win32
cmake --build . --config Release
# 运行游戏
.\bin\Celeste_cocos2dx\Release\Celeste_cocos2dx.exe


#### **Linux (Ninja)**
mkdir build && cd build
cmake .. -G "Ninja"
ninja -j8
./bin/Celeste_cocos2dx/Celeste_cocos2dx
```
