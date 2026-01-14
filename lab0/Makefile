# Spécifie le compilateur C++ à utiliser
CXX = clang++-9

# Options de compilation (Warning all, et standard C++17)
CXXFLAGS = -Wall -Wextra -std=c++17

# Nom de l'exécutable que nous voulons créer
TARGET = test

# Fichiers sources
SRCS = test.cc

# Règle par défaut (celle exécutée quand on tape juste "make")
all: $(TARGET)

# Règle pour lier le programme
$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

# Règle pour nettoyer les fichiers compilés
clean:
	rm -f $(TARGET)
