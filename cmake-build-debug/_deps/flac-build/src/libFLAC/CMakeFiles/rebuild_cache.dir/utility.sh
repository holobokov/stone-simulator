set -e

cd /Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/flac-build/src/libFLAC
/Applications/CLion.app/Contents/bin/cmake/mac/aarch64/bin/cmake --regenerate-during-build -S$(CMAKE_SOURCE_DIR) -B$(CMAKE_BINARY_DIR)
