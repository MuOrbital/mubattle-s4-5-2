// ServerDisplayer.h: interface for the CServerDisplayer class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

#include <mutex>
#include <string>

#define MAX_LOG_TEXT_LINE 41
#define MAX_LOG_TEXT_SIZE 100

#define MAX_LOGCONNECT_TEXT_LINE 13
#define MAX_LOGCONNECT_TEXT_SIZE 55

#define MAX_LOGGLOBAL_TEXT_LINE 8
#define MAX_LOGGLOBAL_TEXT_SIZE 100

enum eLogColor
{
	LOG_BLACK = 0,
	LOG_RED = 1,
	LOG_GREEN = 2,
	LOG_BLUE = 3,
	LOG_CYAN,
	LOG_DARK_GREEN,
	LOG_DARK_RED,
	LOG_MAGENTA,
	LOG_PURPLE,
	LOG_DARK_BLUE,
	LOG_ORANGE,
	LOG_YELLOW,
	LOG_BROWN,
	LOG_GRAY,
	//MC bot
	LOG_BOT = 4,
	LOG_USER = 5,
	LOG_EVENT = 6,
	LOG_ALERT = 7,
	//MC bot
};

template<size_t Size>
struct ServerDisplayLogLine
{
	wchar_t time[9];
	wchar_t text[Size];
	eLogColor color;
};

class CServerDisplayer
{
public:
	CServerDisplayer();
	virtual ~CServerDisplayer();
	void Create(HWND hWnd);
	void Init(HWND hWnd);
	void Run();
	void Resize();
	void Paint(HDC dc, const RECT& dirty);
	void LogAddText(eLogColor color, char* text, int size);
	void LogAddTextConnect(eLogColor color, char* text, int size);
	void LogAddTextGlobal(eLogColor color, char* text, int size);

	int EventBc = -1;
	int EventDs = -1;
	int EventCc = -1;
	int EventIt = -1;
	int EventCustomBonus = -1;
	int EventDrop = -1;
	int EventInvasion[30];
	int EventCustomArena[30];
	int EventCs = -1;
	int EventCsState = -1;
	int EventCastleDeep = -1;
	int EventCryWolf = -1;

private:
	int GetContentLayout(RECT& content, int& artHeight) const;
	void UpdateStatusBar();
	void PaintContent(HDC dc, const RECT& content, const RECT& dirty, int artHeight, int stripTop);
	void PaintHeader(HDC dc, int width, int artHeight, int stripTop, bool paintArt);
	void PaintLogs(HDC dc, RECT bounds);
	void PaintEvents(HDC dc, RECT bounds);

	HWND m_hwnd = nullptr;
	HWND m_statusBar = nullptr;
	HFONT m_font = nullptr;
	HFONT m_headingFont = nullptr;
	HFONT m_statusFont = nullptr;
	HFONT m_timeFont = nullptr;
	HBITMAP m_hBitmap = nullptr;
	BITMAP m_bitmap = {};
	std::mutex m_logLock;
	ServerDisplayLogLine<MAX_LOG_TEXT_SIZE> m_log[MAX_LOG_TEXT_LINE] = {};
	ServerDisplayLogLine<MAX_LOGCONNECT_TEXT_SIZE> m_logConnect[MAX_LOGCONNECT_TEXT_LINE] = {};
	ServerDisplayLogLine<MAX_LOGGLOBAL_TEXT_SIZE> m_logGlobal[MAX_LOGGLOBAL_TEXT_LINE] = {};
	int m_count = 0;
	int m_countConnect = 0;
	int m_countGlobal = 0;
};

std::wstring GetGameServerDisplayName();

extern CServerDisplayer gServerDisplayer;
