# Snake Game
My first game in Raylib.
Here I tried to make a simple but complete game. While writing it, I came up with a lot of ideas about functionality, but I didn't initially intend to reach this level, and the chosen style limits navigation and scalability. I think next time I'll use C++ and split the logic into files.

## Screenshots
![Screenshot_1](/screenshots/Screenshot_1.png)
![Screenshot_2](/screenshots/Screenshot_2.png)

## My Tools
* Conan 2.16.1
* CMake 3.30.3
* Ninja 1.12.1
* MSVC 19.38.33144.0

## Build
```
mkdir build
cd build
conan install .. -build=missing
cmake .. --preset conan-release
cmake --build Release
```
