# Makefile for Load Balancer Project
# CSCE 412 - Project 3
# Author: Lucas Sauvage

CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

TARGET = loadbalancer

SRCS = main.cpp \
       LoadBalancer.cpp \
       WebServer.cpp \
       RequestQueue.cpp \
       IPBlocker.cpp

OBJS = $(SRCS:.cpp=.o)

# Default target: build the executable
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Compile each source file to an object file
main.o: main.cpp LoadBalancer.h
	$(CXX) $(CXXFLAGS) -c main.cpp

LoadBalancer.o: LoadBalancer.cpp LoadBalancer.h WebServer.h RequestQueue.h IPBlocker.h Request.h
	$(CXX) $(CXXFLAGS) -c LoadBalancer.cpp

WebServer.o: WebServer.cpp WebServer.h Request.h
	$(CXX) $(CXXFLAGS) -c WebServer.cpp

RequestQueue.o: RequestQueue.cpp RequestQueue.h Request.h
	$(CXX) $(CXXFLAGS) -c RequestQueue.cpp

IPBlocker.o: IPBlocker.cpp IPBlocker.h
	$(CXX) $(CXXFLAGS) -c IPBlocker.cpp

# Remove compiled files
clean:
	rm -f $(TARGET) $(OBJS) loadbalancer.log

# Run with default config
run: all
	./$(TARGET)

.PHONY: all clean run
