cmake_minimum_required(VERSION 3.16)
project(HospitalManagement VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Поиск Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Charts Sql)

# Поиск PostgreSQL
find_package(PostgreSQL REQUIRED)

# Включение автоматической обработки MOC, UIC, RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Исходные файлы
set(SOURCES
    src/main.cpp
    src/DatabaseManager.cpp
    src/Patient.cpp
    src/Doctor.cpp
    src/Appointment.cpp
    src/VisitHistory.cpp
    src/MainWindow.cpp
    src/PatientDialog.cpp
    src/AppointmentDialog.cpp
    src/StatisticsWidget.cpp
)

# Заголовочные файлы
set(HEADERS
    include/DatabaseManager.h
    include/Patient.h
    include/Doctor.h
    include/Appointment.h
    include/VisitHistory.h
    include/MainWindow.h
    include/PatientDialog.h
    include/AppointmentDialog.h
    include/StatisticsWidget.h
)

# UI файлы
set(UI_FILES
    ui/MainWindow.ui
    ui/PatientDialog.ui
    ui/AppointmentDialog.ui
    ui/StatisticsWidget.ui
)

# Создание исполняемого файла
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} ${UI_FILES})

# Подключение библиотек
target_link_libraries(${PROJECT_NAME}
    Qt6::Core
    Qt6::Widgets
    Qt6::Charts
    Qt6::Sql
    ${PostgreSQL_LIBRARIES}
)

# Включение директорий
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${PostgreSQL_INCLUDE_DIRS}
)

