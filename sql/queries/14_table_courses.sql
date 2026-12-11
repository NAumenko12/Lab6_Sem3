SELECT id         AS "ID",
       patient_id AS "ID пациента",
       doctor_id  AS "ID врача",
       diagnosis  AS "Диагноз",
       start_date AS "Начало",
       end_date   AS "Конец"
FROM courses
ORDER BY id;
