DELETE FROM sessions
WHERE id = $1::INTEGER AND is_done = FALSE
RETURNING id AS "Сеанс", session_date AS "Дата";
