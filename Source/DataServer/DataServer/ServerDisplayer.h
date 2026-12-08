// ServerDisplayer.h: interface for the CServerDisplayer class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

#include "../../Util/ServerDisplayText.h"

#include "CriticalSection.h"

#define MAX_LOG_TEXT_LINE 28
#define MAX_LOG_TEXT_SIZE 1024

enum eLogColor
{
	LOG_BLACK = 0,
	LOG_RED = 1,
	LOG_GREEN = 2,
	LOG_BLUE = 3,
};

struct LOG_DISPLAY_INFO
{
	char text[MAX_LOG_TEXT_SIZE];
	eLogColor color;
};

class CServerDisplayer
{
public:
	CServerDisplayer();
	virtual ~CServerDisplayer();
	void Init(HWND hWnd);
	void Run();
	void Paint(HDC dc, const RECT& client);
	void LogAddText(eLogColor color, char* text, int size);
	void SetDatabaseConnected(bool connected);
	void MarkDatabaseConnectionUnverified();
private:
	void PaintClient(HDC dc, const RECT& client);
	void PaintLog(HDC dc, const RECT& rect, int lineHeight);
	void PaintStatus(HDC dc, const RECT& rect);

	HWND m_hwnd;
	ServerDisplayFonts m_fonts;
	HBITMAP m_hBitmap;
	BITMAP m_bitmapInfo;
	CCriticalSection m_logLock;
	LOG_DISPLAY_INFO m_log[MAX_LOG_TEXT_LINE];
	int m_count;
	enum DatabaseState
	{
		DatabaseDisconnected,
		DatabaseConnected,
		DatabaseUnverified,
	};
	DatabaseState m_databaseState;
};

extern CServerDisplayer gServerDisplayer;
