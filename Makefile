.PHONY: all compile-debug run-tests clean install install-deps

# Nombre de la instalacion
NAME = stardew-valley

# Directorios de instalacion del usuario
BIN_DIR = $(HOME)/.local/bin
DATA_DIR = $(HOME)/.local/share/$(NAME)
CONFIG_DIR = $(HOME)/.config/$(NAME)

compile-debug:
	mkdir -p build/
	cmake -S . -B ./build -DCMAKE_BUILD_TYPE=Debug $(EXTRA_GENERATE)
	cmake --build  build/ $(EXTRA_COMPILE)

run-tests: compile-debug
	./build/taller_tests


# Instala las dependencias necesarias en Ubuntu
install-deps:
	sudo apt-get update
	sudo apt-get install -y build-essential cmake git pkg-config qtbase5-dev

# Instalacion completa
install: install-deps
	$(MAKE) compile-debug
	$(MAKE) run-tests
	mkdir -p $(BIN_DIR)
	mkdir -p $(DATA_DIR)/client
	mkdir -p $(DATA_DIR)/server
	mkdir -p $(CONFIG_DIR)

	# Copiar ejecutables
	install -m 755 build/taller_client $(BIN_DIR)/
	install -m 755 build/taller_server $(BIN_DIR)/
	install -m 755 build/taller_editor $(BIN_DIR)/

	# Copiar recursos del cliente
	cp -a client/Assets $(DATA_DIR)/client/

	# Copiar mapas y configuraciones del servidor
	cp -a server/configuracion $(CONFIG_DIR)/
	cp -a server/juego_modelo/mapas $(DATA_DIR)/server/

	@echo "Instalación finalizada."

# Limpieza
clean:
	rm -rf build/
