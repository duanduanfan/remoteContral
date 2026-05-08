#pragma once
#include "pch.h"
#include "framework.h"


class CServerSocket
{
public:
	static CServerSocket* getInstance() {
		if (!_instance) {
			_instance = new CServerSocket;
		}
		return _instance;
	}

	BOOL InitSocket()
	{
		if (_serv_sock < 0) {
			return FALSE;
		}

		sockaddr_in serv_addr;
		memset(&serv_addr, 0, sizeof(serv_addr));
		serv_addr.sin_family = AF_INET;
		serv_addr.sin_port = htons(8888);
		serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

		// 绑定
		if (bind(_serv_sock, (sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
			return FALSE;
		}

		if (listen(_serv_sock, 1) < 0) {
			return FALSE;
		}

		return TRUE;
	}

	BOOL AcceptClient() {
		sockaddr_in clien_addr;
		int clien_len = sizeof(clien_addr);
		_clien_sock = accept(_serv_sock, (sockaddr*)&clien_addr, &clien_len);
		if (_clien_sock < 0) {
			return FALSE;
		}

		return TRUE;
	}

	int DealCommand() {
		char buffer[1024];
		while (true) {
			int len = recv(_clien_sock, buffer, sizeof(buffer), 0);
			if (len <= 0) {
				return -1;
			}
			// TODO: 处理命令
		}
	}

	bool Send(const char* pData, int nSize) {
		if (send(_clien_sock, pData, nSize, 0) <= 0) {
			return FALSE;
		}
		return TRUE;
	}
private:
	SOCKET _serv_sock;
	SOCKET _clien_sock;
	CServerSocket(const CServerSocket& ss): _serv_sock(ss._serv_sock), _clien_sock(ss._clien_sock) {}
	CServerSocket& operator= (const CServerSocket&) {}
	CServerSocket() {
		if (!InitSockEnv()) {
			MessageBox(NULL, _T("无法初始化套接字环境，请检查网络设置！"),
				_T("初始化错误"), MB_OK | MB_ICONERROR);
			exit(0);
		}
		_clien_sock = INVALID_SOCKET;
		_serv_sock = socket(PF_INET, SOCK_STREAM, 0);
	}
	~CServerSocket() {
		closesocket(_serv_sock);
		WSACleanup();
	}
	BOOL InitSockEnv() {
		// 在Windows环境下需要初始化套接字环境，不能直接使用套接字
		WSADATA data;
		if (WSAStartup(MAKEWORD(1, 1), &data) != 0) {
			return FALSE;
		}
		return TRUE;
	}
	static void releaseInstance() {
		if (_instance) {
			delete _instance;
			_instance = NULL;
		}
	}
	static CServerSocket* _instance;
	class CHelper {
	public:
		CHelper() {
			CServerSocket::getInstance();
		}
		~CHelper() {
			CServerSocket::releaseInstance();
		}
	};
	static CHelper _helper;
};

//extern CServerSocket server;