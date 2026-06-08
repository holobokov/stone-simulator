set -e

cd /Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/vorbis-src
/Applications/CLion.app/Contents/bin/cmake/mac/aarch64/bin/cmake -DVORBIS_DIR=/Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/vorbis-src -P /Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/sfml-src/tools/vorbis/PatchVorbis.cmake
/Applications/CLion.app/Contents/bin/cmake/mac/aarch64/bin/cmake -E touch /Users/golobokov/Desktop/PK4/0d23b1f9-gr03-repo/Projekt/cmake-build-debug/_deps/vorbis-subbuild/vorbis-populate-prefix/src/vorbis-populate-stamp/vorbis-populate-patch
