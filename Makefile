MAKEFLAGS += --no-builtin-rules
.SUFFIXES:

CXX =g++
CXXFLAGS = -fopenmp -std=c++20 -Wall

CXXFLAGS += -O3 -fPIC
# CXXFLAGS += -ggdb3
# DEBUG = true

INCLUDE_PATHS = -I. -Ieigen-5.0.1
LDFLAGS = -L. -lraylib

SRCDIR = src
OBJDIR = obj

SOURCES = $(wildcard $(SRCDIR)/*.cpp)
HEADERS = $(wildcard $(SRCDIR)/*.hpp)
OBJECTS = $(addprefix $(OBJDIR)/, $(notdir $(SOURCES:.cpp=.o)))

EXECUTABLE = labo

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CXX) -o $@ $^ $(CXXFLAGS) $(INCLUDE_PATHS) $(LDFLAGS)

build: $(OBJECTS)
	$(CXX) -shared -o labo.so $^ $(CXXFLAGS) $(INCLUDE_PATHS) $(LDFLAGS)

$(OBJDIR):
	mkdir -p $(OBJDIR)

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp $(HEADERS) | $(OBJDIR)
	$(CXX) $(CXXFLAGS) $(INCLUDE_PATHS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(EXECUTABLE)

	rm -f labo.so

run: $(EXECUTABLE)
	./$(EXECUTABLE) -i

.PHONY: all clean