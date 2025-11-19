#!/bin/bash

# Скрипт для быстрого запуска приложения

set -e

echo "🏥 Запуск системы управления больницей..."

# Проверка драйвера PostgreSQL для Qt
if ! dpkg -l | grep -q "libqt6sql6-psql"; then
    echo "⚠️  Драйвер PostgreSQL для Qt6 не установлен!"
    echo "📦 Установите его командой:"
    echo "   sudo apt install libqt6sql6-psql"
    echo ""
    read -p "Установить сейчас? (требует sudo) [y/N]: " -n 1 -r
    echo
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        sudo apt install -y libqt6sql6-psql
    else
        echo "❌ Не могу продолжить без драйвера PostgreSQL"
        exit 1
    fi
fi

# Проверка, собран ли проект
if [ ! -f "build/HospitalManagement" ]; then
    echo "⚠️  Приложение не собрано. Запускаю сборку..."
    ./build.sh
fi

# Проверка подключения к БД
echo "🔍 Проверка подключения к базе данных..."
if ! PGPASSWORD=hospital123 psql -h localhost -U hospital_user -d hospital_db -c "SELECT 1;" &> /dev/null; then
    echo "⚠️  База данных не настроена. Запускаю настройку..."
    ./setup-db.sh
fi

# Запуск приложения
echo "🚀 Запуск приложения..."
cd build
./HospitalManagement

