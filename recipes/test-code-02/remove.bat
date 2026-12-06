@echo off
if exist "%TARGET_INCLUDE_DIR%\test-code-02" (
    rmdir /s /q "%TARGET_INCLUDE_DIR%\test-code-02"
)
