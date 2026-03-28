#include "../../include/client.h"
#include "../../include/version.h"

#pragma comment(lib, "winmm.lib")

extern std::string current_input;
extern std::mutex console_mutex;
extern std::atomic<bool> running;

int main() {
  std::cout << PROJECT_NAME << " - "
            << VERSION_FULL << "("
            << VERSION << ")" << std::endl;
  std::cout << "================================" << std::endl;

  boost::asio::io_context io;
  boost::asio::ip::tcp::socket socket(io);
  
  try {
    socket.connect(boost::asio::ip::tcp::endpoint(
      boost::asio::ip::make_address("127.0.0.1"), 12345
    ));
  }
  catch (std::exception& e) {
    std::cout << "Connection error: " << e.what() << std::endl;
    return 1;
  }
  
  std::cout << "Connected to server!\n";
  
  std::string NickName;
  bool nickname_accepted = false;
  
  while (!nickname_accepted) {
    std::cout << "Enter your nickname: ";
    std::cout.flush();
    
    std::getline(std::cin, NickName);
    
    boost::asio::write(socket, boost::asio::buffer(NickName + '\n'));
    
    char buffer[1024];
    boost::system::error_code ec;
    size_t len = socket.read_some(boost::asio::buffer(buffer), ec);
    
    if (ec) {
      std::cout << "Error reading response. Try again.\n";
      continue;
    }
    
    std::string response(buffer, len);
    
    response.erase(std::remove(response.begin(), response.end(), '\r'), response.end());
    response.erase(std::remove(response.begin(), response.end(), '\n'), response.end());
    
    if (response.find("Welcome") != std::string::npos) {
      std::cout << response << "\n";
      nickname_accepted = true;
    }
    else std::cout << response << "\n";
  }
  
  running = true;
  std::thread receiver(read_messages, std::ref(socket), NickName);
  
  std::string message;
  while (true) {
    {
      std::lock_guard<std::mutex> lock(console_mutex);
      std::cout << "> ";
      std::cout.flush();
    }
    
    std::getline(std::cin, message);
    if (message == "/quit") break;
    
    if (!message.empty()) {
      boost::asio::write(socket, boost::asio::buffer(message + "\n"));
      current_input = "";
      
      {
        std::lock_guard<std::mutex> lock(console_mutex);
        std::cout << "\r" << std::string(100, ' ') << "\r";
        std::cout.flush();
      }
    }
  }
  
  running = false;
  socket.close();
  receiver.join();
  return 0;
}