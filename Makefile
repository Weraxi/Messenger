CXX = g++
CXXFLAGS = -I include -I /c/cpplibs/boost_1_90_0 -static
LDFLAGS = -lws2_32 -lwinmm -static-libgcc -static-libstdc++ -static
BIN_DIR = assembly

# Client
CLIENT_SRCS = src/client/main.cpp src/client_functions.cpp

# Server
SERVER_SRCS = src/server/main.cpp src/server_functions.cpp

all: client server

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

client: $(BIN_DIR)/client.exe

server: $(BIN_DIR)/server.exe

$(BIN_DIR)/client.exe: $(CLIENT_SRCS) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(CLIENT_SRCS) $(LDFLAGS) -o $(BIN_DIR)/client.exe

$(BIN_DIR)/server.exe: $(SERVER_SRCS) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(SERVER_SRCS) $(LDFLAGS) -o $(BIN_DIR)/server.exe

clean:
	rm -f $(BIN_DIR)/*.exe
	@echo "Cleaned!"

.PHONY: all client server clean