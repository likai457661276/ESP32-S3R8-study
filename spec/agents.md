# AGENTS.md spec

- File: AGENTS.md at repository root.
- Title: "仓库指南".
- Length: 200-400 Chinese characters (count only CJK Unified Ideographs).
- Use Markdown headings (#, ##).
- Language: All headings and body text in Simplified Chinese (commands/paths remain as code literals).
- Required sections:
  - 项目结构与模块组织
  - 构建、测试与开发命令
  - 编码风格与命名规范
  - 测试指南
  - 提交与拉取请求指南
  - 配置与环境说明（如相关）
- Content must reference existing paths/files: main/, main/hello_world_main.c, main/CMakeLists.txt, CMakeLists.txt, pytest_hello_world.py, sdkconfig, build/.
- Commands must be ESP-IDF or pytest (e.g., idf.py build, pytest pytest_hello_world.py).
- If git history is unavailable, state that commit conventions cannot be inferred.
