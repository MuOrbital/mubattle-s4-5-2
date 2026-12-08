#include "stdafx.h"
#include "Resource.h"
#include "GameServer.h"
#include "GameMain.h"
#include "JSProtocol.h"
#include "Message.h"
#include "MiniDump.h"
#include "Notice.h"
#include "Protect.h"
#include "QueueTimer.h"
#include "ServerDisplayer.h"
#include "ServerInfo.h"
#include "SocketManager.h"
#include "SocketManagerUdp.h"
#include "ThemidaSDK.h"
#include "Util.h"
#include "Timer.h"
#include "BloodCastle.h"
#include "DevilSquare.h"
#include "ChaosCastle.h"
#include "IllusionTemple.h"
#include "CustomEventDrop.h"
#include "Crywolf.h"
#include "CastleDeep.h"
#include "InvasionManager.h"

#pragma comment(lib, "Comctl32.lib")

HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];
HWND hWnd;
int Conectar = 0;

namespace
{
	bool ConfirmServerAction(HWND window, const wchar_t* prompt)
	{
		return MessageBoxW(window, prompt, L"\u786e\u8ba4\u670d\u52a1\u5668\u64cd\u4f5c",
			MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) == IDYES;
	}

	void ScheduleServerClose(HWND window, int minutes, int notice)
	{
		if (gCloseMsg != 0)
		{
			return;
		}

		wchar_t prompt[96];
		swprintf_s(prompt, L"\u786e\u5b9a\u8981\u5728 %d \u5206\u949f\u540e\u5173\u95ed\u670d\u52a1\u5668\u5417\uff1f", minutes);
		if (ConfirmServerAction(window, prompt) && gCloseMsg == 0 && IsWindow(window))
		{
			gCloseMsg = 1;
			gCloseMsgTime = minutes * 60;
			gNotice.GCNoticeSendToAll(0,0,0,0,0,0,gMessage.GetMessage(notice));
		}
	}
}

int APIENTRY WinMain(HINSTANCE hInstance,HINSTANCE hPrevInstance,LPSTR lpCmdLine,int nCmdShow) // OK
{
	VM_START

	CMiniDump::Start();

	LoadStringW(hInstance,IDS_APP_TITLE,szTitle,MAX_LOADSTRING);
	LoadStringW(hInstance,IDC_GAMESERVER,szWindowClass,MAX_LOADSTRING);

	MyRegisterClass(hInstance);

	if(InitInstance(hInstance,nCmdShow) == 0)
	{
		return 0;
	}

	SetLargeRand();

	gServerInfo.ReadStartupInfo("GameServerInfo",".\\Data\\GameServerInfo - Common.dat");

#if(PROTECT_STATE==1)
	gProtect.StartAuthProc(AUTH_SERVER_TYPE_S5_GAME_SERVER);
#endif
	wchar_t buff[256];

	const auto serverName = GetGameServerDisplayName();
	swprintf_s(buff, L"[\u6e38\u620f\u670d\u52a1] %ls\uff08\u73a9\u5bb6\uff1a%d/%d\uff09\uff08\u602a\u7269\uff1a%d/%d\uff09 \u5947\u8ff9 MU %ls",
		serverName.c_str(), gObjTotalUser, gServerInfo.m_ServerMaxUserNumber, gObjTotalMonster, MAX_OBJECT_MONSTER, GAMESERVER_SEASON);

	SetWindowTextW(hWnd, buff);

	gServerDisplayer.Init(hWnd);

	WSADATA wsa;

	if(WSAStartup(MAKEWORD(2,2),&wsa) == 0)
	{
		if(gSocketManager.Start((WORD)gServerInfo.m_ServerPort) == 0)
		{
			LogAdd(LOG_RED,u8"\u65e0\u6cd5\u542f\u52a8\u6e38\u620f\u670d\u52a1\u7aef");
		}
		else
		{
			GameMainInit(hWnd);

			JoinServerConnect(WM_JOIN_SERVER_MSG_PROC);

			DataServerConnect(WM_DATA_SERVER_MSG_PROC);

			gSocketManagerUdp.Connect(gServerInfo.m_ConnectServerAddress,(WORD)gServerInfo.m_ConnectServerPort);

			SetTimer(hWnd,WM_TIMER_1000,1000,0);

			SetTimer(hWnd,WM_TIMER_10000,10000,0);

			gTimer.start();

			gQueueTimer.CreateTimer(QUEUE_TIMER_MONSTER,100,&QueueTimerCallback);

			gQueueTimer.CreateTimer(QUEUE_TIMER_MONSTER_MOVE,100,&QueueTimerCallback);

			gQueueTimer.CreateTimer(QUEUE_TIMER_MONSTER_AI,100,&QueueTimerCallback);

			gQueueTimer.CreateTimer(QUEUE_TIMER_MONSTER_AI_MOVE,100,&QueueTimerCallback);

			gQueueTimer.CreateTimer(QUEUE_TIMER_EVENT,100,&QueueTimerCallback);

			gQueueTimer.CreateTimer(QUEUE_TIMER_VIEWPORT,1000,&QueueTimerCallback);

			gQueueTimer.CreateTimer(QUEUE_TIMER_FIRST,1000,&QueueTimerCallback);

			gQueueTimer.CreateTimer(QUEUE_TIMER_CLOSE,1000,&QueueTimerCallback);

			gQueueTimer.CreateTimer(QUEUE_TIMER_MATH_AUTHENTICATOR,10000,&QueueTimerCallback);

			gQueueTimer.CreateTimer(QUEUE_TIMER_ACCOUNT_LEVEL,1000,&QueueTimerCallback);

			gQueueTimer.CreateTimer(QUEUE_TIMER_AUTH_SERVER, 259200000, &QueueTimerCallback);
			
			gQueueTimer.CreateTimer(QUEUE_TIMER_PICK_COMMAND, 6000, &QueueTimerCallback);
		}
	}
	else
	{
		LogAdd(LOG_RED,u8"WSAStartup() \u521d\u59cb\u5316\u5931\u8d25\uff0c\u9519\u8bef\u7801\uff1a%d",WSAGetLastError());
	}

	gServerDisplayer.Run();

	SetTimer(hWnd,WM_TIMER_2000,2000,0);

	HACCEL hAccelTable = LoadAccelerators(hInstance,(LPCTSTR)IDC_GAMESERVER);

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
	wcex.hIcon = LoadIcon(hInstance,(LPCTSTR)IDI_GAMESERVER);
	wcex.hCursor = LoadCursor(0,IDC_ARROW);
	wcex.hbrBackground = nullptr;
	wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_GAMESERVER);
	wcex.lpszClassName = szWindowClass;
	wcex.hIconSm = LoadIcon(wcex.hInstance,(LPCTSTR)IDI_SMALL);

	return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance,int nCmdShow) // OK
{
	hInst = hInstance;

	INITCOMMONCONTROLSEX controls = {sizeof(controls), ICC_BAR_CLASSES};
	InitCommonControlsEx(&controls);

	hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT, 0, 1050, 750, 0, 0, hInstance, 0);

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
		case WM_CREATE:
			gServerDisplayer.Create(hWnd);
			gServerDisplayer.Resize();
			return 0;
		case WM_SIZE:
			if (wParam != SIZE_MINIMIZED)
			{
				gServerDisplayer.Resize();
			}
			return 0;
		case WM_GETMINMAXINFO:
		{
			MINMAXINFO* limits = reinterpret_cast<MINMAXINFO*>(lParam);
			limits->ptMinTrackSize.x = 760;
			limits->ptMinTrackSize.y = 560;
			return 0;
		}
		case WM_ERASEBKGND:
			return 1;
		case WM_PAINT:
		{
			PAINTSTRUCT paint;
			HDC dc = BeginPaint(hWnd, &paint);
			if (dc)
			{
				gServerDisplayer.Paint(dc, paint.rcPaint);
			}
			EndPaint(hWnd, &paint);
			return 0;
		}
		case WM_CLOSE:
			if (ConfirmServerAction(hWnd, L"\u786e\u5b9a\u8981\u9000\u51fa\u6e38\u620f\u670d\u52a1\u7aef\u5e76\u65ad\u5f00\u6240\u6709\u73a9\u5bb6\u8fde\u63a5\u5417\uff1f"))
			{
				gObjAllDisconnect();
				DestroyWindow(hWnd);
			}
			return 0;
		case WM_COMMAND:
			switch(LOWORD(wParam))
			{
				case IDM_ABOUT:
					DialogBox(hInst,(LPCTSTR)IDD_ABOUTBOX,hWnd,(DLGPROC)About);
					break;
				case IDM_EXIT:
					SendMessageW(hWnd, WM_CLOSE, 0, 0);
					break;
				case IDM_FILE_ALLUSERLOGOUT:
					if (ConfirmServerAction(hWnd, L"\u786e\u5b9a\u8981\u8ba9\u6240\u6709\u73a9\u5bb6\u767b\u51fa\u5417\uff1f"))
					{
						gObjAllLogOut();
					}
					break;
				case IDM_FILE_ALLUSERDISCONNECT:
					if (ConfirmServerAction(hWnd, L"\u786e\u5b9a\u8981\u65ad\u5f00\u6240\u6709\u73a9\u5bb6\u8fde\u63a5\u5417\uff1f"))
					{
						gObjAllDisconnect();
					}
					break;
				case IDM_FILE_1MINUTESERVERCLOSE:
					ScheduleServerClose(hWnd, 1, 487);
					break;
				case IDM_FILE_3MINUTESERVERCLOSE:
					ScheduleServerClose(hWnd, 3, 488);
					break;
				case IDM_FILE_5MINUTESERVERCLOSE:
					ScheduleServerClose(hWnd, 5, 489);
					break;
				case IDM_RELOAD_RELOADCASHSHOP:
					gServerInfo.ReadCashShopInfo();
					break;
				case IDM_RELOAD_RELOADCHAOSMIX:
					gServerInfo.ReadChaosMixInfo();
					break;
				case IDM_RELOAD_RELOADCHARACTER:
					gServerInfo.ReadCharacterInfo();
					break;
				case IDM_RELOAD_RELOADCOMMAND:
					gServerInfo.ReadCommandInfo();
					break;
				case IDM_RELOAD_RELOADCOMMON:
					gServerInfo.ReadCommonInfo();
					break;
				case IDM_RELOAD_RELOADCUSTOM:
					gServerInfo.ReadCustomInfo();
					break;
				case IDM_RELOAD_RELOADEVENT:
					gServerInfo.ReadEventInfo();
					break;
				case IDM_RELOAD_RELOADEVENTITEMBAG:
					gServerInfo.ReadEventItemBagInfo();
					break;
				case IDM_RELOAD_RELOADHACK:
					gServerInfo.ReadHackInfo();
					break;
				case IDM_RELOAD_RELOADITEM:
					gServerInfo.ReadItemInfo();
					break;
				case IDM_RELOAD_RELOADMONSTER:
					gServerInfo.ReloadMonsterInfo();
					break;
				case IDM_RELOAD_RELOADMOVE:
					gServerInfo.ReadMoveInfo();
					break;
				case IDM_RELOAD_RELOADQUEST:
					gServerInfo.ReadQuestInfo();
					break;
				case IDM_RELOAD_RELOADSHOP:
					gServerInfo.ReadShopInfo();
					break;
				case IDM_RELOAD_RELOADSKILL:
					gServerInfo.ReadSkillInfo();
					break;
				case IDM_RELOAD_RELOADUTIL:
					gServerInfo.ReadUtilInfo();
					break;
				case IDM_RELOAD_RELOADSCRIPTS:
					gLuaGameServer.Reload();
					break;
				case IDM_RELOAD_RELOADTERRAIN:
					gServerInfo.ReadMapInfo();
					break;
				case IDM_RELOAD_RELOADALL:
					gServerInfo.ReloadAll();
					break;

				case IDM_STARTBC:
					gBloodCastle.StartBC();
					break;
				case IDM_STARTDS:
					gDevilSquare.StartDS();
					break;
				case IDM_STARTCC:
					gChaosCastle.StartCC();
					break;
				case IDM_STARTIT:
					gIllusionTemple.StartIT();
					break;
				case IDM_STARTDROP:
					gCustomEventDrop.StartDrop();
					break;
				case IDM_STARTCS:
					break;
				case IDM_STARTCW:
					gCrywolf.StartCW();
					break;
				case IDM_STARTLD:
					gCastleDeep.StartCD();
					break;

				case IDM_INVASION0:
					gInvasionManager.StartInvasion(0);
					break;
				case IDM_INVASION1:
					gInvasionManager.StartInvasion(1);
					break;
				case IDM_INVASION2:
					gInvasionManager.StartInvasion(2);
					break;
				case IDM_INVASION3:
					gInvasionManager.StartInvasion(3);
					break;
				case IDM_INVASION4:
					gInvasionManager.StartInvasion(4);
					break;
				case IDM_INVASION5:
					gInvasionManager.StartInvasion(5);
					break;
				case IDM_INVASION6:
					gInvasionManager.StartInvasion(6);
					break;
				case IDM_INVASION7:
					gInvasionManager.StartInvasion(7);
					break;
				case IDM_INVASION8:
					gInvasionManager.StartInvasion(8);
					break;
				case IDM_INVASION9:
					gInvasionManager.StartInvasion(9);
					break;
				case IDM_INVASION10:
					gInvasionManager.StartInvasion(10);
					break;
				case IDM_INVASION11:
					gInvasionManager.StartInvasion(11);
					break;
				case IDM_INVASION12:
					gInvasionManager.StartInvasion(12);
					break;
				case IDM_INVASION13:
					gInvasionManager.StartInvasion(13);
					break;

				default:
					return DefWindowProcW(hWnd,message,wParam,lParam);
			}
			break;
		case WM_TIMER:
			switch(wParam)
			{
				case WM_TIMER_1000:
					GJServerUserInfoSend();
					ConnectServerInfoSend();
					break;
				case WM_TIMER_2000:
					gObjCountProc();
					gServerDisplayer.Run();
					break;
				case WM_TIMER_10000:
					JoinServerReconnect(hWnd,WM_JOIN_SERVER_MSG_PROC);
					DataServerReconnect(hWnd,WM_DATA_SERVER_MSG_PROC);
					break;
			}
			break;
		case WM_JOIN_SERVER_MSG_PROC:
			JoinServerMsgProc(wParam,lParam);
			break;
		case WM_DATA_SERVER_MSG_PROC:
			DataServerMsgProc(wParam,lParam);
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
