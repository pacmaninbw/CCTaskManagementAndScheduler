# Install the necessary libraries and applications

## Install the Boost C++ libraries  

If you are running Ubuntu 24.04 you will need to download the latest version of the boost libraries and build them, Ubuntu 24.04 only has Boost version 1.83 and the planner requires Boost 1.87.

### Step 1

**bash**

```
sudo apt update
sudo apt install build-essential python3-dev libicu-dev zlib1g-dev libbz2-dev
```

### Step 2

**bash**

```
wget https://boost.io
tar -xzf boost_1_87_0.tar.gz
cd boost_1_87_0
```

### Step 3

**bash**  

```
./bootstrap.sh --prefix=/usr/local
./b2 -j"$(nproc)"
sudo ./b2 install
sudo ldconfig
```

You can user the following C++ code from [StackOverflow](https://stackoverflow.com/questions/12578499/how-to-install-boost-on-ubuntu) to test the installation:

```
// Source - https://stackoverflow.com/a/75623722
// Posted by Susobhan Das, modified by community. See post 'Timeline' for change history
// Retrieved 2026-12-30, License - CC BY-SA 4.0

#include<iostream>
#include <boost/version.hpp>

int main(){

 std::cout << "Using Boost "     
          << BOOST_VERSION / 100000     << "."  // major version
          << BOOST_VERSION / 100 % 1000 << "."  // minor version
          << BOOST_VERSION % 100                // patch level
          << std::endl;

          return 0;

}
```

## Install the Qt libraries  

I'm currently using Qt Version: 6.12.1, which is ahead of the Ubuntu 24.04 release, if you have problems join the [Qt community](https://www.qt.io/development/download-qt-installer-oss) and download the latest version.  

**bash**  

```
sudo apt update
sudo apt install build-essential libgl1-mesa-dev qt6-base-dev qt6-tools-dev
```

## Install the SSL library  

The boost mysql library requires the use of libssl and libcrypto.

**bash**

```
sudo apt update
sudo apt install libssl-dev
```

## Install the lcov and genhtml applications  

The CMake build runs lcov and genhtml to check test coverage after running the unit and integration tests.  

LCOV is a code coverage front-end—most commonly for GCC's gcov—that collects line, function, branch, and MC/DC coverage data into .info tracefiles and pairs with genhtml to generate interactive HTML reports.  

**bash**  

```
sudo apt update
sudo apt install -y lcov
```

