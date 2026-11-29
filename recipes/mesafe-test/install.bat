@echo off
if not exist "%TARGET_INCLUDE_DIR%\test-code-01" (
    mkdir "%TARGET_INCLUDE_DIR%\test-code-01"
)

curl -L -o "%TARGET_INCLUDE_DIR%\mesafe-test\mesafe-test.cpp" "https://raw.githubusercontent.com/SolarPathPlus/arc/main/recipes/mesafe-test/mesafe-test.cpp"
