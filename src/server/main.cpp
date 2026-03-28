#include "../../include/server.h"
#include "../../include/version.h"

using boost::asio::ip::tcp;

int main() {
  try {
    std::cout << PROJECT_NAME << " - "
            << VERSION_FULL << "("
            << VERSION << ")" << std::endl;
    std::cout << "================================" << std::endl;

    boost::asio::io_context io;
    tcp::acceptor acceptor(io, tcp::endpoint(tcp::v4(), 12345));

    std::cout << "Server started on port 12345\n";

    while (true) {
      auto socket = std::make_shared<tcp::socket>(io);
      acceptor.accept(*socket);
      
      std::thread([socket]() {
        bool nickname_accepted = false;
        
        while (!nickname_accepted) {
          char name_buf[50];
          size_t name_length;
          
          try { name_length = socket->read_some(boost::asio::buffer(name_buf)); }
          catch (...) { return; }
          
          std::string nickname(name_buf, name_length);
          nickname.erase(remove(nickname.begin(), nickname.end(), '\n'), nickname.end());
          nickname.erase(remove(nickname.begin(), nickname.end(), '\r'), nickname.end());
          
          if (nickname.empty()) {
            std::string error = "[Server]: Empty nickname, try again\n";
            boost::asio::write(*socket, boost::asio::buffer(error));
            continue;
          }
          
          if (is_nickname_taken(nickname)) {
            std::string error = "[Server]: Nickname already taken, try again\n";
            boost::asio::write(*socket, boost::asio::buffer(error));
            continue;
          }
          
          nickname_accepted = true;
          
          Client client{ socket, nickname };
          {
            std::lock_guard<std::mutex> lock(clients_mutex);
            clients.push_back(client);
          }
          
          std::string welcome = "[Server]: Welcome, " + nickname + ", to the chat\n";
          boost::asio::write(*socket, boost::asio::buffer(welcome));
          
          std::cout << nickname << " - connected!\n";
          std::string join_message = "[Server]: " + nickname + " has joined the chat.\n";
          broadcast_message(join_message);
          
          std::thread(handle_client, client).detach();
        }
      }).detach();
    }
  }
  catch (std::exception& e) {
    std::cout << "Error: " << e.what() << std::endl;
  }
}