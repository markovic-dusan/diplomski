CC = aarch64-linux-gnu-gcc

CXX = g++

CFLAGS = -fPIC #poziciono nezavisan dll, jedan dll na sve, nema realokacije
LDFLAGS = -shared #DLL

CAN_INTERFACE = canModule/interface
CAN_SOURCE = canModule/source
CAN_DAEMON = canModule/canDaemon
USER_APP = userApplication/

TARGET = libdispatcher.so
SOURCES = $(CAN_SOURCE)/Dispatcher.cpp $(CAN_SOURCE)/CanClient.cpp $(CAN_SOURCE)/AbstractFilteringEngine.cpp
HEADERS = $(CAN_INTERFACE)/Dispatcher.hpp $(CAN_INTERFACE)/CanClient.hpp $(CAN_INTERFACE)/AbstractFilteringEngine.hpp $(CAN_INTERFACE)/CanTypes.hpp

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CFLAGS) $(LDFLAGS) -o $(TARGET) $(SOURCES)

PROGRAM = canDaemon
PROGRAM_SOURCES = $(CAN_DAEMON)/CanDaemon.cpp

USER_PROGRAM = userApp
USER_APP_SOURCES = $(USER_APP)/application.cpp
TEST_PROGRAM = tests/canClientTest
FILTER_CONFIG_TEST = tests/filterConfigPolymorphismTest

$(USER_PROGRAM): $(USER_APP_SOURCES) $(TARGET)
	$(CXX) -o $(USER_PROGRAM) $(USER_APP_SOURCES) -L$(dir $(TARGET)) -ldispatcher -Wl,-rpath,'$$ORIGIN'

$(PROGRAM): $(PROGRAM_SOURCES) $(TARGET)
	$(CXX) -o $(PROGRAM) $(PROGRAM_SOURCES) -L$(dir $(TARGET)) -ldispatcher -Wl,-rpath,'$$ORIGIN'

$(TEST_PROGRAM): tests/CanClientTest.cpp $(SOURCES) $(HEADERS)
	$(CXX) -o $(TEST_PROGRAM) tests/CanClientTest.cpp $(CAN_SOURCE)/CanClient.cpp

$(FILTER_CONFIG_TEST): tests/FilterConfigPolymorphismTest.cpp $(CAN_INTERFACE)/CanTypes.hpp
	$(CXX) -o $(FILTER_CONFIG_TEST) tests/FilterConfigPolymorphismTest.cpp

test: $(TEST_PROGRAM) $(FILTER_CONFIG_TEST)
	$(TEST_PROGRAM)
	$(FILTER_CONFIG_TEST)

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
	rm -f $(TARGET) $(PROGRAM) $(USER_PROGRAM) $(TEST_PROGRAM) $(FILTER_CONFIG_TEST)
