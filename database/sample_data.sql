-- Тестовые данные для системы управления больницей
-- Этот скрипт добавляет примеры пациентов, врачей, записей и истории посещений

-- Очистка существующих данных (опционально, закомментировано)
-- TRUNCATE TABLE visit_history CASCADE;
-- TRUNCATE TABLE appointments CASCADE;
-- TRUNCATE TABLE patients CASCADE;
-- TRUNCATE TABLE doctors CASCADE;

-- Добавление врачей
INSERT INTO doctors (name, specialization) VALUES
('Иванов Иван Иванович', 'Терапевт'),
('Петрова Мария Сергеевна', 'Хирург'),
('Сидоров Петр Александрович', 'Кардиолог'),
('Козлова Анна Викторовна', 'Невролог'),
('Смирнов Дмитрий Олегович', 'Офтальмолог')
ON CONFLICT DO NOTHING;

-- Добавление пациентов
INSERT INTO patients (name, birth_date, phone, address) VALUES
('Соколов Алексей Петрович', '1985-03-15', '+7 (999) 123-45-67', 'г. Москва, ул. Ленина, д. 10, кв. 25'),
('Волкова Елена Сергеевна', '1992-07-22', '+7 (999) 234-56-78', 'г. Москва, пр. Мира, д. 5, кв. 12'),
('Новиков Михаил Александрович', '1978-11-30', '+7 (999) 345-67-89', 'г. Москва, ул. Пушкина, д. 20, кв. 8'),
('Морозова Ольга Игоревна', '1995-05-18', '+7 (999) 456-78-90', 'г. Москва, ул. Гагарина, д. 15, кв. 33'),
('Лебедев Сергей Владимирович', '1989-09-05', '+7 (999) 567-89-01', 'г. Москва, ул. Чехова, д. 7, кв. 19'),
('Федорова Татьяна Николаевна', '1983-12-14', '+7 (999) 678-90-12', 'г. Москва, ул. Толстого, д. 12, кв. 44'),
('Кузнецов Андрей Борисович', '1991-02-28', '+7 (999) 789-01-23', 'г. Москва, ул. Достоевского, д. 9, кв. 16'),
('Орлова Наталья Викторовна', '1987-06-10', '+7 (999) 890-12-34', 'г. Москва, ул. Тургенева, д. 18, кв. 27')
ON CONFLICT DO NOTHING;

-- Добавление записей на приём
-- Все записи будут в будущем (после сегодняшней даты)
-- Получаем ID врачей и пациентов для создания связей
INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE + INTERVAL '1 day' + TIME '10:00:00',
    'Плановый осмотр, жалобы на головную боль'
FROM patients p, doctors d
WHERE p.name = 'Соколов Алексей Петрович' AND d.name = 'Иванов Иван Иванович'
ON CONFLICT DO NOTHING;

INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE + INTERVAL '1 day' + TIME '14:30:00',
    'Консультация перед операцией'
FROM patients p, doctors d
WHERE p.name = 'Волкова Елена Сергеевна' AND d.name = 'Петрова Мария Сергеевна'
ON CONFLICT DO NOTHING;

INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE + INTERVAL '2 days' + TIME '09:15:00',
    'Проверка работы сердца, ЭКГ'
FROM patients p, doctors d
WHERE p.name = 'Новиков Михаил Александрович' AND d.name = 'Сидоров Петр Александрович'
ON CONFLICT DO NOTHING;

INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE + INTERVAL '2 days' + TIME '11:00:00',
    'Головокружение, консультация невролога'
FROM patients p, doctors d
WHERE p.name = 'Морозова Ольга Игоревна' AND d.name = 'Козлова Анна Викторовна'
ON CONFLICT DO NOTHING;

INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE + INTERVAL '3 days' + TIME '15:45:00',
    'Проверка зрения, подбор очков'
FROM patients p, doctors d
WHERE p.name = 'Лебедев Сергей Владимирович' AND d.name = 'Смирнов Дмитрий Олегович'
ON CONFLICT DO NOTHING;

INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE + INTERVAL '3 days' + TIME '10:30:00',
    'Профилактический осмотр'
FROM patients p, doctors d
WHERE p.name = 'Федорова Татьяна Николаевна' AND d.name = 'Иванов Иван Иванович'
ON CONFLICT DO NOTHING;

INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE + INTERVAL '4 days' + TIME '13:00:00',
    'Повторный приём после операции'
FROM patients p, doctors d
WHERE p.name = 'Волкова Елена Сергеевна' AND d.name = 'Петрова Мария Сергеевна'
ON CONFLICT DO NOTHING;

INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE + INTERVAL '5 days' + TIME '16:20:00',
    'Консультация кардиолога, боли в груди'
FROM patients p, doctors d
WHERE p.name = 'Кузнецов Андрей Борисович' AND d.name = 'Сидоров Петр Александрович'
ON CONFLICT DO NOTHING;

INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE + INTERVAL '6 days' + TIME '09:00:00',
    'Мигрень, консультация невролога'
FROM patients p, doctors d
WHERE p.name = 'Орлова Наталья Викторовна' AND d.name = 'Козлова Анна Викторовна'
ON CONFLICT DO NOTHING;

INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE + INTERVAL '7 days' + TIME '14:00:00',
    'Плановый осмотр'
FROM patients p, doctors d
WHERE p.name = 'Соколов Алексей Петрович' AND d.name = 'Иванов Иван Иванович'
ON CONFLICT DO NOTHING;

-- Добавление истории посещений
-- Создаём несколько записей в прошлом для истории (недавние посещения)
-- Эти записи будут иметь даты в прошлом, но не слишком далёком

-- Сначала создадим несколько записей на приём в прошлом для истории
INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE - INTERVAL '5 days' + TIME '10:00:00',
    'Плановый осмотр'
FROM patients p, doctors d
WHERE p.name = 'Соколов Алексей Петрович' AND d.name = 'Иванов Иван Иванович'
  AND NOT EXISTS (
    SELECT 1 FROM appointments a2 
    WHERE a2.patient_id = p.id 
    AND a2.doctor_id = d.id 
    AND a2.appointment_date = CURRENT_DATE - INTERVAL '5 days' + TIME '10:00:00'
  )
LIMIT 1;

INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE - INTERVAL '3 days' + TIME '14:30:00',
    'Консультация'
FROM patients p, doctors d
WHERE p.name = 'Волкова Елена Сергеевна' AND d.name = 'Петрова Мария Сергеевна'
  AND NOT EXISTS (
    SELECT 1 FROM appointments a2 
    WHERE a2.patient_id = p.id 
    AND a2.doctor_id = d.id 
    AND a2.appointment_date = CURRENT_DATE - INTERVAL '3 days' + TIME '14:30:00'
  )
LIMIT 1;

INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE - INTERVAL '7 days' + TIME '09:15:00',
    'Проверка'
FROM patients p, doctors d
WHERE p.name = 'Новиков Михаил Александрович' AND d.name = 'Сидоров Петр Александрович'
  AND NOT EXISTS (
    SELECT 1 FROM appointments a2 
    WHERE a2.patient_id = p.id 
    AND a2.doctor_id = d.id 
    AND a2.appointment_date = CURRENT_DATE - INTERVAL '7 days' + TIME '09:15:00'
  )
LIMIT 1;

INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE - INTERVAL '4 days' + TIME '11:00:00',
    'Консультация'
FROM patients p, doctors d
WHERE p.name = 'Морозова Ольга Игоревна' AND d.name = 'Козлова Анна Викторовна'
  AND NOT EXISTS (
    SELECT 1 FROM appointments a2 
    WHERE a2.patient_id = p.id 
    AND a2.doctor_id = d.id 
    AND a2.appointment_date = CURRENT_DATE - INTERVAL '4 days' + TIME '11:00:00'
  )
LIMIT 1;

INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE - INTERVAL '6 days' + TIME '15:45:00',
    'Осмотр'
FROM patients p, doctors d
WHERE p.name = 'Лебедев Сергей Владимирович' AND d.name = 'Смирнов Дмитрий Олегович'
  AND NOT EXISTS (
    SELECT 1 FROM appointments a2 
    WHERE a2.patient_id = p.id 
    AND a2.doctor_id = d.id 
    AND a2.appointment_date = CURRENT_DATE - INTERVAL '6 days' + TIME '15:45:00'
  )
LIMIT 1;

INSERT INTO appointments (patient_id, doctor_id, appointment_date, reason)
SELECT 
    p.id,
    d.id,
    CURRENT_DATE - INTERVAL '2 days' + TIME '10:30:00',
    'Профилактический осмотр'
FROM patients p, doctors d
WHERE p.name = 'Федорова Татьяна Николаевна' AND d.name = 'Иванов Иван Иванович'
  AND NOT EXISTS (
    SELECT 1 FROM appointments a2 
    WHERE a2.patient_id = p.id 
    AND a2.doctor_id = d.id 
    AND a2.appointment_date = CURRENT_DATE - INTERVAL '2 days' + TIME '10:30:00'
  )
LIMIT 1;

-- Теперь добавляем историю посещений для этих записей в прошлом
INSERT INTO visit_history (appointment_id, diagnosis, treatment, notes)
SELECT 
    a.id,
    'Гипертония, начальная стадия',
    'Назначены гипотензивные препараты. Рекомендована диета с ограничением соли.',
    'Пациент направлен на дополнительные анализы. Повторный приём через месяц.'
FROM appointments a
JOIN patients p ON a.patient_id = p.id
JOIN doctors d ON a.doctor_id = d.id
WHERE p.name = 'Соколов Алексей Петрович' 
  AND d.name = 'Иванов Иван Иванович'
  AND a.appointment_date::date = CURRENT_DATE - INTERVAL '5 days'
LIMIT 1
ON CONFLICT DO NOTHING;

INSERT INTO visit_history (appointment_id, diagnosis, treatment, notes)
SELECT 
    a.id,
    'Холецистит, требуется операция',
    'Назначена лапароскопическая холецистэктомия. Подготовка к операции.',
    'Пациентка согласна на операцию. Запланирована на следующую неделю.'
FROM appointments a
JOIN patients p ON a.patient_id = p.id
JOIN doctors d ON a.doctor_id = d.id
WHERE p.name = 'Волкова Елена Сергеевна' 
  AND d.name = 'Петрова Мария Сергеевна'
  AND a.appointment_date::date = CURRENT_DATE - INTERVAL '3 days'
LIMIT 1
ON CONFLICT DO NOTHING;

INSERT INTO visit_history (appointment_id, diagnosis, treatment, notes)
SELECT 
    a.id,
    'Аритмия, экстрасистолия',
    'Назначен курс антиаритмических препаратов. Рекомендован контроль ЭКГ через 2 недели.',
    'Пациенту рекомендовано снизить физические нагрузки и избегать стрессов.'
FROM appointments a
JOIN patients p ON a.patient_id = p.id
JOIN doctors d ON a.doctor_id = d.id
WHERE p.name = 'Новиков Михаил Александрович' 
  AND d.name = 'Сидоров Петр Александрович'
  AND a.appointment_date::date = CURRENT_DATE - INTERVAL '7 days'
LIMIT 1
ON CONFLICT DO NOTHING;

INSERT INTO visit_history (appointment_id, diagnosis, treatment, notes)
SELECT 
    a.id,
    'Вертебробазилярная недостаточность',
    'Назначены сосудистые препараты и ноотропы. Рекомендована лечебная физкультура.',
    'Пациентке рекомендован курс массажа и физиотерапии.'
FROM appointments a
JOIN patients p ON a.patient_id = p.id
JOIN doctors d ON a.doctor_id = d.id
WHERE p.name = 'Морозова Ольга Игоревна' 
  AND d.name = 'Козлова Анна Викторовна'
  AND a.appointment_date::date = CURRENT_DATE - INTERVAL '4 days'
LIMIT 1
ON CONFLICT DO NOTHING;

INSERT INTO visit_history (appointment_id, diagnosis, treatment, notes)
SELECT 
    a.id,
    'Миопия средней степени',
    'Подобраны очки для постоянного ношения. Рекомендованы упражнения для глаз.',
    'Пациенту выписан рецепт на очки: OD -2.5, OS -2.75.'
FROM appointments a
JOIN patients p ON a.patient_id = p.id
JOIN doctors d ON a.doctor_id = d.id
WHERE p.name = 'Лебедев Сергей Владимирович' 
  AND d.name = 'Смирнов Дмитрий Олегович'
  AND a.appointment_date::date = CURRENT_DATE - INTERVAL '6 days'
LIMIT 1
ON CONFLICT DO NOTHING;

INSERT INTO visit_history (appointment_id, diagnosis, treatment, notes)
SELECT 
    a.id,
    'Здоров, профилактический осмотр',
    'Общее состояние удовлетворительное. Рекомендовано продолжить ведение здорового образа жизни.',
    'Пациентка направлена на плановые анализы крови и мочи.'
FROM appointments a
JOIN patients p ON a.patient_id = p.id
JOIN doctors d ON a.doctor_id = d.id
WHERE p.name = 'Федорова Татьяна Николаевна' 
  AND d.name = 'Иванов Иван Иванович'
  AND a.appointment_date::date = CURRENT_DATE - INTERVAL '2 days'
LIMIT 1
ON CONFLICT DO NOTHING;

-- Статистика для проверки
-- После загрузки данных можно проверить:
-- SELECT COUNT(*) FROM patients;  -- должно быть 8
-- SELECT COUNT(*) FROM doctors;    -- должно быть 5
-- SELECT COUNT(*) FROM appointments; -- должно быть 10
-- SELECT COUNT(*) FROM visit_history; -- должно быть 6

