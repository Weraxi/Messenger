#include "../../include/client.h"
#include "../../include/version.h"

#pragma comment(lib, "winmm.lib")

int main() {
  std::cout << PROJECT_NAME << " - "
            << VERSION_FULL << "("
            << VERSION << ")" << std::endl;
  std::cout << "================================" << std::endl;

  boost::asio::io_context io;
    
  tcp::socket socket(io);
  socket.connect(tcp::endpoint(
    boost::asio::ip::make_address("127.0.0.1"), 12345
  ));
  
  std::cout << "Connected to server!\n";
  
  std::string NickName;
  while (true) {
    std::cout << "Enter your nickname: ";
    std::getline(std::cin, NickName);
    
    boost::asio::write(socket, boost::asio::buffer(NickName + '\n'));
    
    char buffer[1024];
    size_t len = socket.read_some(boost::asio::buffer(buffer));
    std::string response(buffer, len);
    
    std::cout << response;
    
    if (response.find("Welcome") != std::string::npos) break;
  }
  
  std::thread reader(read_messages, ref(socket), NickName);
  
  std::cout << "> ";
  std::cout.flush();
  
  while (running) {
    if (_kbhit()) {
      char ch = _getch();
      
      if (ch == '\r' || ch == '\n') {
        if (!input_buffer.empty()) {
          send_message(socket, input_buffer);
          
          input_buffer.clear();
          
          std::lock_guard<std::mutex> lock(console_mutex);
          std::cout << "\r" << std::string(100, ' ') << "\r";
          std::cout << "> ";
          std::cout.flush();
        }
        else {
          std::lock_guard<std::mutex> lock(console_mutex);
          std::cout << "\r> ";
          std::cout.flush();
        }
      }
      else if (ch == 8 || ch == 127) {
        if (!input_buffer.empty()) {
          input_buffer.pop_back();
          
          std::lock_guard<std::mutex> lock(console_mutex);
          std::cout << "\r" << std::string(100, ' ') << "\r";
          std::cout << "> " << input_buffer;
          std::cout.flush();
        }
      }
      else if (ch >= 32 && ch <= 126) {
        input_buffer += ch;
        
        std::lock_guard<std::mutex> lock(console_mutex);
        std::cout << ch;
        std::cout.flush();
      }
    }
    
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  }
  
  socket.close();
  reader.join();
  return 0;
}