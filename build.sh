#!/usr/bin/env sh

cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug

echo ""
echo "Сборка завершена. Можете запустить проект с помощью run.sh."
echo "Исполняемый файл называется os_course и лежит в директории cmake-build-debug."
echo "Если вы будете запускать исполняемый файл вручную, перейдите в cmake-build-debug."