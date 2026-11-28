# Compilador y banderas
CC = gcc
CFLAGS = -Wall -Wextra -std=c99

# Archivos fuente
SCANNER_SRC = Scanner.c
PARSER_SRC = parser.c
SCANNER_TEST = ScannerTest.c
PARSER_TEST = ParserTest.c
HEADERS = Scanner.h parser.h

# Ejecutables
SCANNER_BIN = ScannerTest.exe
PARSER_BIN = Parser.exe

# Archivo de prueba
TEST_FILE = prueba.c

# Compila y ejecuta el scanner con su test
scanner: $(SCANNER_SRC) $(SCANNER_TEST) $(HEADERS)
	@echo "Compilando Scanner..."
	$(CC) $(CFLAGS) $(SCANNER_SRC) $(SCANNER_TEST) -o $(SCANNER_BIN)
	@echo "Ejecutando prueba del Scanner:"
	./$(SCANNER_BIN) < $(TEST_FILE)

# Compila y ejecuta el parser completo
parser: $(PARSER_SRC) $(SCANNER_SRC) $(PARSER_TEST) $(HEADERS)
	@echo "Compilando Parser..."
	$(CC) $(CFLAGS) $(PARSER_SRC) $(SCANNER_SRC) $(PARSER_TEST) -o $(PARSER_BIN)
	@echo "Ejecutando prueba del Parser:"
	./$(PARSER_BIN) < $(TEST_FILE)

# Limpieza de ejecutables
clean:
	@echo "Limpiando archivos compilados..."
	rm -f $(SCANNER_BIN) $(PARSER_BIN)
