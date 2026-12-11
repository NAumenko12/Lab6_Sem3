SELECT p.full_name  AS "Пациент",
       c.diagnosis  AS "Диагноз",
       c.start_date AS "Начало курса",
       d.full_name  AS "Лечащий врач"
FROM courses c
INNER JOIN patients p ON p.id = c.patient_id
INNER JOIN doctors d ON d.id = c.doctor_id
WHERE c.end_date IS NULL
ORDER BY c.start_date;
