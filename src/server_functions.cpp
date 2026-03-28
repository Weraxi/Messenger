#include "../include/server.h"

std::vector<Client> clients;
std::mutex clients_mutex;

bool is_nickname_taken(const std::string& nickname) {
  std::lock_guard<std::mutex> lock(clients_mutex);

  for (auto& c : clients) if (c.nickname == nickname) return true;
  return false;
} 

void broadcast_message(const std::string& message) {
  std::lock_guard<std::mutex> lock(clients_mutex);
  
  for (auto it = clients.begin(); it != clients.end();) {
    try {
      boost::asio::write(*it->socket, boost::asio::buffer(message));
      ++it;
    }
    catch (...) {
      it = clients.erase(it);
    }
  }
}

void handle_client(Client client) {
  try {
    while (true) {
      char data[1024];
      size_t length = client.socket->read_some(boost::asio::buffer(data));

      std::string message(data, length);   
      while (!message.empty() && (message.back() == '\n' || message.back() == '\r'))
        message.pop_back();
        if (message.empty()) continue;
        
        std::string formatted = "[" + client.nickname + "]: " + message;
        std::cout << formatted << '\n';
        
        broadcast_message(formatted + "\n");
    }
  }
  catch (...) {
    std::cout << client.nickname << " - disconnected\n";

    std::string leave_message = "[Server]: " + client.nickname + " has left the chat.\n";

    broadcast_message(leave_message + "\n");

    std::lock_guard<std::mutex> lock(clients_mutex);
    clients.erase(
      std::remove_if(clients.begin(), clients.end(),
        [&](const Client& c) { return c.socket == client.socket; }),
      clients.end()
    );
  }
}