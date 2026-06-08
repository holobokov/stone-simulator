set -e

cd /Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/freetype-src
/Applications/CLion.app/Contents/bin/cmake/mac/aarch64/bin/cmake -DFREETYPE_DIR=/Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/freetype-src -P /Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/sfml-src/tools/freetype/PatchFreetype.cmake
/Applications/CLion.app/Contents/bin/cmake/mac/aarch64/bin/cmake -E touch /Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/freetype-subbuild/freetype-populate-prefix/src/freetype-populate-stamp/freetype-populate-patch
