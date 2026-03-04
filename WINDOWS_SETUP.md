# Инструкция по запуску на Windows

## Требования

### Необходимое ПО:
1. **CMake** (версия 3.16 или выше)
   - Скачать: https://cmake.org/download/
   - При установке выберите "Add CMake to system PATH"

2. **Qt6** (Core, Widgets, Sql)
   - Скачать: https://www.qt.io/download-qt-installer
   - Выберите компоненты:
     - Qt 6.5.0 (или новее)
     - MSVC 2019 64-bit (или MinGW)
   - После установки установите переменную окружения:
     ```
     Qt6_DIR=C:\Qt\6.5.0\msvc2019_64\lib\cmake\Qt6
     ```
     (путь может отличаться в зависимости от версии и компилятора)

3. **PostgreSQL**
   - Скачать: https://www.postgresql.org/download/windows/
   - При установке запомните пароль для пользователя postgres
   - Добавьте PostgreSQL в PATH (обычно: `C:\Program Files\PostgreSQL\15\bin`)

4. **Компилятор C++**
   - **Вариант 1:** Visual Studio 2022 (Community Edition бесплатна)
     - Скачать: https://visualstudio.microsoft.com/downloads/
     - Установите компонент "Desktop development with C++"
   - **Вариант 2:** MinGW-w64
     - Скачать: https://www.mingw-w64.org/downloads/
     - Или через MSYS2: https://www.msys2.org/

## Установка зависимостей

### 1. Установка CMake
1. Скачайте установщик с https://cmake.org/download/
2. Запустите установщик
3. При установке выберите "Add CMake to system PATH"
4. Проверьте установку: откройте командную строку и выполните:
   ```cmd
   cmake --version
   ```

### 2. Установка Qt6
1. Скачайте Qt Online Installer с https://www.qt.io/download-qt-installer
2. Запустите установщик и создайте/войдите в аккаунт Qt
3. Выберите компоненты:
   - Qt 6.5.0 (или новее)
   - MSVC 2019 64-bit (если используете Visual Studio) или MinGW
4. После установки установите переменную окружения:
   - Откройте "Система" → "Дополнительные параметры системы" → "Переменные среды"
   - Добавьте новую системную переменную:
     - Имя: `Qt6_DIR`
     - Значение: `C:\Qt\6.5.0\msvc2019_64\lib\cmake\Qt6` (путь может отличаться)

### 3. Установка PostgreSQL
1. Скачайте установщик с https://www.postgresql.org/download/windows/
2. Запустите установщик
3. При установке:
   - Запомните пароль для пользователя postgres
   - Выберите порт (по умолчанию 5432)
   - Добавьте PostgreSQL в PATH при установке
4. Проверьте установку:
   ```cmd
   psql --version
   ```

### 4. Установка компилятора

#### Вариант A: Visual Studio 2022
1. Скачайте Visual Studio 2022 Community с https://visualstudio.microsoft.com/downloads/
2. При установке выберите рабочую нагрузку "Desktop development with C++"
3. Убедитесь, что выбран компонент "MSVC v143 - VS 2022 C++ x64/x86 build tools"

#### Вариант B: MinGW-w64
1. Скачайте MSYS2 с https://www.msys2.org/
2. Установите MSYS2
3. Откройте MSYS2 и выполните:
   ```bash
   pacman -S mingw-w64-x86_64-gcc
   pacman -S mingw-w64-x86_64-cmake
   pacman -S mingw-w64-x86_64-make
   ```
4. Добавьте `C:\msys64\mingw64\bin` в PATH

## Настройка базы данных

### 1. Создание базы данных
Откройте командную строку и выполните:

```cmd
psql -U postgres
```

Введите пароль, который вы установили при установке PostgreSQL.

В psql выполните:

```sql
CREATE DATABASE hospital_db;
CREATE USER hospital_user WITH PASSWORD 'hospital123';
GRANT ALL PRIVILEGES ON DATABASE hospital_db TO hospital_user;
\q
```

### 2. Инициализация таблиц (опционально)
```cmd
psql -U hospital_user -d hospital_db -f database\init.sql
```

Или таблицы будут созданы автоматически при первом подключении в приложении.

## Сборка проекта

### Способ 1: Использование build.bat (рекомендуется)

1. Откройте командную строку (cmd) или PowerShell в директории проекта
2. Выполните:
   ```cmd
   build.bat
   ```

### Способ 2: Ручная сборка

1. Откройте командную строку в директории проекта
2. Создайте директорию для сборки:
   ```cmd
   mkdir build
   cd build
   ```
3. Настройте CMake:
   ```cmd
   cmake .. -G "Visual Studio 17 2022" -A x64
   ```
   Или для MinGW:
   ```cmd
   cmake .. -G "MinGW Makefiles"
   ```
4. Соберите проект:
   ```cmd
   cmake --build . --config Release
   ```
   Или для MinGW:
   ```cmd
   mingw32-make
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

## Использование приложения

1. **Подключение к базе данных:**
   - При запуске приложения выберите "Файл" → "Подключиться к БД..."
   - Введите параметры подключения:
     - Хост: `localhost`
     - База данных: `hospital_db`
     - Пользователь: `hospital_user`
     - Пароль: `hospital123`
     - Порт: `5432`

2. **Работа с приложением:**
   - Управление пациентами, врачами, записями на приём
   - Добавление истории посещений с выбором врача и пациента
   - Просмотр истории посещений

## Решение проблем

### Ошибка: CMake не найден
- Убедитесь, что CMake установлен и добавлен в PATH
- Перезапустите командную строку после установки

### Ошибка: Qt6 не найден
- Проверьте переменную окружения `Qt6_DIR`
- Убедитесь, что путь к Qt6 правильный
- Перезапустите командную строку после установки переменной

### Ошибка: PostgreSQL не найден
- Добавьте PostgreSQL в PATH:
  - `C:\Program Files\PostgreSQL\15\bin` (версия может отличаться)
- Перезапустите командную строку

### Ошибка компиляции
- Убедитесь, что все зависимости установлены
- Проверьте версию CMake: `cmake --version`
- Убедитесь, что используете правильный генератор для вашего компилятора

### Ошибка подключения к БД
- Убедитесь, что PostgreSQL сервер запущен
- Проверьте правильность параметров подключения
- Убедитесь, что пользователь имеет права на базу данных

## Альтернативный способ: Использование Qt Creator

1. Установите Qt Creator (входит в установку Qt)
2. Откройте Qt Creator
3. Выберите "File" → "Open File or Project"
4. Выберите файл `CMakeLists.txt` в корне проекта
5. Нажмите "Configure Project"
6. Нажмите кнопку "Build" (молоток) или F7
7. Нажмите кнопку "Run" (зелёная стрелка) или Ctrl+R

