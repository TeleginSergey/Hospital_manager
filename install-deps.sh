#!/bin/bash

# Скрипт для установки всех зависимостей

set -e

echo "📦 Установка зависимостей для системы управления больницей..."

# Проверка прав root
if [ "$EUID" -ne 0 ]; then 
    echo "⚠️  Требуются права root. Используйте: sudo ./install-deps.sh"
    exit 1
fi

# Обновление списка пакетов
echo "🔄 Обновление списка пакетов..."
apt-get update

# Установка зависимостей
echo "📥 Установка зависимостей..."
apt-get install -y \
    build-essential \
    cmake \
    qt6-base-dev \
    qt6-charts-dev \
    qt6-tools-dev \
    libqt6sql6-psql \
    postgresql \
    postgresql-contrib \
    libpq-dev

# Запуск PostgreSQL
echo "🔄 Запуск PostgreSQL..."
systemctl enable postgresql
systemctl start postgresql

echo "✅ Все зависимости установлены!"
echo "📝 Теперь запустите: ./setup-db.sh && ./build.sh && ./run.sh"

