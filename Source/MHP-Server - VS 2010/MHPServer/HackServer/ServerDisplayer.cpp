// ServerDisplayer.cpp: implementation of the CServerDisplayer class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "../../../Util/ServerDisplayText.h"
#include "ServerDisplayer.h"
#include "Log.h"
#include "Util.h"
#include "resource.h"

namespace
{
	const COLORREF LogBackground = RGB(21,23,26);
	const COLORREF LogText = RGB(230,232,236);
	const COLORREF LogTimestamp = RGB(172,178,184);
	const COLORREF LogSuccess = RGB(137,212,165);
	const COLORREF LogWarning = RGB(237,194,134);
	const COLORREF LogInfo = RGB(171,196,222);

	COLORREF GetLogColor(eLogColor color)
	{
		switch(color)
		{
			case LOG_RED:
			case LOG_ORANGE:
				return LogWarning;
			case LOG_GREEN:
				return LogSuccess;
			case LOG_BLUE:
				return LogInfo;
			default:
				return LogText;
		}
	}
}

CServerDisplayer gServerDisplayer;

CServerDisplayer::CServerDisplayer()
	: m_hwnd(nullptr), m_banner(nullptr), m_bannerSize(), m_running(false), m_online(0), m_log(), m_count(0)
{
}

CServerDisplayer::~CServerDisplayer()
{
	if(this->m_banner != nullptr)
	{
		DeleteObject(this->m_banner);
	}
}

void CServerDisplayer::Init(HWND hWnd,HINSTANCE instance)
{
	this->m_hwnd = hWnd;
	this->m_banner = LoadBitmapW(instance,MAKEINTRESOURCEW(IDB_HACKSERVER_BANNER));

	if(this->m_banner != nullptr)
	{
		GetObjectW(this->m_banner,sizeof(this->m_bannerSize),&this->m_bannerSize);
	}

	gLog.AddLog(1,"LOG");
	gLog.AddLog(1,"LOG\\HACK_LOG");
}

void CServerDisplayer::SetRunning()
{
	this->m_running = true;
}

void CServerDisplayer::Run()
{
	this->m_online = GetUserCount();
	InvalidateRect(this->m_hwnd,nullptr,FALSE);
}

void CServerDisplayer::Paint(HWND hWnd,HDC hdc)
{
	RECT client;
	if(hdc == nullptr || !GetClientRect(hWnd,&client) || IsRectEmpty(&client))
	{
		return;
	}

	HDC buffer = CreateCompatibleDC(hdc);
	if(buffer != nullptr)
	{
		HBITMAP frame = CreateCompatibleBitmap(hdc,client.right,client.bottom);
		if(frame != nullptr)
		{
			HGDIOBJ previous = SelectObject(buffer,frame);
			if(previous != nullptr)
			{
				this->PaintClient(buffer,client);
				BitBlt(hdc,0,0,client.right,client.bottom,buffer,0,0,SRCCOPY);
				SelectObject(buffer,previous);
				DeleteObject(frame);
				DeleteDC(buffer);
				return;
			}
			DeleteObject(frame);
		}
		DeleteDC(buffer);
	}

	this->PaintClient(hdc,client);
}

void CServerDisplayer::PaintClient(HDC hdc,const RECT& client)
{
	const int padding = 10;
	HGDIOBJ previousFont = SelectObject(hdc,m_fonts.body ? m_fonts.body : GetStockObject(DEFAULT_GUI_FONT));
	SetBkMode(hdc,TRANSPARENT);

	TEXTMETRICW metrics = {};
	GetTextMetricsW(hdc,&metrics);
	const int rowHeight = max(16,metrics.tmHeight+metrics.tmExternalLeading+3);

	RECT footer = client;
	footer.top = max(0,footer.bottom-32);

	RECT log = client;
	log.bottom = footer.top;

	HBRUSH logBrush = static_cast<HBRUSH>(GetStockObject(DC_BRUSH));
	SetDCBrushColor(hdc,LogBackground);
	FillRect(hdc,&client,logBrush);

	if(this->m_bannerSize.bmWidth > 0 && this->m_bannerSize.bmHeight > 0)
	{
		const int scaledHeight = MulDiv(client.right,this->m_bannerSize.bmHeight,this->m_bannerSize.bmWidth);
		log.top = min(scaledHeight,max(0,log.bottom-3*rowHeight-36));
		if(log.top > 0)
		{
			HDC source = CreateCompatibleDC(hdc);
			if(source != nullptr)
			{
				HGDIOBJ previousBitmap = SelectObject(source,this->m_banner);
				if(previousBitmap != nullptr)
				{
					SetStretchBltMode(hdc,HALFTONE);
					SetBrushOrgEx(hdc,0,0,nullptr);
					// Center the crop when a wide, short window needs space for log rows.
					StretchBlt(hdc,0,(log.top-scaledHeight)/2,client.right,scaledHeight,source,0,0,
						this->m_bannerSize.bmWidth,this->m_bannerSize.bmHeight,SRCCOPY);
					SelectObject(source,previousBitmap);
				}
				DeleteDC(source);
			}
		}
	}

	FillRect(hdc,&log,logBrush);
	if(!IsRectEmpty(&log))
	{
		this->PaintLog(hdc,log,rowHeight);
	}

	FillRect(hdc,&footer,GetSysColorBrush(COLOR_BTNFACE));
	InflateRect(&footer,-padding,0);
	wchar_t details[96];
	swprintf_s(details, L"\u7248\u672c %hs    \u5728\u7ebf %d", HACKSERVER_VERSION, this->m_online);
	const LONG split = footer.right * 3 / 4;
	DrawServerDisplayLine(hdc, {footer.left, footer.top, split - padding, footer.bottom},
		details, GetSysColor(COLOR_BTNTEXT));
	DrawServerDisplayLine(hdc, {split, footer.top, footer.right, footer.bottom},
		this->m_running ? L"\u8fd0\u884c\u4e2d" : L"\u672a\u8fd0\u884c",
		this->m_running ? RGB(36, 101, 63) : GetSysColor(COLOR_BTNTEXT), m_fonts.status);
	SelectObject(hdc,previousFont);
}

void CServerDisplayer::PaintLog(HDC hdc,const RECT& bounds,int rowHeight)
{
	const int TimestampLength = 8;
	const int MessageOffset = TimestampLength + 1;
	LOG_DISPLAY_INFO entries[MAX_LOG_TEXT_LINE];
	int next;
	{
		std::lock_guard<std::mutex> lock(this->m_logMutex);
		memcpy(entries, this->m_log, sizeof(entries));
		next = this->m_count;
	}

	RECT heading = {12, bounds.top + 4, bounds.right - 12, bounds.top + 29};
	DrawServerDisplayLine(hdc, heading, L"\u8fd0\u884c\u65e5\u5fd7", RGB(230, 232, 236), m_fonts.heading);
	const int firstRow = heading.bottom + 2;
	const int capacity = min(MAX_LOG_TEXT_LINE, max(0L, (bounds.bottom - firstRow - 5) / rowHeight));
	const int messageLeft = 12 + ServerDisplayTimeWidth(hdc, m_fonts.time) + 12;
	int count = 0;
	while (count < capacity && entries[(next + MAX_LOG_TEXT_LINE - 1 - count) % MAX_LOG_TEXT_LINE].text[0])
		++count;

	for (int i = 0; i < count; ++i)
	{
		const auto& entry = entries[(next + MAX_LOG_TEXT_LINE - count + i) % MAX_LOG_TEXT_LINE];
		const std::wstring line = DecodeServerDisplayText(entry.text);
		const int y = firstRow + i * rowHeight;
		const bool hasTimestamp = line.size() >= MessageOffset;
		if (hasTimestamp)
		{
			const std::wstring time = line.substr(0, TimestampLength);
			DrawServerDisplayLine(hdc, {12, y, messageLeft - 4, y + rowHeight}, time.c_str(), LogTimestamp, m_fonts.time);
		}
		const auto message = LocalizeServerDisplayLog(line.substr(hasTimestamp ? MessageOffset : 0));
		DrawServerDisplayLine(hdc, {hasTimestamp ? messageLeft : 12, y, bounds.right - 12, y + rowHeight},
			message.c_str(), GetLogColor(entry.color));
	}
}

void CServerDisplayer::LogAddText(eLogColor color,char* text,int size)
{
	{
		std::lock_guard<std::mutex> lock(this->m_logMutex);
		LOG_DISPLAY_INFO& entry = this->m_log[this->m_count];
		const int length = min(size,MAX_LOG_TEXT_SIZE-1);
		memcpy(entry.text,text,length);
		entry.text[length] = '\0';
		entry.color = color;
		this->m_count = (this->m_count+1)%MAX_LOG_TEXT_LINE;
	}

	gLog.Output(LOG_GENERAL,"%s",&text[9]);
}
