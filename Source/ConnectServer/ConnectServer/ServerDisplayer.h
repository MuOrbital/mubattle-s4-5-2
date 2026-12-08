// ServerDisplayer.h: interface for the CServerDisplayer class.
//
//////////////////////////////////////////////////////////////////////

#pragma once

#include "../../Util/ServerDisplayText.h"

#include "CriticalSection.h"

enum eLogColor
{
	LOG_BLACK = 0,
	LOG_RED = 1,
	LOG_GREEN = 2,
	LOG_BLUE = 3,
};

class CServerDisplayer
{
public:
	CServerDisplayer();
	virtual ~CServerDisplayer();
	void Init(HWND hWnd);
	void Run();
	void SetStartupStatus(WORD tcpPort, bool tcpStarted, bool udpStarted);
	void Paint(HDC dc, const RECT& client, const RECT& dirty);
	void LogAddText(eLogColor color, char* text, int size);

private:
	enum { LogLineCount = 28, LogTextSize = 1024 };

	struct LogEntry
	{
		char text[LogTextSize];
		eLogColor color;
	};

	int GetBannerHeight(const RECT& client) const;
	void PaintClient(HDC dc, const RECT& client, const RECT& dirty);
	void PaintBanner(HDC dc, const RECT& banner);
	void PaintLog(HDC dc, const RECT& log);
	void PaintStatus(HDC dc, const RECT& footer);

	HWND m_hwnd;
	ServerDisplayFonts m_fonts;
	HBITMAP m_bitmap;
	BITMAP m_bitmapInfo;

	bool m_startupFinished;
	bool m_tcpStarted;
	bool m_udpStarted;
	WORD m_tcpPort;

	CCriticalSection m_logLock;
	LogEntry m_log[LogLineCount];
	int m_count;
};

extern CServerDisplayer gServerDisplayer;
