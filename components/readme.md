# Slint 组件注册与 CMake 模板使用指南

本目录用于注册组件。每个组件都有自己的 `CMakeLists.txt`，你只需要根据组件类型做简单修改即可。

---

## 一、注册组件

在根目录 `CMakeLists.txt` 中添加：

```cmake
add_subdirectory(组件文件夹名称)
```

示例：

```cmake
add_subdirectory(FileLog)
add_subdirectory(USBCAN-2E)
```

---

## 二、组件 CMake 模板说明

组件一般分两种：

---

## 1️⃣ 纯源码组件（没有 `.lib`）

模板：

```cmake
add_library(组件名 STATIC
    src/源文件.cpp
)

target_include_directories(组件名 PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(组件名 PRIVATE "$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")
```

### 你需要改的地方：

* `组件名` → 改成你的组件名字
* `src/源文件.cpp` → 改成你的源码文件（可以多个）
* `include` → 头文件目录（一般不用改）

---

## 2️⃣ 带第三方 `.lib` 的组件

模板：

```cmake
add_library(组件名 STATIC
    src/源文件.cpp
)

target_include_directories(组件名 PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Lib/第三方库目录
)

target_compile_options(组件名 PRIVATE "$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")

target_link_libraries(组件名 PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Lib/第三方库目录/xxx.lib"
)
```

### 你需要改的地方：

* `组件名` → 改成你的组件名字
* `src/源文件.cpp` → 你的源码
* `Lib/第三方库目录` → 第三方库路径
* `xxx.lib` → 实际的库文件名

---

## 三、如何使用组件

在你的工程中：

```cmake
target_link_libraries(你的目标 PRIVATE 组件名)
```

本工程用`FileLog`作为示例

---

## 四、注意事项

* 组件名必须唯一
* `add_subdirectory()` 必须写在根 CMake 中
* `.lib` 路径必须写完整（建议用 `${CMAKE_CURRENT_SOURCE_DIR}`）
* 头文件通过 `#include` 直接使用，不需要写路径前缀

---

完成以上步骤后，组件即可正常编译和使用。
