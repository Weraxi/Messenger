#ifndef CLIENT_H
#define CLIENT_H

#include <winsock2.h>
#include <windows.h>
#include <mmsystem.h>

#include <iostream>
#include <string>
#include <thread>
#include <mutex>
#include <atomic>
#include <boost/asio.hpp>
#include <conio.h>

using boost::asio::ip::tcp;

extern std::mutex console_mutex;
extern std::string input_buffer;
extern std::atomic<bool> running;

void read_messages(tcp::socket& socket, const std::string& MyNick);
void send_message(tcp::socket& socket, const std::string& msg);

#endif