@echo off
if exist "%TARGET_INCLUDE_DIR%\mesafe-test" (
    rmdir /s /q "%TARGET_INCLUDE_DIR%\mesafe-test.cpp"
)
