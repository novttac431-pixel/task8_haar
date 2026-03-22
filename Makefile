TARGET = haar.exe

SRC = haar.cpp

all:
	cl /EHsc $(SRC) /Fe:$(TARGET)

clean:
	del *.obj $(TARGET)