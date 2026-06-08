set -e

cd /Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/ogg-src
/Applications/CLion.app/Contents/bin/cmake/mac/aarch64/bin/cmake -DOGG_DIR=/Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/ogg-src -P /Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/sfml-src/tools/ogg/PatchOgg.cmake
/Applications/CLion.app/Contents/bin/cmake/mac/aarch64/bin/cmake -E touch /Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/ogg-subbuild/ogg-populate-prefix/src/ogg-populate-stamp/ogg-populate-patch
