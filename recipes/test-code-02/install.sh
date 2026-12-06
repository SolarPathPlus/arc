set -e
INSTALL_DIR="/usr/local/share/test-code-02"
mkdir -p "$INSTALL_DIR"

curl -L -o "$INSTALL_DIR/test-code-02.cpp" "https://raw.githubusercontent.com/SolarPathPlus/arc/main/recipes/test-code-02/test-code-02.cpp"
