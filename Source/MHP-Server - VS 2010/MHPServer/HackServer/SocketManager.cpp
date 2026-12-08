// SocketManager.cpp: implementation of the CSocketManager class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SocketManager.h"
#include "ClientManager.h"
#include "HackServerProtocol.h"
#include "IpManager.h"
#include "Util.h"

// --- Flood detection ---
#include <unordered_map>
#include <string>

#define FLOOD_MAX_CONNECTIONS  10
#define FLOOD_WINDOW_MS        5000
static const char* FLOOD_BLOCK_PORTS = "55901,55991,44405";

static std::unordered_map<std::string, std::pair<int,DWORD>> g_FloodMap;
static CRITICAL_SECTION g_FloodCS;

CSocketManager gSocketManager;
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSocketManager::CSocketManager() // OK
{
	this->m_listen = INVALID_SOCKET;

	this->m_CompletionPort = 0;

	this->m_port = 0;

	this->m_ServerAcceptThread = 0;

	for(int n=0;n < MAX_SERVER_WORKER_THREAD;n++)
	{
		this->m_ServerWorkerThread[n] = 0;
	}

	this->m_ServerWorkerThreadCount = 0;

	this->m_ServerQueueSemaphore = 0;

	this->m_ServerQueueThread = 0;
}

CSocketManager::~CSocketManager() // OK
{
	this->Clean();
}

bool CSocketManager::Start(WORD port) // OK
{
	this->m_port = port;

	if(this->CreateListenSocket() == 0)
	{
		this->Clean();
		return 0;
	}

	if(this->CreateCompletionPort() == 0)
	{
		this->Clean();
		return 0;
	}

	if(this->CreateAcceptThread() == 0)
	{
		this->Clean();
		return 0;
	}

	if(this->CreateWorkerThread() == 0)
	{
		this->Clean();
		return 0;
	}

	if(this->CreateServerQueue() == 0)
	{
		this->Clean();
		return 0;
	}

	LogAdd(LOG_BLACK,u8"[\u7f51\u7edc\u670d\u52a1] \u5df2\u542f\u52a8\uff0c\u7aef\u53e3 [%d]",this->m_port);
	return 1;
}

void CSocketManager::Clean() // OK
{
	if(this->m_ServerQueueThread != 0)
	{
		TerminateThread(this->m_ServerQueueThread,0);
		CloseHandle(this->m_ServerQueueThread);
		this->m_ServerQueueThread = 0;
	}

	if(this->m_ServerQueueSemaphore != 0)
	{
		CloseHandle(this->m_ServerQueueSemaphore);
		this->m_ServerQueueSemaphore = 0;
	}

	this->m_ServerQueue.ClearQueue();

	for(DWORD n=0;n < MAX_SERVER_WORKER_THREAD;n++)
	{
		if(this->m_ServerWorkerThread[n] != 0)
		{
			TerminateThread(this->m_ServerWorkerThread[n],0);
			CloseHandle(this->m_ServerWorkerThread[n]);
			this->m_ServerWorkerThread[n] = 0;
		}
	}

	if(this->m_ServerAcceptThread != 0)
	{
		TerminateThread(this->m_ServerAcceptThread,0);
		CloseHandle(this->m_ServerAcceptThread);
		this->m_ServerAcceptThread = 0;
	}

	if(this->m_CompletionPort != 0)
	{
		CloseHandle(this->m_CompletionPort);
		this->m_CompletionPort = 0;
	}

	if(this->m_listen != INVALID_SOCKET)
	{
		closesocket(this->m_listen);
		this->m_listen = INVALID_SOCKET;
	}
}

bool CSocketManager::CreateListenSocket() // OK
{
	if((this->m_listen=WSASocket(AF_INET,SOCK_STREAM,0,0,0,WSA_FLAG_OVERLAPPED)) == INVALID_SOCKET)
	{
		LogAdd(LOG_RED,"[SocketManager] WSASocket() falló con el error: %d",WSAGetLastError());
		return 0;
	}

	SOCKADDR_IN SocketAddr;

	SocketAddr.sin_family = AF_INET;
	SocketAddr.sin_addr.s_addr = htonl(0);
	SocketAddr.sin_port = htons(this->m_port);

	if(bind(this->m_listen,(sockaddr*)&SocketAddr,sizeof(SocketAddr)) == SOCKET_ERROR)
	{
		LogAdd(LOG_RED,"[SocketManager] bind() falló con el error: %d",WSAGetLastError());
		return 0;
	}

	if(listen(this->m_listen, SOMAXCONN) == SOCKET_ERROR)
	{
		LogAdd(LOG_RED,"[SocketManager] listening() falló con el error: %d",WSAGetLastError());
		return 0;
	}
	
	return 1;
}

bool CSocketManager::CreateCompletionPort() // OK
{
	SOCKET socket = ::socket(AF_INET,SOCK_STREAM,IPPROTO_IP);

	if(socket == INVALID_SOCKET) 
	{
		LogAdd(LOG_RED,"[SocketManager] socket() falló con el error: %d",WSAGetLastError());
		return 0;
	}

	if((this->m_CompletionPort=CreateIoCompletionPort((HANDLE)socket,0,0,0)) == 0)
	{
		LogAdd(LOG_RED,"[SocketManager] CreateIoCompletionPort() falló con el error: %d",GetLastError());
		closesocket(socket);
		return 0;
	}

	closesocket(socket);
	return 1;
}

bool CSocketManager::CreateAcceptThread() // OK
{
	if((this->m_ServerAcceptThread=CreateThread(0,0,(LPTHREAD_START_ROUTINE)this->ServerAcceptThread,this,0,0)) == 0)
	{
		LogAdd(LOG_RED,"[SocketManager] CreateThread() falló con el error: %d",GetLastError());
		return 0;
	}

	if(SetThreadPriority(this->m_ServerAcceptThread,THREAD_PRIORITY_HIGHEST) == 0)
	{
		LogAdd(LOG_RED,"[SocketManager] SetThreadPriority() falló con el error: %d",GetLastError());
		return 0;
	}

	return 1;
}

bool CSocketManager::CreateWorkerThread() // OK
{
	SYSTEM_INFO SystemInfo;

	GetSystemInfo(&SystemInfo);

	this->m_ServerWorkerThreadCount = ((SystemInfo.dwNumberOfProcessors>MAX_SERVER_WORKER_THREAD)?MAX_SERVER_WORKER_THREAD:SystemInfo.dwNumberOfProcessors);

	for(DWORD n=0;n < this->m_ServerWorkerThreadCount;n++)
	{
		if((this->m_ServerWorkerThread[n]=CreateThread(0,0,(LPTHREAD_START_ROUTINE)this->ServerWorkerThread,this,0,0)) == 0)
		{
			LogAdd(LOG_RED,"[SocketManager] CreateThread() falló con el error: %d",GetLastError());
			return 0;
		}

		if(SetThreadPriority(this->m_ServerWorkerThread[n],THREAD_PRIORITY_HIGHEST) == 0)
		{
			LogAdd(LOG_RED,"[SocketManager] SetThreadPriority() falló con el error: %d",GetLastError());
			return 0;
		}
	}

	return 1;
}

bool CSocketManager::CreateServerQueue() // OK
{
	if((this->m_ServerQueueSemaphore=CreateSemaphore(0,0,MAX_QUEUE_SIZE,0)) == 0)
	{
		LogAdd(LOG_RED,"[SocketManager] CreateSemaphore() falló con el error: %d",GetLastError());
		return 0;
	}

	if((this->m_ServerQueueThread=CreateThread(0,0,(LPTHREAD_START_ROUTINE)this->ServerQueueThread,this,0,0)) == 0)
	{
		LogAdd(LOG_RED,"[SocketManager] CreateThread() falló con el error: %d",GetLastError());
		return 0;
	}

	if(SetThreadPriority(this->m_ServerQueueThread,THREAD_PRIORITY_HIGHEST) == 0)
	{
		LogAdd(LOG_RED,"[SocketManager] SetThreadPriority() falló con el error: %d",GetLastError());
		return 0;
	}

	return 1;
}

DWORD getDwordFromBytes(BYTE* b)
{
	return (b[0]) | (b[1] << 8) | (b[2] << 16) | (b[3] << 24);
}

bool CSocketManager::DataRecv(int index,IO_MAIN_BUFFER* lpIoBuffer) // OK
{
	if(lpIoBuffer->size < 4)
	{
		return 1;
	}

	BYTE* lpMsg = lpIoBuffer->buff;

	int count=0,size=0;
	BYTE header,head;

	while(true)
	{
		if(lpMsg[count] == 0xC1)
		{
			header = lpMsg[count];
			size = lpMsg[count+1];
			head = lpMsg[count+3];
		}
		else if (lpMsg[count] == 0xC3)
		{
			header = lpMsg[count];
			//size = (DWORD)&lpMsg[count + 1];//MAKEWORD(lpMsg[count + 2], lpMsg[count + 1]);
			size = getDwordFromBytes(&lpMsg[count + 1]);
			//size = MAKELONG(MAKEWORD(lpMsg[count + 4], lpMsg[count + 3]), MAKEWORD(lpMsg[count + 2], lpMsg[count + 1]));
			head = lpMsg[count + 6];
		}
		else if (lpMsg[count] == 0xC2)
		{
			header = lpMsg[count];
			size = MAKEWORD(lpMsg[count + 2], lpMsg[count + 1]);
			head = lpMsg[count + 4];
		}
		else
		{
			LogAdd(LOG_RED,"[SocketManager] Error de encabezado de protocolo (Índice: %d, Encabezado: %x)",index,lpMsg[count]);
			return 0;
		}

		if(size < 4 || size > MAX_MAIN_PACKET_SIZE)
		{
			LogAdd(LOG_RED,"[SocketManager] Error de tamaño del protocolo (Índice: %d, Encabezado: %x, Tamaño: %d, Cabezal: %x)",index,header,size,head);
			return 0;
		}

		if(size <= lpIoBuffer->size)
		{
			if(header == 0xC1)
			{
				PacketDecryptData(&lpMsg[count+3],(size-3),lpMsg[count+2]);
				head = lpMsg[count+3];
			}
			else if (header == 0xC3)
			{
				PacketDecryptData(&lpMsg[count + 6], (size - 6), lpMsg[count + 5]);
				head = lpMsg[count + 6];
			}
			else
			{
				PacketDecryptData(&lpMsg[count+4],(size-4),lpMsg[count+3]);
				head = lpMsg[count+4];
			}

			static QUEUE_INFO QueueInfo;

			QueueInfo.index = index;

			QueueInfo.head = head;

			memcpy(QueueInfo.buff,&lpMsg[count],size);

			QueueInfo.size = size;

			if(this->m_ServerQueue.AddToQueue(&QueueInfo) != 0)
			{
				ReleaseSemaphore(this->m_ServerQueueSemaphore,1,0);
			}

			count += size;

			lpIoBuffer->size -= size;

			if(lpIoBuffer->size <= 0)
			{
				break;
			}
		}
		else
		{
			if(count > 0 && lpIoBuffer->size > 0 && lpIoBuffer->size <= (MAX_MAIN_PACKET_SIZE-count))
			{
				memmove(lpMsg,&lpMsg[count],lpIoBuffer->size);
			}

			break;
		}
	}

	return 1;
}

bool CSocketManager::DataSend(int index,BYTE* lpMsg,int size) // OK
{
	this->m_critical.lock();

	if(CLIENT_RANGE(index) == 0)
	{
		this->m_critical.unlock();
		return 0;
	}

	CClientManager* lpClientManager = &gClientManager[index];

	if(lpClientManager->CheckState() == 0)
	{
		this->m_critical.unlock();
		return 0;
	}

	BYTE send[MAX_MAIN_PACKET_SIZE];

	memcpy(send,lpMsg,size);

	if(send[0] == 0xC1)
	{
		PacketEncryptData(&send[3],(size-3),send[2]);
	}
	else if (send[0] == 0xC3)
	{
		PacketEncryptData(&send[6], (size - 6), send[3]);
	}
	else
	{
		PacketEncryptData(&send[4],(size-4),send[3]);
	}

	if(size > MAX_MAIN_PACKET_SIZE)
	{
		LogAdd(LOG_RED,"[SocketManager] Tamaño máximo de mensaje (Tipo: 1, Índice: %d, Tamaño: %d)",index,size);
		this->m_critical.unlock();
		return 0;
	}

	IO_SEND_CONTEXT* lpIoContext = lpClientManager->m_IoSendContext;

	if(lpIoContext->IoSize > 0)
	{
		if((lpIoContext->IoSideBuffer.size+size) > MAX_SIDE_PACKET_SIZE)
		{
			LogAdd(LOG_RED,"[SocketManager] Tamaño máximo de mensaje (Tipo: 2, Índice: %d, Tamaño: %d)",index,(lpIoContext->IoSideBuffer.size+size));
			this->Disconnect(index);
			this->m_critical.unlock();
			return 0;
		}

		memcpy(&lpIoContext->IoSideBuffer.buff[lpIoContext->IoSideBuffer.size],send,size);
		lpIoContext->IoSideBuffer.size += size;
		this->m_critical.unlock();
		return 1;
	}

	memcpy(&lpIoContext->IoMainBuffer.buff[lpIoContext->IoSize],send,size);

	lpIoContext->IoSize += size;

	lpIoContext->wsabuf.buf = (char*)lpIoContext->IoMainBuffer.buff;

	lpIoContext->wsabuf.len = lpIoContext->IoSize;

	lpIoContext->IoMainBuffer.size = 0;

	lpIoContext->IoType = IO_SEND;

	DWORD SendSize=0,Flags=0;
	
	if(WSASend(lpClientManager->m_socket,&lpIoContext->wsabuf,1,&SendSize,Flags,&lpIoContext->overlapped,0) == SOCKET_ERROR)
	{
		if(WSAGetLastError() != WSA_IO_PENDING)
		{
			LogAdd(LOG_RED,"[SocketManager] WSASend() falló con el error: %d",WSAGetLastError());
			this->Disconnect(index);
			this->m_critical.unlock();
			return 0;
		}
	}

	this->m_critical.unlock();
	return 1;
}

void CSocketManager::Disconnect(int index) // OK
{
	this->m_critical.lock();

	if(CLIENT_RANGE(index) == 0)
	{
		this->m_critical.unlock();
		return;
	}

	CClientManager* lpClientManager = &gClientManager[index];

	if(lpClientManager->CheckState() == 0)
	{
		this->m_critical.unlock();
		return;
	}

	if(closesocket(lpClientManager->m_socket) == SOCKET_ERROR && WSAGetLastError() != WSAENOTSOCK)
	{
		LogAdd(LOG_RED,"[SocketManager] closesocket() falló con el error: %d",WSAGetLastError());
		this->m_critical.unlock();
		return;
	}

	lpClientManager->DelClient();

	this->m_critical.unlock();
}

void CSocketManager::OnRecv(int index,DWORD IoSize,IO_RECV_CONTEXT* lpIoContext) // OK
{
	this->m_critical.lock();

	if(CLIENT_RANGE(index) == 0)
	{
		this->m_critical.unlock();
		return;
	}

	if(IoSize == 0)
	{
		this->Disconnect(index);
		this->m_critical.unlock();
		return;
	}

	CClientManager* lpClientManager = &gClientManager[index];

	lpIoContext->IoMainBuffer.size += IoSize;

	if(this->DataRecv(index,&lpIoContext->IoMainBuffer) == 0)
	{
		this->Disconnect(index);
		this->m_critical.unlock();
		return;
	}

	lpIoContext->wsabuf.buf = (char*)&lpIoContext->IoMainBuffer.buff[lpIoContext->IoMainBuffer.size];

	lpIoContext->wsabuf.len = MAX_MAIN_PACKET_SIZE-lpIoContext->IoMainBuffer.size;

	lpIoContext->IoType = IO_RECV;

	DWORD RecvSize=0,Flags=0;

	if(WSARecv(lpClientManager->m_socket,&lpIoContext->wsabuf,1,&RecvSize,&Flags,&lpIoContext->overlapped,0) == SOCKET_ERROR)
	{
		if(WSAGetLastError() != WSA_IO_PENDING)
		{
			LogAdd(LOG_RED,"[SocketManager] WSARecv() falló con el error: %d",WSAGetLastError());
			this->Disconnect(index);
			this->m_critical.unlock();
			return;
		}
	}

	this->m_critical.unlock();
}

void CSocketManager::OnSend(int index,DWORD IoSize,IO_SEND_CONTEXT* lpIoContext) // OK
{
	this->m_critical.lock();

	if(CLIENT_RANGE(index) == 0)
	{
		this->m_critical.unlock();
		return;
	}

	if(IoSize == 0)
	{
		this->Disconnect(index);
		this->m_critical.unlock();
		return;
	}

	CClientManager* lpClientManager = &gClientManager[index];

	lpIoContext->IoMainBuffer.size += IoSize;

	if(lpIoContext->IoMainBuffer.size >= lpIoContext->IoSize)
	{
		if(lpIoContext->IoSideBuffer.size <= 0)
		{
			lpIoContext->IoSize = 0;
			this->m_critical.unlock();
			return;
		}

		if(lpIoContext->IoSideBuffer.size > MAX_MAIN_PACKET_SIZE)
		{
			memcpy(lpIoContext->IoMainBuffer.buff,lpIoContext->IoSideBuffer.buff,MAX_MAIN_PACKET_SIZE);

			lpIoContext->wsabuf.buf = (char*)lpIoContext->IoMainBuffer.buff;

			lpIoContext->wsabuf.len = MAX_MAIN_PACKET_SIZE;

			lpIoContext->IoType = IO_SEND;

			lpIoContext->IoSize = MAX_MAIN_PACKET_SIZE;

			lpIoContext->IoMainBuffer.size = 0;

			memmove(lpIoContext->IoSideBuffer.buff,&lpIoContext->IoSideBuffer.buff[MAX_MAIN_PACKET_SIZE],(lpIoContext->IoSideBuffer.size-MAX_MAIN_PACKET_SIZE));

			lpIoContext->IoSideBuffer.size = lpIoContext->IoSideBuffer.size-MAX_MAIN_PACKET_SIZE;
		}
		else
		{
			memcpy(lpIoContext->IoMainBuffer.buff,lpIoContext->IoSideBuffer.buff,lpIoContext->IoSideBuffer.size);

			lpIoContext->wsabuf.buf = (char*)lpIoContext->IoMainBuffer.buff;

			lpIoContext->wsabuf.len = lpIoContext->IoSideBuffer.size;

			lpIoContext->IoType = IO_SEND;

			lpIoContext->IoSize = lpIoContext->IoSideBuffer.size;

			lpIoContext->IoMainBuffer.size = 0;

			lpIoContext->IoSideBuffer.size = 0;
		}
	}
	else
	{
		lpIoContext->wsabuf.buf = (char*)&lpIoContext->IoMainBuffer.buff[lpIoContext->IoMainBuffer.size];

		lpIoContext->wsabuf.len = lpIoContext->IoSize-lpIoContext->IoMainBuffer.size;

		lpIoContext->IoType = IO_SEND;
	}

	DWORD SendSize=0,Flags=0;

	if(WSASend(lpClientManager->m_socket,&lpIoContext->wsabuf,1,&SendSize,Flags,&lpIoContext->overlapped,0) == SOCKET_ERROR)
	{
		if(WSAGetLastError() != WSA_IO_PENDING)
		{
			LogAdd(LOG_RED,"[SocketManager] WSASend() falló con el error: %d",WSAGetLastError());
			this->Disconnect(index);
			this->m_critical.unlock();
			return;
		}
	}

	this->m_critical.unlock();
}

// ---- ORDEM CORRETA: BlockIpInFirewall primeiro, FirewallBlockThread segundo ----

static void BlockIpInFirewall(const char* ip)
{
	char ruleName[128];
	sprintf_s(ruleName, sizeof(ruleName), "FLOOD_BLOCK_%s", ip);

	// Verifica se a regra já existe para não duplicar
	char checkCmd[512];
	sprintf_s(checkCmd, sizeof(checkCmd),
		"netsh advfirewall firewall show rule name=\"%s\" > nul 2>&1",
		ruleName);

	if(system(checkCmd) == 0)
	{
		return;
	}

	// Uma única regra bloqueando todas as portas de uma vez
	char addCmd[620];
	sprintf_s(addCmd, sizeof(addCmd),
		"netsh advfirewall firewall add rule "
		"name=\"%s\" "
		"protocol=TCP "
		"dir=in "
		"remoteip=%s "
		"localport=%s "
		"action=block",
		ruleName, ip, FLOOD_BLOCK_PORTS);

	STARTUPINFOA si = { sizeof(si) };
	si.dwFlags = STARTF_USESHOWWINDOW;
	si.wShowWindow = SW_HIDE;
	PROCESS_INFORMATION pi = {};

	char full[700];
	sprintf_s(full, sizeof(full), "cmd.exe /C %s", addCmd);

	if(CreateProcessA(NULL, full, NULL, NULL, FALSE,
		CREATE_NO_WINDOW, NULL, NULL, &si, &pi))
	{
		WaitForSingleObject(pi.hProcess, 3000);
		CloseHandle(pi.hProcess);
		CloseHandle(pi.hThread);
		LogAdd(LOG_RED, "[FloodBlock] IP bloqueado no firewall: %s portas [%s] (2 min)",
			ip, FLOOD_BLOCK_PORTS);
	}
	else
	{
		LogAdd(LOG_RED, "[FloodBlock] Falhou ao bloquear IP: %s (erro: %d)",
			ip, GetLastError());
		return;
	}

	// Aguarda 2 minutos e remove a regra
	Sleep(120000);

	char delCmd[300];
	sprintf_s(delCmd, sizeof(delCmd),
		"netsh advfirewall firewall delete rule name=\"%s\"",
		ruleName);

	STARTUPINFOA si2 = { sizeof(si2) };
	si2.dwFlags = STARTF_USESHOWWINDOW;
	si2.wShowWindow = SW_HIDE;
	PROCESS_INFORMATION pi2 = {};

	char full2[400];
	sprintf_s(full2, sizeof(full2), "cmd.exe /C %s", delCmd);

	if(CreateProcessA(NULL, full2, NULL, NULL, FALSE,
		CREATE_NO_WINDOW, NULL, NULL, &si2, &pi2))
	{
		WaitForSingleObject(pi2.hProcess, 3000);
		CloseHandle(pi2.hProcess);
		CloseHandle(pi2.hThread);
		LogAdd(LOG_RED, "[FloodBlock] IP desbloqueado automaticamente: %s portas [%s]",
			ip, FLOOD_BLOCK_PORTS);
	}
}

DWORD WINAPI FirewallBlockThread(LPVOID param)
{
	char* ip = (char*)param;
	BlockIpInFirewall(ip);
	delete[] ip;
	return 0;
}

int CALLBACK CSocketManager::ServerAcceptCondition(IN LPWSABUF lpCallerId,IN LPWSABUF lpCallerData,IN OUT LPQOS lpSQOS,IN OUT LPQOS lpGQOS,IN LPWSABUF lpCalleeId,OUT LPWSABUF lpCalleeData,OUT GROUP FAR* g,CSocketManager* lpSocketManager)
{
	SOCKADDR_IN* SocketAddr = (SOCKADDR_IN*)lpCallerId->buf;
	char* ip = inet_ntoa(SocketAddr->sin_addr);

	// --- Flood detection ---
	std::string ipStr = ip;
	DWORD now = GetTickCount();

	// Se já está bloqueado, rejeita direto sem logar
	static std::unordered_map<std::string, DWORD> g_BlockedMap; // ip -> tempo do bloqueio
	auto blocked = g_BlockedMap.find(ipStr);
	if(blocked != g_BlockedMap.end())
	{
		// Remove do mapa após 2 minutos (sincronizado com o desbloqueio do firewall)
		if((now - blocked->second) < 120000)
		{
			return CF_REJECT;
		}
		else
		{
			g_BlockedMap.erase(blocked);
			g_FloodMap.erase(ipStr);
		}
	}

	auto& entry = g_FloodMap[ipStr];

	if((now - entry.second) > FLOOD_WINDOW_MS)
	{
		entry.first  = 1;
		entry.second = now;
	}
	else
	{
		entry.first++;
	}

	if(entry.first > FLOOD_MAX_CONNECTIONS)
	{
		LogAdd(LOG_RED,
			"[FloodDetect] Flood de %s (%d conexoes) - bloqueando firewall por 2 min",
			ip, entry.first);

		// Marca como bloqueado
		g_BlockedMap[ipStr] = now;

		// Zera contador
		entry.first  = 0;
		entry.second = now;

		char* ipCopy = new char[64];
		strcpy_s(ipCopy, 64, ip);
		HANDLE hThread = CreateThread(0, 0, FirewallBlockThread, ipCopy, 0, 0);
		if(hThread != 0) CloseHandle(hThread);

		return CF_REJECT;
	}
	// --- fim flood detection ---

	if(gIpManager.CheckIpAddress(ip) == 0)
	{
		return CF_REJECT;
	}

	return CF_ACCEPT;
}

DWORD WINAPI CSocketManager::ServerAcceptThread(CSocketManager* lpSocketManager) // OK
{
	SOCKADDR_IN SocketAddr;
	int SocketAddrSize = sizeof(SocketAddr);

	while(true)
	{
		SOCKET socket = WSAAccept(lpSocketManager->m_listen,(sockaddr*)&SocketAddr,&SocketAddrSize,(LPCONDITIONPROC)&lpSocketManager->ServerAcceptCondition,(DWORD)lpSocketManager);

		if(socket == SOCKET_ERROR && WSAGetLastError() != WSAEWOULDBLOCK)
		{
			lpSocketManager->m_critical.lock();
			LogAdd(LOG_RED,"[SocketManager] WSAAccept() falló con el error: %d",WSAGetLastError());
			lpSocketManager->m_critical.unlock();
			continue;
		}

		lpSocketManager->m_critical.lock();

		int index = -1;

		if((index=GetFreeClientIndex()) == -1)
		{
			closesocket(socket);
			lpSocketManager->m_critical.unlock();
			continue;
		}

		if(CreateIoCompletionPort((HANDLE)socket,lpSocketManager->m_CompletionPort,index,0) == 0)
		{
			LogAdd(LOG_RED,"[SocketManager] CreateIoCompletionPort() falló con el error: %d",GetLastError());
			closesocket(socket);
			lpSocketManager->m_critical.unlock();
			continue;
		}

		CClientManager* lpClientManager = &gClientManager[index];

		lpClientManager->AddClient(index,inet_ntoa(SocketAddr.sin_addr),socket);

		DWORD RecvSize=0,Flags=0;

		if(WSARecv(socket,&lpClientManager->m_IoRecvContext->wsabuf,1,&RecvSize,&Flags,&lpClientManager->m_IoRecvContext->overlapped,0) == SOCKET_ERROR)
		{
			if(WSAGetLastError() != WSA_IO_PENDING)
			{
				LogAdd(LOG_RED,"[SocketManager] WSARecv() falló con el error: %d",WSAGetLastError());
				lpSocketManager->Disconnect(index);
				lpSocketManager->m_critical.unlock();
				continue;
			}
		}

		lpSocketManager->m_critical.unlock();
	}

	return 0;
}

DWORD WINAPI CSocketManager::ServerWorkerThread(CSocketManager* lpSocketManager) // OK
{
	DWORD IoSize;
	DWORD index;
	LPOVERLAPPED lpOverlapped;

	while(true)
	{
		if(GetQueuedCompletionStatus(lpSocketManager->m_CompletionPort,&IoSize,&index,&lpOverlapped,INFINITE) == 0)
		{
			if(lpOverlapped == 0 || (GetLastError() != ERROR_NETNAME_DELETED && GetLastError() != ERROR_CONNECTION_ABORTED && GetLastError() != ERROR_OPERATION_ABORTED && GetLastError() != ERROR_SEM_TIMEOUT))
			{
				lpSocketManager->m_critical.lock();
				LogAdd(LOG_RED,"[SocketManager] GetQueuedCompletionStatus() falló con el error: %d",GetLastError());
				lpSocketManager->m_critical.unlock();
				return 0;
			}
		}

		lpSocketManager->m_critical.lock();

		if(IoSize == 0 && index == 0 && lpOverlapped == 0)
		{
			lpSocketManager->m_critical.unlock();
			return 0;
		}

		IO_CONTEXT* lpIoContext = (IO_CONTEXT*)lpOverlapped;

		switch(lpIoContext->IoType)
		{
			case IO_RECV:
				lpSocketManager->OnRecv(index,IoSize,(IO_RECV_CONTEXT*)lpIoContext);
				break;
			case IO_SEND:
				lpSocketManager->OnSend(index,IoSize,(IO_SEND_CONTEXT*)lpIoContext);
				break;
		}

		lpSocketManager->m_critical.unlock();
	}

	return 0;
}

DWORD WINAPI CSocketManager::ServerQueueThread(CSocketManager* lpSocketManager) // OK
{
	while(true)
	{
		if(WaitForSingleObject(lpSocketManager->m_ServerQueueSemaphore,INFINITE) == WAIT_FAILED)
		{
			LogAdd(LOG_RED,"[SocketManager] WaitForSingleObject() falló con el error: %d",GetLastError());
			break;
		}

		static QUEUE_INFO QueueInfo;

		if(lpSocketManager->m_ServerQueue.GetFromQueue(&QueueInfo) != 0)
		{
			if(CLIENT_RANGE(QueueInfo.index) != 0 && gClientManager[QueueInfo.index].CheckState() != 0)
			{
				HackServerProtocolCore(QueueInfo.index,QueueInfo.head,QueueInfo.buff,QueueInfo.size);
			}
		}
	}

	return 0;
}

DWORD CSocketManager::GetQueueSize() // OK
{
	return this->m_ServerQueue.GetQueueSize();
}