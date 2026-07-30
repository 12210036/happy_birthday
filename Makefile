C++ = g++
FILE = main.cpp
TARGET = juego
# Regla por defecto que se ejecuta al escribir "make"
all:
	$(C++) main.cpp -o $(TARGET) -lraylib

# Cómo compilar el programa
run:
	./$(TARGET)

# Limpiar los archivos generados
clean:
	rm -f $(TARGET)

reset:
	$(C++) main.cpp -o $(TARGET) -lraylib && ./$(TARGET)
