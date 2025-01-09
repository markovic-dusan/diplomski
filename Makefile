CC = aarch64-linux-gnu-gcc

CXX = g++

CFLAGS = -fPIC #poziciono nezavisan dll, jedan dll na sve, nema realokacije
LDFLAGS = -shared #DLL

CAN_INTERFACE = canModule/interface
CAN_SOURCE = canModule/source
CAN_DAEMON = canModule/canDaemon
USER_APP = userApplication/

TARGET = libdispatcher.so
SOURCES = $(CAN_SOURCE)/Dispatcher.cpp

$(TARGET): $(SOURCES)
	$(CXX) $(CFLAGS) $(LDFLAGS) -o $(TARGET) $(SOURCES)

PROGRAM = canDaemon
PROGRAM_SOURCES = $(CAN_DAEMON)/CanDaemon.cpp

USER_PROGRAM = userApp
USER_APP_SOURCES = $(USER_APP)/application.cpp

$(USER_PROGRAM): $(USER_APP_SOURCES)
	$(CXX) -o $(USER_PROGRAM) $(USER_APP_SOURCES)

$(PROGRAM): $(PROGRAM_SOURCES) $(TARGET)
	$(CXX) -o $(PROGRAM) $(PROGRAM_SOURCES) -L. -ldispatcher

all: $(TARGET) $(PROGRAM) $(USER_PROGRAM)
target: $(TARGET)
program: $(PROGRAM)
user: $(USER_PROGRAM)
cleanu:
	rm -f $(USER_PROGRAM)
cleant:
	rm -f $(TARGET)
cleanp:
	rm -f $(PROGRAM)
clean:
	rm -f $(TARGET) $(PROGRAM) $(USER_PROGRAM)
