# --- Variáveis de Compilação ---
# Define o compilador a ser usado
CXX = g++

# Define as flags de compilação:
# -Wall e -Wextra: Ativam quase todos os avisos do compilador (boa prática)
# -std=c++11: Define o padrão do C++ (ajuste se necessário)
# -g: inclui símbolo de depuração (para usar com o gdb)
CXXFLAGS = -Wall -g -std=c++11 -I../include

# Define as flags de lincagem (para bibliotecas externas, se houver)
LDFLAGS =

# --- Variáveis de Diretorio ---

# Define caminhos relativos à localização do Makefile (em test/)
SRC_DIR = ../src
INCLUDE_DIR = ../include
BUILD_DIR = ../build
OBJ_DIR = $(BUILD_DIR)/obj
BIN_DIR = $(BUILD_DIR)/bin


# --- Variáveis de Arquivos ---
# Encontra automaticamente todos os arquivos .cpp no diretório src
# Estes são os arquivos de "biblioteca" 
SRCS_LIB = $(wildcard $(SRC_DIR)/*.cpp)

# Define os arquivos .cpp em "test/" que contêm a função main()
SRC_MAIN_SERVER = main_server.cpp
#SRC_MAIN_CLIENT = main_cli.cpp

# Gera os nomes dos arquivos-objeto correspondentes, que serão colocados em $(OBJ_DIR)
# Usa "patsubst" (pattern substitution) para mapear de um diretório para outro
OBJS_LIB = $(patsubst &(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS_LIB))
OBJ_MAIN_SERVER = $(patsubst %.cpp, $(OBJ_DIR)/%.o, $(SRC_MAIN_SERVER))
OBJ_MAIN_CLIENT = $(patsubst %.cpp, $(OBJ_DIR)/%.o, $(SRC_MAIN_CLIENT))


#Nomes dos executáveis finais
EXEC_SERVER = $(BIN_DIR)/server_app
EXEC_CLIENT = $(BIN_DIR)/client_app

# --- Regras (Targets) ---

# A regra ".PHONY" declara alvos que não são nomes de arquivos.
# "all" e "clean" são ações, não arquivos que serão criados.
.PHONY: all run clean

# A primeira regra é padrão. "make" sem argumentos executará "make all".
all: $(BUILD_DIR) $(BIN_DIR) $(OBJ_DIR) $(EXEC_SERVER) 
#$(EXEC_CLIENT)


# Regra depende do diretório de binários para existir
# A barra vertical | indica uma "dependência de ordem apenas".
# Isso garante que o diretório seja criado antes da lincagem,
# mas não força uma nova lincagem se apenas o diretório for alterado
$(EXEC_SERVER) : $(OBJ_MAIN_SERVER) $(OBJS_LIB) | $(BIN_DIR) $(OBJ_DIR)
	@echo "Lincando para criar o executável do servidor..."
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# Regra paea criar o executável do cliente.
# Ele depende do seu arquivo-objeto.
#$(EXEC_CLIENT) : $(OBJ_MAIN_CLIENT) $(OBJS_LIB) | $(BIN_DIR) $(OBJ_DIR)
#	@echo "Lincando para criar o executável do cliente..."
#	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)


# --- Regras de Compilação

# Regra para compilar os fontes da "biblioteca" (de ../src/*.cpp para ../build/obj/*.o)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@echo "Compilando (lib) $< -> $@"
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Regra para compilar os fontes principais (de ../test/*.cpp para ../build/obj/*.o)
$(OBJ_DIR)/%.o: %.cpp
	@echo "Compilando (main) $< -> $@"
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Regra para criar o direótio de binários.
# "mkdir -p" cria o diretório e não dá erro se ele já existir.
$(BUILD_DIR):
	@echo "criando diretório $(BUILD_DIR)..."
	@mkdir -p $@

$(BIN_DIR):
	@echo "criando diretório $(BIN_DIR)..."
	@mkdir -p $@

$(OBJ_DIR):
	@echo "criando diretório $(OBJ_DIR)..."
	@mkdir -p $@

run:
	$(EXEC_SERVER)

# Regra de limpeza: remove todos os arquivos gerados.
clean:
		@echo "Limpando diretório de build... "
		rm -rf $(BUILD_DIR)

