# Build:  make        Run: make run        Demo (no typing): make demo
CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

ifeq ($(OS),Windows_NT)
  TARGET = ambulance.exe
  RUN    = .\ambulance.exe
  RM     = del /Q
else
  TARGET = ambulance
  RUN    = ./ambulance
  RM     = rm -f
endif

all: $(TARGET)

$(TARGET): src/main.cpp src/graph.hpp src/algorithms.hpp src/dispatch.hpp src/dashboard.hpp
	$(CXX) $(CXXFLAGS) -o $(TARGET) src/main.cpp

run: $(TARGET)
	$(RUN) sample_input.txt

demo: $(TARGET)
	$(RUN) sample_input.txt --demo

clean:
	-$(RM) $(TARGET) dashboard.html analysis.html history.html report.md route_history.csv performance.csv
