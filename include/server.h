#ifndef SERVER_H
#define SERVER_H

#include <winsock2.h>
#include <windows.h>
#include <mmsystem.h>

#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <memory>
#include <mutex>
#include <boost/asio.hpp>

using boost::asio::ip::tcp;

struct Client {
  std::shared_ptr<tcp::socket> socket;
  std::string nickname;
};

extern std::vector<Client> clients;
extern std::mutex clients_mutex;

bool is_nickname_taken(const std::string& nickname);
void broadcast_message(const std::string& message);
void handle_client(Client client);

#endif