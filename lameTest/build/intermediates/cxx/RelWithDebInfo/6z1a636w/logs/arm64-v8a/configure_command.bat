@echo off
"E:\\DevelopEnviroment\\SDK\\cmake\\3.22.1\\bin\\cmake.exe" ^
  "-HE:\\StudyProjects\\7_12\\lameTest\\src\\main\\cpp" ^
  "-DCMAKE_SYSTEM_NAME=Android" ^
  "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON" ^
  "-DCMAKE_SYSTEM_VERSION=24" ^
  "-DANDROID_PLATFORM=android-24" ^
  "-DANDROID_ABI=arm64-v8a" ^
  "-DCMAKE_ANDROID_ARCH_ABI=arm64-v8a" ^
  "-DANDROID_NDK=E:\\DevelopEnviroment\\SDK\\ndk\\27.0.12077973" ^
  "-DCMAKE_ANDROID_NDK=E:\\DevelopEnviroment\\SDK\\ndk\\27.0.12077973" ^
  "-DCMAKE_TOOLCHAIN_FILE=E:\\DevelopEnviroment\\SDK\\ndk\\27.0.12077973\\build\\cmake\\android.toolchain.cmake" ^
  "-DCMAKE_MAKE_PROGRAM=E:\\DevelopEnviroment\\SDK\\cmake\\3.22.1\\bin\\ninja.exe" ^
  "-DCMAKE_C_FLAGS=-DSTDC_HEADERS" ^
  "-DCMAKE_CXX_FLAGS=-frtti -fexceptions -std=c++17" ^
  "-DCMAKE_LIBRARY_OUTPUT_DIRECTORY=E:\\StudyProjects\\7_12\\lameTest\\build\\intermediates\\cxx\\RelWithDebInfo\\6z1a636w\\obj\\arm64-v8a" ^
  "-DCMAKE_RUNTIME_OUTPUT_DIRECTORY=E:\\StudyProjects\\7_12\\lameTest\\build\\intermediates\\cxx\\RelWithDebInfo\\6z1a636w\\obj\\arm64-v8a" ^
  "-DCMAKE_BUILD_TYPE=RelWithDebInfo" ^
  "-BE:\\StudyProjects\\7_12\\lameTest\\.cxx\\RelWithDebInfo\\6z1a636w\\arm64-v8a" ^
  -GNinja ^
  "-DANDROID_STL=c++_shared"
