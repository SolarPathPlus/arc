set -e
INSTALL_DIR="/usr/local/share/mesafe-test"
mkdir -p "$INSTALL_DIR"

curl -L -o "$INSTALL_DIR/mesafe-test.cpp" "https://raw.githubusercontent.com/SolarPathPlus/arc/main/recipes/mesafe-test/mesafe-test.cpp"
