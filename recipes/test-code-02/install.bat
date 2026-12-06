@echo off
if not exist "%TARGET_INCLUDE_DIR%\test-code-02" (
    mkdir "%TARGET_INCLUDE_DIR%\test-code-02"
)

curl -L -o "%TARGET_INCLUDE_DIR%\test-code-02\test-code-02.cpp" "https://raw.githubusercontent.com/SolarPathPlus/arc/main/recipes/test-code-02/test-code-02.cpp"
