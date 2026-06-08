set -e

cd /Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/flac-src
/Applications/CLion.app/Contents/bin/cmake/mac/aarch64/bin/cmake -DFLAC_DIR=/Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/flac-src -P /Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/sfml-src/tools/flac/PatchFLAC.cmake
/Applications/CLion.app/Contents/bin/cmake/mac/aarch64/bin/cmake -E touch /Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/flac-subbuild/flac-populate-prefix/src/flac-populate-stamp/flac-populate-patch
