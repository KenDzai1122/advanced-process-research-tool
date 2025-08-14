# Cross-platform research tool build system
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I.

# Directories
SRCDIR = src
BUILDDIR = build
INJECTION_DIR = $(SRCDIR)/injection
STEALTH_DIR = $(SRCDIR)/stealth
UTILS_DIR = $(SRCDIR)/utils

# Source files (simplified for Linux compatibility)
SOURCES = $(SRCDIR)/main.cpp \
          $(INJECTION_DIR)/dll_injector.cpp

# Object files
OBJECTS = $(SOURCES:$(SRCDIR)/%.cpp=$(BUILDDIR)/%.o)

# Target executable
TARGET = $(BUILDDIR)/process_research_tool

.PHONY: all clean directories

all: directories $(TARGET)

directories:
	@mkdir -p $(BUILDDIR)
	@mkdir -p $(BUILDDIR)/injection
	@mkdir -p $(BUILDDIR)/stealth
	@mkdir -p $(BUILDDIR)/utils

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILDDIR)
