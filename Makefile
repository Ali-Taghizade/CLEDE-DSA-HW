
TARGET := main

CXX := g++-16

SRC := \
	src/auditlog.cpp \
	src/packagebst.cpp \
	src/vehiclelist.cpp \
	src/routinequeue.cpp \
	src/emergencyheap.cpp \
	src/requeststore.cpp \
	src/graph.cpp \
	src/bonuses.cpp \
	src/dispatcher.cpp \
	src/parser.cpp \
	src/main.cpp

all:
	${CXX} ${SRC} -Iinclude/ -o ${TARGET}