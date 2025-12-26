# Celeste_cocos2dx

使用 Cocos2d-x 4.0 复刻的《蔚蓝》(Celeste)。

### 环境准备
- **Cocos2d-x 4.0**: 你需要获取引擎源码。
  1.  从官方仓库克隆或下载。
  2.  将 Cocos2d-x `examples/` 目录中的整个 `cocos2d`（引擎库）文件夹复制到**本项目的根目录**，确保路径 `Celeste_cocos2dx/cocos2d/` 存在。
- 安装有 C++ 工作负载的 Visual Studio 版本（仅 Windows 需要）。
- gcc,g++ ninja (Linux)
- SDK/NDK JDK11(推荐) (Android)

### 项目结构
```
Celeste_cocos2dx/
├── Classes/      # 游戏源代码
├── Resources/    # 游戏资源（图像、音频）
├── cocos2d/      # Cocos2d-x 4.0 引擎库（必须从官方示例中复制此文件夹！）
├── proj.win32/
├── proj.linux/
├── proj.android/
├── CMakeLists.txt
└── .cocos-project.json
```

### 编译与运行
```bash
#### **Windows (Visual Studio)**
** windows 系统注意 **: Windows 编译需要源文件使用 UTF-8 with BOM 编码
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


#### **Android (Ninja,gradle)**
mkdir -p build/android
cd build/android
cmake ../.. -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake -DCMAKE_BUILD_TYPE=Release -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-21 -DANDROID_STL=c++_static -DCMAKE_MAKE_PROGRAM=ninja -G Ninja
ninja -j8
mkdir -p ../../proj.android/app/src/main/jniLibs/arm64-v8a
cp libMyGame.so ../../proj.android/app/src/main/jniLibs/arm64-v8a 
 cd ../../proj.android
./gradlew assembleDebug
ls app/build/outputs/apk/debug/Celeste_cocos2dx-debug.apk
```
