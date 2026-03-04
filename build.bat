@echo off
REM Скрипт для сборки проекта на Windows

echo 🏥 Сборка системы управления больницей...

REM Проверка CMake
where cmake >nul 2>&1
if %errorlevel% neq 0 (
    echo ❌ CMake не найден. Установите CMake: https://cmake.org/download/
    exit /b 1
)

REM Проверка Qt6 (проверяем через переменную окружения или стандартные пути)
if "%Qt6_DIR%"=="" (
    echo ⚠️  Переменная окружения Qt6_DIR не установлена.
    echo 📦 Установите Qt6 и установите переменную Qt6_DIR, например:
    echo    set Qt6_DIR=C:\Qt\6.5.0\msvc2019_64\lib\cmake\Qt6
)

REM Проверка PostgreSQL
where psql >nul 2>&1
if %errorlevel% neq 0 (
    echo ⚠️  PostgreSQL не найден в PATH. Убедитесь, что PostgreSQL установлен.
)

REM Создание директории для сборки
if not exist build mkdir build
cd build

REM Конфигурация CMake
echo ⚙️  Конфигурация проекта...
cmake .. -G "MinGW Makefiles"
if %errorlevel% neq 0 (
    echo ⚠️  Попытка с генератором Visual Studio...
    cmake .. -G "Visual Studio 17 2022" -A x64
    if %errorlevel% neq 0 (
        echo ❌ Ошибка конфигурации CMake!
        exit /b 1
    )
)

REM Сборка
echo 🔨 Сборка проекта...
cmake --build . --config Release
if %errorlevel% neq 0 (
    echo ❌ Ошибка сборки!
    exit /b 1
)

echo ✅ Сборка завершена успешно!
echo 📝 Запустите приложение: build\Release\HospitalManagement.exe
echo    или: build\HospitalManagement.exe

cd ..

