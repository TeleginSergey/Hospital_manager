# Быстрый старт для Windows

## 🚀 Самый быстрый способ

### 1. Установка зависимостей

См. подробную инструкцию в [WINDOWS_SETUP.md](WINDOWS_SETUP.md)

**Кратко:**
- CMake: https://cmake.org/download/
- Qt6: https://www.qt.io/download-qt-installer
- PostgreSQL: https://www.postgresql.org/download/windows/
- Visual Studio 2022 или MinGW-w64

### 2. Настройка базы данных

```cmd
psql -U postgres
```

В psql выполните:
```sql
CREATE DATABASE hospital_db;
CREATE USER hospital_user WITH PASSWORD 'hospital123';
GRANT ALL PRIVILEGES ON DATABASE hospital_db TO hospital_user;
\q
```

### 3. Сборка проекта

```cmd
build.bat
```

Или вручную:
```cmd
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

### 4. Запуск приложения

```cmd
build\Release\HospitalManagement.exe
```

Или:
```cmd
build\HospitalManagement.exe
```

### 5. Первое подключение

При запуске приложения:
1. Выберите меню "Файл" → "Подключиться к БД..."
2. Введите параметры:
   - Хост: `localhost`
   - База данных: `hospital_db`
   - Пользователь: `hospital_user`
   - Пароль: `hospital123`
   - Порт: `5432`
3. Нажмите "Подключиться"

Таблицы будут созданы автоматически при первом подключении.

## Тестовые данные

Для загрузки тестовых данных:
```cmd
psql -U hospital_user -d hospital_db -f database\sample_data.sql
```

Тестовые данные включают:
- **5 врачей** (Терапевт, Хирург, Кардиолог, Невролог, Офтальмолог)
- **8 пациентов** с полной информацией
- **10 записей на приём** с различными датами
- **6 записей в истории посещений** с диагнозами и лечением

## Структура данных

- **Пациенты**: имя, дата рождения, телефон, адрес
- **Врачи**: имя, специализация
- **Записи**: пациент, врач, дата/время, причина
- **История**: диагноз, лечение, примечания

## Решение проблем

Если что-то не работает, см. раздел "Решение проблем" в [README.md](README.md) или [WINDOWS_SETUP.md](WINDOWS_SETUP.md)
