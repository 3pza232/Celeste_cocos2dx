https://github.com/user-attachments/assets/916d370a-c1c7-45ff-8266-428677ed95b5

# Celeste_cocos2dx

A Celeste remake using Cocos2d-x 4.0.

### Prerequisites
- **Cocos2d-x 4.0**: You must obtain the engine source code.
  1.  Clone or download it from the official repository.
  2.  Copy the entire `cocos2d` (library) folder from the Cocos2d-x `examples/` directory into **the root of this project**, so that the path `Celeste_cocos2dx/cocos2d/` exists.
- A version of Visual Studio with the C++ workload installed (Windows)
- gcc,g++ ninja (Linux)
- SDK/NDK JDK11(recommended) (Android)

### Project Structure
```
Celeste_cocos2dx/
├── Classes/      # Game source code
├── Resources/    # Game assets (images, audio)
├── cocos2d/      # Cocos2d-x 4.0 engine library (You MUST copy this folder from the official examples!)
├── proj.win32/
├── proj.linux/
├── proj.android/
├── CMakeLists.txt
└── .cocos-project.json
```

### Build & Run
```bash
#### **Windows (Visual Studio)**
** Windows Note **: Source files require UTF-8 with BOM encoding for proper compilation.
mkdir build
cd build
# Generate project files using the Visual Studio version installed on your system.
# Examples:
#   - For Visual Studio 2019, use: "Visual Studio 16 2019"
#   - For Visual Studio 2022, use: "Visual Studio 17 2022"
cmake .. -G "Visual Studio 17 2022" -A Win32
cmake --build . --config Release
# Run the game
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
