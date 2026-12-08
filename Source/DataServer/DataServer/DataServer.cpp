#include "stdafx.h"
#include "resource.h"
#include "DataServer.h"
#include "AllowableIpList.h"
#include "BadSyntax.h"
#include "GuildManager.h"
#include "MiniDump.h"
#include "Protect.h"
#include "QueryManager.h"
#include "ServerDisplayer.h"
#include "SocketManager.h"
#include "ThemidaSDK.h"
#include "Util.h"

HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];
HWND hWnd;
char CustomerName[32];
char CustomerHardwareId[36];

int APIENTRY WinMain(HINSTANCE hInstance,HINSTANCE hPrevInstance,LPSTR lpCmdLine,int nCmdShow) // OK
{
	VM_START

	CMiniDump::Start();

	LoadStringW(hInstance,IDS_APP_TITLE,szTitle,MAX_LOADSTRING);
	LoadStringW(hInstance,IDC_DATASERVER,szWindowClass,MAX_LOADSTRING);

	MyRegisterClass(hInstance);

	if(InitInstance(hInstance,nCmdShow) == 0)
	{
		return 0;
	}

	GetPrivateProfileString("DataServerInfo","CustomerName","",CustomerName,sizeof(CustomerName),".\\Data\\DataServer.ini");

	GetPrivateProfileString("DataServerInfo","CustomerHardwareId","",CustomerHardwareId,sizeof(CustomerHardwareId),".\\Data\\DataServer.ini");

	//#if(PROTECT_STATE==1)
	//
	//#if(DATASERVER_UPDATE>=801)
	//gProtect.StartAuth(AUTH_SERVER_TYPE_S8_DATA_SERVER);
	//#elif(DATASERVER_UPDATE>=601)
	//gProtect.StartAuth(AUTH_SERVER_TYPE_S6_DATA_SERVER);
	//#elif(DATASERVER_UPDATE>=401)
	//gProtect.StartAuth(AUTH_SERVER_TYPE_S4_DATA_SERVER);
	//#else
	//gProtect.StartAuth(AUTH_SERVER_TYPE_S2_DATA_SERVER);
	//#endif
	//
	//#endif

	gServerDisplayer.Init(hWnd);

	WSADATA wsa;

	if(WSAStartup(MAKEWORD(2,2),&wsa) == 0)
	{
		char DataServerODBC[32] = {0};

		char DataServerUSER[32] = {0};

		char DataServerPASS[32] = {0};

		GetPrivateProfileString("DataServerInfo","DataServerODBC","",DataServerODBC,sizeof(DataServerODBC),".\\Data\\DataServer.ini");

		GetPrivateProfileString("DataServerInfo","DataServerUSER","",DataServerUSER,sizeof(DataServerUSER),".\\Data\\DataServer.ini");

		GetPrivateProfileString("DataServerInfo","DataServerPASS","",DataServerPASS,sizeof(DataServerPASS),".\\Data\\DataServer.ini");

		WORD DataServerPort = GetPrivateProfileInt("DataServerInfo","DataServerPort",55960,".\\Data\\DataServer.ini");

		if(gQueryManager.Connect(DataServerODBC,DataServerUSER,DataServerPASS) == 0)
		{
			LogAdd(LOG_RED,u8"\u65e0\u6cd5\u8fde\u63a5\u6570\u636e\u5e93");
		}
		else
		{
			gServerDisplayer.SetDatabaseConnected(true);
			if(gSocketManager.Start(DataServerPort) == 0)
			{
				gQueryManager.Disconnect();
				gServerDisplayer.SetDatabaseConnected(false);
			}
			else
			{
				gAllowableIpList.Load("Data\\AllowableIpList.txt");

				gBadSyntax.Load("Data\\BadSyntax.txt");

				SetTimer(hWnd,TIMER_1000,1000,0);

				gGuildManager.Init();
			}
		}
	}
	else
	{
		LogAdd(LOG_RED,u8"WSAStartup() \u521d\u59cb\u5316\u5931\u8d25\uff0c\u9519\u8bef\u7801\uff1a%d",WSAGetLastError());
	}

	gServerDisplayer.Run();

	SetTimer(hWnd,TIMER_2000,2000,0);

	HACCEL hAccelTable = LoadAcceleratorsW(hInstance,MAKEINTRESOURCEW(IDC_DATASERVER));

	MSG msg;

	while(GetMessageW(&msg,0,0,0) != 0)
	{
		if(TranslateAccelerator(msg.hwnd,hAccelTable,&msg) == 0)
		{
			TranslateMessage(&msg);
			DispatchMessageW(&msg);
		}
	}

	CMiniDump::Clean();

	VM_END

	return msg.wParam;
}

ATOM MyRegisterClass(HINSTANCE hInstance) // OK
{
	WNDCLASSEXW wcex;

	wcex.cbSize = sizeof(WNDCLASSEXW);

	wcex.style = CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc = (WNDPROC)WndProc;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = hInstance;
	wcex.hIcon = LoadIcon(hInstance,(LPCTSTR)IDI_DATASERVER);
	wcex.hCursor = LoadCursor(0,IDC_ARROW);
	wcex.hbrBackground = nullptr;
	wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_DATASERVER);
	wcex.lpszClassName = szWindowClass;
	wcex.hIconSm = LoadIcon(wcex.hInstance,(LPCTSTR)IDI_SMALL);

	return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance,int nCmdShow) // OK
{
	hInst = hInstance;

	WCHAR title[MAX_LOADSTRING + 32];
	swprintf_s(title, L"\u5947\u8ff9 MU \u7b2c\u56db\u5b63 \u00b7 %ls", szTitle);

	hWnd = CreateWindowW(szWindowClass,title,WS_OVERLAPPEDWINDOW | WS_THICKFRAME,CW_USEDEFAULT,0,600,600,0,0,hInstance,0);

	if(hWnd == 0)
	{
		return 0;
	}

	ShowWindow(hWnd,nCmdShow);
	UpdateWindow(hWnd);
	return 1;
}

LRESULT CALLBACK WndProc(HWND hWnd,UINT message,WPARAM wParam,LPARAM lParam) // OK
{
	switch(message)
	{
		case WM_COMMAND:
			switch(LOWORD(wParam))
			{
				case IDM_ABOUT:
					DialogBoxW(hInst,MAKEINTRESOURCEW(IDD_ABOUTBOX),hWnd,(DLGPROC)About);
					break;
				case IDM_EXIT:
					if(MessageBoxW(0, L"\u786e\u5b9a\u8981\u5173\u95ed\u6570\u636e\u670d\u52a1\u5417\uff1f", L"\u786e\u8ba4\u5173\u95ed\u670d\u52a1", MB_YESNO | MB_ICONQUESTION) == IDYES)
					{
						DestroyWindow(hWnd);
					}
					break;
				default:
					return DefWindowProcW(hWnd,message,wParam,lParam);
			}
			break;
		case WM_PAINT:
		{
			PAINTSTRUCT paint;
			HDC dc = BeginPaint(hWnd, &paint);
			RECT client;
			GetClientRect(hWnd, &client);
			gServerDisplayer.Paint(dc, client);
			EndPaint(hWnd, &paint);
			return 0;
		}
		case WM_SIZE:
			InvalidateRect(hWnd, nullptr, FALSE);
			return 0;
		case WM_TIMER:
			switch(wParam)
			{
				case TIMER_1000:
					break;
				case TIMER_2000:
					gServerDisplayer.Run();
					break;
				default:
					break;
			}
			break;
		case WM_DESTROY:
			PostQuitMessage(0);
			break;
		default:
			return DefWindowProcW(hWnd,message,wParam,lParam);
	}

	return 0;
}

LRESULT CALLBACK About(HWND hDlg,UINT message,WPARAM wParam,LPARAM lParam) // OK
{
	switch(message)
	{
		case WM_INITDIALOG:
			return 1;
		case WM_COMMAND:
			if(LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
			{
				EndDialog(hDlg,LOWORD(wParam));
				return 1;
			}
			break;
	}

	return 0;
}
