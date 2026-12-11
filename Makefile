include .env

CXX = g++
CPPFLAGS = -include src/vector.cpp
CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic
PQXX = $(shell PKG_CONFIG_PATH=/opt/homebrew/opt/libpq/lib/pkgconfig pkg-config --cflags --libs libpqxx)

SOURCES = src/main.cpp src/env_file.cpp src/sql_file.cpp src/database.cpp \
          src/table_printer.cpp src/query.cpp src/menu.cpp

PSQL = psql -h $(DB_HOST) -p $(DB_PORT) -U $(DB_USER)

rehab: $(SOURCES)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ $(PQXX) -o $@

db:
	-PGPASSWORD=$(DB_PASSWORD) createdb -h $(DB_HOST) -p $(DB_PORT) -U $(DB_USER) $(DB_NAME)
	PGPASSWORD=$(DB_PASSWORD) $(PSQL) -d $(DB_NAME) -q -v ON_ERROR_STOP=1 -f sql/schema.sql -f sql/seed.sql

clean:
	rm -f rehab
