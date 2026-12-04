# 项目使用说明（结构不可修改）

本工程结构已经固定，请按以下规则使用。

---

## 一、修改工程名称

只允许修改这里：

```cmake
set(PROJECT_NAME Prj_Template)
```

👉 改成你的项目名：

```cmake
set(PROJECT_NAME MyProject)
```

---

## 二、新增业务代码（必须放 Global）

### 新增 `.cpp`

放到：

```text
Global/src/
```

### 新增 `.h`

放到：

```text
Global/include/
```

👉 **无需修改 CMake**

因为已经自动收集：

```cmake
file(GLOB_RECURSE GLOBAL_SRC
    ${CMAKE_CURRENT_SOURCE_DIR}/Global/src/*.cpp
)
```

---

## 三、新增界面逻辑（SlintWindow）

### `.cpp`

```text
SlintWindow/src/
```

### `.h`

```text
SlintWindow/include/
```

👉 同样无需改 CMake（已自动收集）

---

## 四、新增组件（驱动/模块）

### 1️⃣ 在 components 目录下新建文件夹

例如：

```text
components/MyDriver/
```

---

### 2️⃣ 编写该组件的 `CMakeLists.txt`

参考模板（根据是否有 `.lib` 选择）

---

### 3️⃣ 注册组件

编辑：

```text
components/CMakeLists.txt
```

添加：

```cmake
add_subdirectory(MyDriver)
```

---

### 4️⃣ 在主工程中使用组件

在主 `CMakeLists.txt` 中添加：

```cmake
target_link_libraries(${PROJECT_NAME} PRIVATE MyDriver)
```

---

## 五、新增 src 代码

### `.cpp / .h`

放到：

```text
src/
```

---

### ❗ 必须手动添加到这里：

```cmake
add_executable(${PROJECT_NAME}
    src/main.cpp
    # 👉 在这里添加你的新文件
)
```

---

## 六、UI / 资源文件

### Slint UI

```text
ui/
```

---

### 资源（图标等）

```text
ui/resources.rc
```

👉 修改 UI / 资源：

```cmake
slint_target_sources(${PROJECT_NAME} ui/app-window.slint)
```

---

## 七、禁止修改

以下内容**不要改**：

* 工程整体结构
* `Global / components / SlintWindow` 分层
* 已有 CMake 框架
* DLL 自动复制逻辑
* Slint 配置

---

## 八、分层规则（必须遵守）

* **业务逻辑 → Global**
* **驱动 / 硬件 → components**
* **界面 → SlintWindow / ui**
* **入口 → src/main.cpp**

---

## 九、一句话原则

```text
业务进 Global
驱动进 components
UI 进 ui
结构不要动
```
