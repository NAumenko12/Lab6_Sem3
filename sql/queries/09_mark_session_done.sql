UPDATE sessions
SET is_done = TRUE
WHERE id = $1::INTEGER
RETURNING id AS "Сеанс", session_date AS "Дата", CASE WHEN is_done THEN 'да' ELSE 'нет' END AS "Проведён";
