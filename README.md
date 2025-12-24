### Code directory structure
cme-arbitration/
├─ CMakeLists.txt
├─ Dockerfile
├─ README.md
├─ include/
│  ├─ Packet.hpp
│  ├─ MetamakoTrailer.hpp
│  ├─ PcapReader.hpp
│  ├─ Arbiter.hpp
│  ├─ Stats.hpp
├─ src/
│  ├─ main.cpp
│  ├─ Packet.cpp
│  ├─ MetamakoTrailer.cpp
│  ├─ PcapReader.cpp
│  ├─ Arbiter.cpp
│  ├─ Stats.cpp
├─ tests/
│  ├─ CMakeLists.txt
│  ├─ ArbiterTests.cpp
│  ├─ PacketParsingTests.cpp


### Docker build:
docker build -t cme-arbitration:latest .
### Docker build with no cache
docker build --no-cache -t cme-arbitration:latest .

### Run: 
docker run --rm -v /path/to/pcaps:/data cme-arbitration:latest /data
# example run in my local: 
docker run --rm -v /Volumes/D/Interview/cme-arbitration/docs/pcaps:/data cme-arbitration:latest /data
docker run --rm -v /Volumes/D/Interview/docs/pcaps:/data cme-arbitration:latest /data

### app properties:
{
  "configurations": [
    {
      "name": "Mac",
      "includePath": [
        "${workspaceFolder}/**",
        "/.../cme-arbitration/include",
        "/opt/homebrew/include"
      ],
      "defines": [],
      "macFrameworkPath": [
        "/System/Library/Frameworks",
        "/Library/Frameworks"
      ],
      "compilerPath": "/usr/bin/clang++",
      "cStandard": "c17",
      "cppStandard": "c++20",
      "intelliSenseMode": "macos-clang-arm64"
    }
  ],
  "version": 4
}

Run test code:

# create an out-of-source build and enable compile DB
mkdir -p build && cd build
cmake -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON ..
# build everything including tests
cmake --build . -- -j$(sysctl -n hw.ncpu)
# run all tests, printing failures
ctest --output-on-failure


fix: libpcap issue:
install it:
brew install pkg-config libpcap cmake

set env value
export PKG_CONFIG_PATH="$(brew --prefix libpcap)/lib/pkgconfig:${PKG_CONFIG_PATH:-}"
