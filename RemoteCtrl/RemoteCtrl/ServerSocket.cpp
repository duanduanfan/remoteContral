#include "pch.h"
#include "ServerSocket.h"

//CServerSocket server;

CServerSocket* CServerSocket::_instance = NULL;
CServerSocket::CHelper CServerSocket::_helper;
CServerSocket* pserver = CServerSocket::getInstance();