#!/bin/bash

# Скрипт для сборки проекта

set -e

echo "🏥 Сборка системы управления больницей..."

# Проверка зависимостей
echo "📦 Проверка зависимостей..."

if ! command -v cmake &> /dev/null; then
    echo "❌ CMake не установлен. Установите: sudo apt install cmake"
    exit 1
fi

if ! pkg-config --exists Qt6Core Qt6Widgets Qt6Charts Qt6Sql; then
    echo "❌ Qt6 не установлен. Установите: sudo apt install qt6-base-dev qt6-charts-dev"
    exit 1
fi

if ! dpkg -l | grep -q "libqt6sql6-psql"; then
    echo "⚠️  Драйвер PostgreSQL для Qt6 не установлен!"
    echo "📦 Установите его командой: sudo apt install libqt6sql6-psql"
    echo "   Это необходимо для работы с PostgreSQL через Qt"
fi

if ! pg_config --version &> /dev/null; then
    echo "❌ PostgreSQL не установлен. Установите: sudo apt install libpq-dev"
    exit 1
fi

# Создание директории для сборки
mkdir -p build
cd build

# Конфигурация CMake
echo "⚙️  Конфигурация проекта..."
cmake ..

# Сборка
echo "🔨 Сборка проекта..."
make -j$(nproc)

echo "✅ Сборка завершена успешно!"
echo "📝 Запустите приложение: ./build/HospitalManagement"

