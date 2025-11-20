
# 获取最新源码
git clone https://github.com/gflags/gflags.git
cd gflags
mkdir build && cd build

# 设置交叉编译参数
export CXX=aarch64-linux-gnu-g++
export CC=aarch64-linux-gnu-gcc

# 配置编译参数（关键选项）
cmake .. \
  -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
  -DCMAKE_INSTALL_PREFIX=/usr/aarch64-linux-gnu \
  -DBUILD_SHARED_LIBS=OFF \
  -DBUILD_STATIC_LIBS=ON

make -j$(nproc)
sudo make install


git clone https://github.com/fmtlib/fmt.git

cd fmt  

mkdir build

cd build

cmake ../ -DCMAKE_INSTALL_PREFIX=/usr/local/fmt

make -j4 && make install