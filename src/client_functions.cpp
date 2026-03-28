#include "../include/client.h"

std::mutex console_mutex;
std::string input_buffer;
std::atomic<bool> running(true);

void read_messages(tcp::socket& socket, const std::string& MyNick) {
  try {
    while (running) {
      char data[1024];
      size_t length = socket.read_some(boost::asio::buffer(data));
      
      std::string message(data, length);

      std::lock_guard<std::mutex> lock(console_mutex);

      std::cout << "\r" << std::string(100, ' ') << "\r";
      
      if (message.find("[") != std::string::npos) {
        if (message.find("[" + MyNick + "]:") == 0) {
          message.replace(0, MyNick.size() + 2, "[You]");
        }
      }
      
      std::cout << message;
      if (message.back() != '\n') std::cout << std::endl;
      
      std::cout << "> " << input_buffer;
      std::cout.flush();
    }
  }
  catch (...) {
    std::lock_guard<std::mutex> lock(console_mutex);
    std::cout << "\nDisconnected from server\n";
    running = false;
  }
}

void send_message(tcp::socket& socket, const std::string& msg) {
  if (msg.empty()) return;
  boost::asio::write(socket, boost::asio::buffer(msg + "\n"));
}