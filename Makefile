CC = gcc

# PostgreSQL configuration
PG_INCLUDE = C:/Program Files/PostgreSQL/18/include
PG_DLL = C:/Program Files/PostgreSQL/18/bin/libpq.dll

# Compiler flags
CFLAGS = -Wall -Wextra -Iinclude -I"$(PG_INCLUDE)"

# Source files
SRC = $(wildcard src/*.c)
# DB_SOURCE = database/db_connection.c database/migration.c
DB_SOURCE = database/db_connection.c database/migration.c database/transaction_repository.c


# Object files
OBJ = $(patsubst src/%.c,build/%.o,$(SRC))
# DB_OBJ = build/db_connection.o build/migration.o
DB_OBJ = build/db_connection.o build/migration.o build/transaction_repository.o



# Executable
TARGET = build/main.exe

.PHONY: all clean db-test db-run

all: $(TARGET)

# Link main application
$(TARGET): $(OBJ) $(DB_OBJ)
	$(CC) $(OBJ) $(DB_OBJ) -o $(TARGET) "$(PG_DLL)"

# Compile existing source files
build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

# Compile database files
build/%.o: database/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

# Create build folder
build:
	mkdir -p build

# Database connection test
db-test:
	$(CC) $(CFLAGS) tests/test_db_connection.c $(DB_SOURCE) -o test_db_connection.exe "$(PG_DLL)"

# Compile and run database test
db-run: db-test
	./test_db_connection.exe

# Clean generated files
clean:
	-del /Q build\*.o build\main.exe test_db_connection.exe 2>NUL
	