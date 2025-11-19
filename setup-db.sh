#!/bin/bash

# Скрипт для настройки базы данных

set -e

echo "🗄️  Настройка базы данных PostgreSQL..."

# Проверка наличия PostgreSQL
if ! command -v psql &> /dev/null; then
    echo "❌ PostgreSQL не установлен. Установите: sudo apt install postgresql postgresql-contrib"
    exit 1
fi

# Параметры подключения
DB_NAME="hospital_db"
DB_USER="hospital_user"
DB_PASSWORD="hospital123"

# Проверка, запущен ли PostgreSQL
if ! sudo systemctl is-active --quiet postgresql; then
    echo "🔄 Запуск PostgreSQL..."
    sudo systemctl start postgresql
fi

# Создание базы данных и пользователя
echo "📝 Создание базы данных и пользователя..."

sudo -u postgres psql <<EOF
-- Создание пользователя (если не существует)
DO \$\$
BEGIN
    IF NOT EXISTS (SELECT FROM pg_user WHERE usename = '$DB_USER') THEN
        CREATE USER $DB_USER WITH PASSWORD '$DB_PASSWORD';
    END IF;
END
\$\$;

-- Создание базы данных (если не существует)
SELECT 'CREATE DATABASE $DB_NAME'
WHERE NOT EXISTS (SELECT FROM pg_database WHERE datname = '$DB_NAME')\gexec

-- Выдача прав
GRANT ALL PRIVILEGES ON DATABASE $DB_NAME TO $DB_USER;
\q
EOF

# Выдача прав на схему public
echo "🔐 Выдача прав на схему public..."
sudo -u postgres psql -d $DB_NAME <<EOF
GRANT ALL ON SCHEMA public TO $DB_USER;
ALTER DEFAULT PRIVILEGES IN SCHEMA public GRANT ALL ON TABLES TO $DB_USER;
ALTER DEFAULT PRIVILEGES IN SCHEMA public GRANT ALL ON SEQUENCES TO $DB_USER;
\q
EOF

# Инициализация таблиц
if [ -f "database/init.sql" ]; then
    echo "📋 Инициализация таблиц..."
    PGPASSWORD=$DB_PASSWORD psql -h localhost -U $DB_USER -d $DB_NAME -f database/init.sql
    echo "✅ Таблицы созданы!"
else
    echo "⚠️  Файл database/init.sql не найден. Таблицы будут созданы автоматически при первом подключении."
fi

# Загрузка тестовых данных
if [ -f "database/sample_data.sql" ]; then
    echo "📊 Загрузка тестовых данных..."
    PGPASSWORD=$DB_PASSWORD psql -h localhost -U $DB_USER -d $DB_NAME -f database/sample_data.sql
    echo "✅ Тестовые данные загружены!"
    echo "   - Врачей: 5"
    echo "   - Пациентов: 8"
    echo "   - Записей на приём: 10"
    echo "   - История посещений: 6"
fi

echo "✅ База данных настроена!"
echo "📊 Параметры подключения:"
echo "   Хост: localhost"
echo "   База данных: $DB_NAME"
echo "   Пользователь: $DB_USER"
echo "   Пароль: $DB_PASSWORD"
echo "   Порт: 5432"

