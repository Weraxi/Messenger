#include "../include/client.h"
#include <algorithm>

std::string current_input = "";
std::mutex console_mutex;
std::atomic<bool> running(true);

void read_messages(boost::asio::ip::tcp::socket& socket, const std::string& MyNick) {
  try {
    char data[4096];
    boost::system::error_code error;
      
    while (running) {
      size_t length = socket.read_some(boost::asio::buffer(data), error);
      
      if (error == boost::asio::error::eof) break;
      if (error) continue;
      
      std::string raw_message(data, length);
      
      raw_message.erase(std::remove(raw_message.begin(), raw_message.end(), '\r'), raw_message.end());
      
      std::vector<std::string> messages;
      size_t pos = 0;
      size_t found;
      
      while ((found = raw_message.find('\n', pos)) != std::string::npos) {
        std::string msg = raw_message.substr(pos, found - pos);
        
        if (!msg.empty()) messages.push_back(msg);

        pos = found + 1;
      }

      if (pos < raw_message.length()) {
        std::string msg = raw_message.substr(pos);
        if (!msg.empty()) messages.push_back(msg);
      }
      
      for (const auto& msg : messages) {
        std::lock_guard<std::mutex> lock(console_mutex);
        
        std::string temp = current_input;
        
        std::cout << "\r" << std::string(100, ' ') << "\r";
        
        std::cout << msg << "\n";
        std::cout.flush();
        
        std::cout << "> " << temp;
        std::cout.flush();
        
        current_input = temp;
      }
    }
  }
  catch (...) {
    if (running) {
      std::lock_guard<std::mutex> lock(console_mutex);
      std::cout << "\nDisconnected from server\n";
    }
  }
}