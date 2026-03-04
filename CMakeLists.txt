cmake_minimum_required(VERSION 3.16)
project(HospitalManagement VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Поиск Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Sql)

# Поиск PostgreSQL
find_package(PostgreSQL REQUIRED)

# Включение автоматической обработки MOC, UIC, RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Исходные файлы
set(SOURCES
    src/main.cpp
    src/repositories/DatabaseConnection.cpp
    src/repositories/PatientRepository.cpp
    src/repositories/DoctorRepository.cpp
    src/repositories/AppointmentRepository.cpp
    src/repositories/VisitHistoryRepository.cpp
    src/domain/Patient.cpp
    src/domain/Doctor.cpp
    src/domain/Appointment.cpp
    src/domain/VisitHistory.cpp
    src/MainWindow.cpp
    src/PatientDialog.cpp
    src/AppointmentDialog.cpp
)

# Заголовочные файлы
set(HEADERS
    include/repositories/DatabaseConnection.h
    include/repositories/IPatientRepository.h
    include/repositories/IDoctorRepository.h
    include/repositories/IAppointmentRepository.h
    include/repositories/IVisitHistoryRepository.h
    include/repositories/PatientRepository.h
    include/repositories/DoctorRepository.h
    include/repositories/AppointmentRepository.h
    include/repositories/VisitHistoryRepository.h
    include/repositories/AppointmentDto.h
    include/repositories/VisitHistoryDto.h
    include/domain/Patient.h
    include/domain/Doctor.h
    include/domain/Appointment.h
    include/domain/VisitHistory.h
    include/MainWindow.h
    include/PatientDialog.h
    include/AppointmentDialog.h
)

# UI файлы
set(UI_FILES
    ui/MainWindow.ui
    ui/PatientDialog.ui
    ui/AppointmentDialog.ui
)

# Создание исполняемого файла
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} ${UI_FILES})

# Подключение библиотек
target_link_libraries(${PROJECT_NAME}
    Qt6::Core
    Qt6::Widgets
    Qt6::Sql
    ${PostgreSQL_LIBRARIES}
)

# Включение директорий
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${PostgreSQL_INCLUDE_DIRS}
)

