# Сборка

Чтобы собрать проект и поместить сборку в `cmake-build-release`, выполните следующую команду:
```shell
mkdir -p cmake-build-release
cmake -S . -B cmake-build-release -DCMAKE_BUILD_TYPE=Release
cmake --build ./cmake-build-release
```

Исполняемый файл будет находиться по пути `cmake-build-release/os_course`.

Аналогично для отладочной сборки:
```shell
mkdir -p cmake-build-debug
cmake -S . -B cmake-build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build ./cmake-build-debug
```
