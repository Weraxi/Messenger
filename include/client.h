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

using boost::asio::ip::tcp;

void read_messages(tcp::socket& socket, const std::string& MyNick);

#endif