# Система управления больницей

C++ приложение для управления пациентами, врачами, записями на приём и историей посещений с использованием Qt и PostgreSQL.

## 🚀 Быстрый старт

### Windows:
```cmd
# Сборка
build.bat

# Запуск
build\Release\HospitalManagement.exe
# или
build\HospitalManagement.exe
```

**Подробная инструкция:** [WINDOWS_SETUP.md](WINDOWS_SETUP.md)

## Возможности

- ✅ Управление пациентами (добавление, редактирование, удаление)
- ✅ Управление врачами (добавление, редактирование, удаление)
- ✅ Запись на приём к врачам
- ✅ История посещений с выбором врача и пациента, диагнозами и лечением
- ✅ Хранение данных в PostgreSQL
- ✅ Современный графический интерфейс на Qt
- ✅ Clean Architecture и DDD подход

## Требования

### Системные требования
- Windows 10/11
- CMake 3.16 или выше
- C++ компилятор с поддержкой C++17 (MSVC или MinGW)

### Зависимости
- Qt6 (Core, Widgets, Sql)
- PostgreSQL (libpq)
- PostgreSQL сервер

**Подробная инструкция по установке:** [WINDOWS_SETUP.md](WINDOWS_SETUP.md)

## Установка зависимостей

См. подробную инструкцию в [WINDOWS_SETUP.md](WINDOWS_SETUP.md)

### Кратко:
1. **CMake** - https://cmake.org/download/
2. **Qt6** - https://www.qt.io/download-qt-installer
3. **PostgreSQL** - https://www.postgresql.org/download/windows/
4. **Visual Studio 2022** или **MinGW-w64**

## Настройка PostgreSQL

1. Создайте базу данных:
```cmd
psql -U postgres
```

2. В psql выполните:
```sql
CREATE DATABASE hospital_db;
CREATE USER hospital_user WITH PASSWORD 'hospital123';
GRANT ALL PRIVILEGES ON DATABASE hospital_db TO hospital_user;
\q
```

3. (Опционально) Инициализируйте таблицы:
```cmd
psql -U hospital_user -d hospital_db -f database\init.sql
```

Или таблицы будут созданы автоматически при первом подключении.

## Сборка проекта

### Способ 1: Использование build.bat (рекомендуется)

```cmd
build.bat
```

### Способ 2: Ручная сборка

```cmd
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

## Запуск приложения

### После сборки с Visual Studio:
```cmd
build\Release\HospitalManagement.exe
```

### После сборки с MinGW:
```cmd
build\HospitalManagement.exe
```

## Использование

1. **Подключение к базе данных:**
   - При запуске приложения выберите "Файл" → "Подключиться к БД..."
   - Введите параметры подключения:
     - Хост: `localhost`
     - База данных: `hospital_db`
     - Пользователь: `hospital_user`
     - Пароль: `hospital123`
     - Порт: `5432`

2. **Тестовые данные (опционально):**
   - Загрузите тестовые данные: `psql -U hospital_user -d hospital_db -f database\sample_data.sql`

3. **Работа с пациентами:**
   - Перейдите на вкладку "Пациенты"
   - Нажмите "Добавить" для создания нового пациента
   - Выберите пациента и нажмите "Редактировать" или "Удалить"

4. **Работа с врачами:**
   - Перейдите на вкладку "Врачи"
   - Добавляйте, редактируйте и удаляйте врачей

5. **Записи на приём:**
   - Перейдите на вкладку "Записи на приём"
   - Нажмите "Добавить" для создания новой записи
   - Выберите пациента, врача, дату и время, укажите причину визита

6. **История посещений:**
   - Перейдите на вкладку "История посещений"
   - Нажмите "Добавить историю" для создания новой записи
   - Выберите пациента и врача из списков
   - Введите диагноз, лечение и примечания
   - Нажмите "Просмотр истории пациента" для просмотра полной истории выбранного пациента

## Структура проекта

```
hospital/
├── CMakeLists.txt          # Файл конфигурации CMake
├── README.md                # Документация
├── WINDOWS_SETUP.md        # Подробная инструкция для Windows
├── build.bat               # Скрипт сборки (Windows)
├── include/                # Заголовочные файлы
│   ├── domain/            # Доменные модели
│   │   ├── Patient.h
│   │   ├── Doctor.h
│   │   ├── Appointment.h
│   │   └── VisitHistory.h
│   ├── repositories/      # Репозитории (Clean Architecture)
│   │   ├── DatabaseConnection.h
│   │   ├── IPatientRepository.h
│   │   ├── IDoctorRepository.h
│   │   ├── IAppointmentRepository.h
│   │   ├── IVisitHistoryRepository.h
│   │   ├── PatientRepository.h
│   │   ├── DoctorRepository.h
│   │   ├── AppointmentRepository.h
│   │   ├── VisitHistoryRepository.h
│   │   ├── AppointmentDto.h
│   │   └── VisitHistoryDto.h
│   ├── MainWindow.h
│   ├── PatientDialog.h
│   └── AppointmentDialog.h
├── src/                    # Исходные файлы
│   ├── domain/            # Доменные модели
│   │   ├── Patient.cpp
│   │   ├── Doctor.cpp
│   │   ├── Appointment.cpp
│   │   └── VisitHistory.cpp
│   ├── repositories/      # Репозитории
│   │   ├── DatabaseConnection.cpp
│   │   ├── PatientRepository.cpp
│   │   ├── DoctorRepository.cpp
│   │   ├── AppointmentRepository.cpp
│   │   └── VisitHistoryRepository.cpp
│   ├── main.cpp
│   ├── MainWindow.cpp
│   ├── PatientDialog.cpp
│   └── AppointmentDialog.cpp
├── ui/                     # UI файлы Qt Designer
│   ├── MainWindow.ui
│   ├── PatientDialog.ui
│   └── AppointmentDialog.ui
└── database/               # SQL скрипты
    ├── init.sql
    └── sample_data.sql
```

## Решение проблем

### Ошибка подключения к БД
- Убедитесь, что PostgreSQL сервер запущен
- Проверьте правильность параметров подключения
- Убедитесь, что пользователь имеет права на базу данных

### Ошибки компиляции
- Проверьте, что все зависимости установлены
- Убедитесь, что используете C++17 компилятор
- Проверьте версию CMake: `cmake --version`
- Убедитесь, что переменная окружения `Qt6_DIR` установлена

### Qt не найден
- Проверьте переменную окружения `Qt6_DIR`
- Убедитесь, что путь к Qt6 правильный
- Перезапустите командную строку после установки переменной

### PostgreSQL не найден
- Добавьте PostgreSQL в PATH: `C:\Program Files\PostgreSQL\15\bin`
- Перезапустите командную строку

## Архитектура

Проект использует принципы **Clean Architecture** и **DDD (Domain-Driven Design)**:

- **Domain** - доменные модели (Patient, Doctor, Appointment, VisitHistory)
- **Repositories** - интерфейсы и реализации репозиториев для работы с БД
- **UI** - пользовательский интерфейс (MainWindow, диалоги)

## Лицензия

Этот проект создан в образовательных целях.

## Автор

Создано для управления больницей с использованием C++, Qt и PostgreSQL.
