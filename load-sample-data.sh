#!/bin/bash

# Скрипт для загрузки тестовых данных в базу данных

set -e

echo "📊 Загрузка тестовых данных..."

# Параметры подключения
DB_NAME="hospital_db"
DB_USER="hospital_user"
DB_PASSWORD="hospital123"

# Проверка наличия файла
if [ ! -f "database/sample_data.sql" ]; then
    echo "❌ Файл database/sample_data.sql не найден!"
    exit 1
fi

# Проверка подключения к БД
if ! PGPASSWORD=$DB_PASSWORD psql -h localhost -U $DB_USER -d $DB_NAME -c "SELECT 1;" &> /dev/null; then
    echo "❌ Не удалось подключиться к базе данных!"
    echo "   Запустите сначала: ./setup-db.sh"
    exit 1
fi

# Очистка старых тестовых данных (опционально)
read -p "Очистить существующие данные перед загрузкой? [y/N]: " -n 1 -r
echo
if [[ $REPLY =~ ^[Yy]$ ]]; then
    echo "🗑️  Очистка старых данных..."
    PGPASSWORD=$DB_PASSWORD psql -h localhost -U $DB_USER -d $DB_NAME <<EOF
TRUNCATE TABLE visit_history CASCADE;
TRUNCATE TABLE appointments CASCADE;
TRUNCATE TABLE patients CASCADE;
TRUNCATE TABLE doctors CASCADE;
EOF
    echo "✅ Старые данные очищены"
fi

# Загрузка данных
echo "📥 Загрузка данных..."
PGPASSWORD=$DB_PASSWORD psql -h localhost -U $DB_USER -d $DB_NAME -f database/sample_data.sql

echo "✅ Тестовые данные успешно загружены!"
echo ""
echo "📊 Статистика:"
PGPASSWORD=$DB_PASSWORD psql -h localhost -U $DB_USER -d $DB_NAME -t -c "SELECT 'Врачей: ' || COUNT(*) FROM doctors;"
PGPASSWORD=$DB_PASSWORD psql -h localhost -U $DB_USER -d $DB_NAME -t -c "SELECT 'Пациентов: ' || COUNT(*) FROM patients;"
PGPASSWORD=$DB_PASSWORD psql -h localhost -U $DB_USER -d $DB_NAME -t -c "SELECT 'Записей: ' || COUNT(*) FROM appointments;"
PGPASSWORD=$DB_PASSWORD psql -h localhost -U $DB_USER -d $DB_NAME -t -c "SELECT 'Истории посещений: ' || COUNT(*) FROM visit_history;"

