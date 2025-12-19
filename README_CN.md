# Celeste_cocos2dx

使用 Cocos2d-x 4.0 复刻的《蔚蓝》(Celeste)。

### 环境准备
- **Cocos2d-x 4.0**: 你需要获取引擎源码。
  1.  从官方仓库克隆或下载。
  2.  将 Cocos2d-x 官方 `examples/` 目录中的整个 `cocos2d`（必要的库）文件夹，复制到 **本项目的根目录**，确保存在 `Celeste_cocos2dx/cocos2d/` 这个路径。
- Visual Studio 某个版本及其 C++ 工作负载。

### 项目结构
```
Celeste_cocos2dx/
├── Classes/      # 游戏源代码
├── Resources/    # 游戏资源（图片、音频）
├── cocos2d/      # Cocos2d-x 4.0 引擎库 (需要从官方示例复制此文件夹到项目根目录 ！！！！！)
├── proj.win32/   # 工程文件目录
├── CMakeLists.txt
└── .cocos-project.json
```

### 构建与运行
```bash
# 配置与编译

mkdir build

cd build

# 使用你系统上安装的Visual Studio生成项目文件。
# 例如：
#       对于 VS 2019，参数为 "Visual Studio 16 2019"
#       对于 VS 2022，参数为 "Visual Studio 17 2022"
cmake .. -G "Visual Studio 17 2022" -A Win32

cmake --build . --config Release

# 运行游戏
.\bin\Celeste_cocos2dx\Release\Celeste_cocos2dx.exe
```
