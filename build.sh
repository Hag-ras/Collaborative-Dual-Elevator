rm -rf build
mkdir -p build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=../cmake/ArmToolchain.cmake
make -j$(nproc)

cp auto-cooler.hex /home/gad/Windows