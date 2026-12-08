#include "stdafx.h"
#include "resource.h"
#include "ConnectServer.h"
#include "MiniDump.h"
#include "Protect.h"
#include "ServerDisplayer.h"
#include "ServerList.h"
#include "SocketManager.h"
#include "SocketManagerUdp.h"
#include "ThemidaSDK.h"
#include "Util.h"

HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];
HWND hWnd;
char CustomerName[32];
char CustomerHardwareId[36];
long MaxIpConnection;

int APIENTRY WinMain(HINSTANCE hInstance,HINSTANCE hPrevInstance,LPSTR lpCmdLine,int nCmdShow) // OK
{
	VM_START

	CMiniDump::Start();

	LoadStringW(hInstance,IDS_APP_TITLE,szTitle,MAX_LOADSTRING);
	LoadStringW(hInstance,IDC_CONNECTSERVER,szWindowClass,MAX_LOADSTRING);

	MyRegisterClass(hInstance);

	if(InitInstance(hInstance,nCmdShow) == 0)
	{
		return 0;
	}

	GetPrivateProfileString("ConnectServerInfo","CustomerName","",CustomerName,sizeof(CustomerName),".\\Data\\ConnectServer.ini");

	GetPrivateProfileString("ConnectServerInfo","CustomerHardwareId","",CustomerHardwareId,sizeof(CustomerHardwareId),".\\Data\\ConnectServer.ini");

	//#if(PROTECT_STATE==1)
	//
	//#if(CONNECTSERVER_UPDATE>=801)
	//gProtect.StartAuth(AUTH_SERVER_TYPE_S8_CONNECT_SERVER);
	//#elif(CONNECTSERVER_UPDATE>=601)
	//gProtect.StartAuth(AUTH_SERVER_TYPE_S6_CONNECT_SERVER);
	//#elif(CONNECTSERVER_UPDATE>=401)
	//gProtect.StartAuth(AUTH_SERVER_TYPE_S4_CONNECT_SERVER);
	//#else
	//gProtect.StartAuth(AUTH_SERVER_TYPE_S2_CONNECT_SERVER);
	//#endif
	//
	//#endif

	gServerDisplayer.Init(hWnd);

	WORD ConnectServerPortTCP = 0;
	bool tcpStarted = false;
	bool udpStarted = false;
	WSADATA wsa;

	if(WSAStartup(MAKEWORD(2,2),&wsa) == 0)
	{
		ConnectServerPortTCP = GetPrivateProfileInt("ConnectServerInfo","ConnectServerPortTCP",44405,".\\Data\\ConnectServer.ini");

		WORD ConnectServerPortUDP = GetPrivateProfileInt("ConnectServerInfo","ConnectServerPortUDP",55557,".\\Data\\ConnectServer.ini");

		MaxIpConnection = GetPrivateProfileInt("ConnectServerInfo","MaxIpConnection",0,".\\Data\\ConnectServer.ini");

		tcpStarted = gSocketManager.Start(ConnectServerPortTCP);
		if(tcpStarted)
		{
			udpStarted = gSocketManagerUdp.Start(ConnectServerPortUDP);
			if(udpStarted)
			{
				gServerList.Load("Data\\ServerList.dat");

				SetTimer(hWnd,TIMER_1000,1000,0);

				SetTimer(hWnd,TIMER_5000,5000,0);
			}
		}
	}
	else
	{
		LogAdd(LOG_RED,u8"WSAStartup() \u521d\u59cb\u5316\u5931\u8d25\uff0c\u9519\u8bef\u7801\uff1a%d",WSAGetLastError());
	}

	gServerDisplayer.SetStartupStatus(ConnectServerPortTCP,tcpStarted,udpStarted);

	SetTimer(hWnd,TIMER_2000,2000,0);

	HACCEL hAccelTable = LoadAccelerators(hInstance,(LPCTSTR)IDC_CONNECTSERVER);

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
	wcex.hIcon = LoadIcon(hInstance,(LPCTSTR)IDI_CONNECTSERVER);
	wcex.hCursor = LoadCursor(0,IDC_ARROW);
	wcex.hbrBackground = nullptr;
	wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_CONNECTSERVER);
	wcex.lpszClassName = szWindowClass;
	wcex.hIconSm = LoadIcon(wcex.hInstance,(LPCTSTR)IDI_SMALL);

	return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance,int nCmdShow) // OK
{
	hInst = hInstance;

	WCHAR displayTitle[MAX_LOADSTRING + 24];
	swprintf_s(displayTitle,L"\u5947\u8ff9 MU \u7b2c\u56db\u5b63 \u00b7 %ls",szTitle);

	hWnd = CreateWindowW(szWindowClass,displayTitle,WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,0,600,550,0,0,hInstance,0);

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
		case WM_GETMINMAXINFO:
		{
			MINMAXINFO* limits = reinterpret_cast<MINMAXINFO*>(lParam);
			limits->ptMinTrackSize.x = max(limits->ptMinTrackSize.x,340L);
			limits->ptMinTrackSize.y = max(limits->ptMinTrackSize.y,270L);
			break;
		}
		case WM_PAINT:
		{
			PAINTSTRUCT paint;
			HDC dc = BeginPaint(hWnd,&paint);
			RECT client;
			GetClientRect(hWnd,&client);
			gServerDisplayer.Paint(dc,client,paint.rcPaint);
			EndPaint(hWnd,&paint);
			break;
		}
		case WM_COMMAND:
			switch(LOWORD(wParam))
			{
				case IDM_ABOUT:
					DialogBox(hInst,(LPCTSTR)IDD_ABOUTBOX,hWnd,(DLGPROC)About);
					break;
				case IDM_EXIT:
					if(MessageBoxW(0, L"\u786e\u5b9a\u8981\u5173\u95ed\u8fde\u63a5\u670d\u52a1\u5417\uff1f", L"\u786e\u8ba4\u5173\u95ed\u670d\u52a1", MB_YESNO | MB_ICONQUESTION) == IDYES)
					{
						DestroyWindow(hWnd);
					}
					break;
				case IDM_RELOAD_RELOADSERVERLIST:
					gServerList.Load("Data\\ServerList.dat");
					gServerDisplayer.Run();
					break;
				default:
					return DefWindowProcW(hWnd,message,wParam,lParam);
			}
			break;
		case WM_TIMER:
			switch(wParam)
			{
				case TIMER_1000:
					gServerList.MainProc();
					break;
				case TIMER_2000:
					gServerDisplayer.Run();
					break;
				case TIMER_5000:
					ConnectServerTimeoutProc();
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
