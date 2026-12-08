// ServerDisplayer.h: interface for the CServerDisplayer class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

#include "../../../Util/ServerDisplayText.h"

#include <mutex>

#define MAX_LOG_TEXT_LINE 30
#define MAX_LOG_TEXT_SIZE 1024

enum eLogColor
{
	LOG_BLACK = 0,
	LOG_RED = 1,
	LOG_GREEN = 2,
	LOG_BLUE = 3,
	LOG_ORANGE = 4,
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
	void Init(HWND hWnd,HINSTANCE instance);
	void SetRunning();
	void Run();
	void Paint(HWND hWnd,HDC hdc);
	void LogAddText(eLogColor color,char* text,int size);
private:
	void PaintClient(HDC hdc,const RECT& client);
	void PaintLog(HDC hdc,const RECT& bounds,int rowHeight);

	HWND m_hwnd;
	ServerDisplayFonts m_fonts;
	HBITMAP m_banner;
	BITMAP m_bannerSize;
	bool m_running;
	int m_online;
	std::mutex m_logMutex;
	LOG_DISPLAY_INFO m_log[MAX_LOG_TEXT_LINE];
	int m_count;
};

extern CServerDisplayer gServerDisplayer;
