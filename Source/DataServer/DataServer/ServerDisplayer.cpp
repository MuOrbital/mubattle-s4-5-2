// ServerDisplayer.cpp: implementation of the CServerDisplayer class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include <algorithm>
#include <mutex>
#include "../../Util/ServerDisplayText.h"
#include "resource.h"
#include "ServerDisplayer.h"
#include "Log.h"
#include "Protect.h"
#include "ServerManager.h"
#include "SocketManager.h"

CServerDisplayer gServerDisplayer;

namespace
{
	const COLORREF LogBackground = RGB(21, 23, 26);
	const COLORREF LogText = RGB(230, 232, 236);
	const COLORREF LogTimestamp = RGB(172, 178, 184);
	const COLORREF LogSuccess = RGB(137, 212, 165);
	const COLORREF LogWarning = RGB(237, 194, 134);
	const COLORREF LogInfo = RGB(171, 196, 222);
	const COLORREF StatusBackground = RGB(239, 241, 244);
	const COLORREF StatusText = RGB(48, 52, 58);
	const COLORREF StatusSuccess = RGB(36, 101, 63);
	const COLORREF StatusWarning = RGB(128, 81, 26);
	const int TimestampLength = 8;
	const int LogPrefixLength = TimestampLength + 1;

	COLORREF GetLogColor(eLogColor color)
	{
		switch (color)
		{
		case LOG_RED: return LogWarning;
		case LOG_GREEN: return LogSuccess;
		case LOG_BLUE: return LogInfo;
		default: return LogText;
		}
	}

	bool HasRecentServerTraffic()
	{
		for (int n = 0; n < MAX_SERVER; ++n)
		{
			const DWORD packetTime = gServerManager[n].m_PacketTime;
			if (gServerManager[n].CheckState() && packetTime != 0 && GetTickCount() - packetTime <= 60000)
			{
				return true;
			}
		}
		return false;
	}

	void FillColor(HDC dc, const RECT& rect, COLORREF color)
	{
		SetDCBrushColor(dc, color);
		FillRect(dc, &rect, (HBRUSH)GetStockObject(DC_BRUSH));
	}

	void DrawStatusField(HDC dc, RECT field, const wchar_t* text, COLORREF color, HFONT font = nullptr)
	{
		field.left += 10;
		field.right -= 6;
		DrawServerDisplayLine(dc, field, text, color, font);
	}
}

CServerDisplayer::CServerDisplayer()
	: m_hwnd(nullptr), m_hBitmap(nullptr), m_bitmapInfo{}, m_log{}, m_count(0), m_databaseState(DatabaseDisconnected)
{
	m_hBitmap = LoadBitmapW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(IDB_BITMAP1));
	if (m_hBitmap)
	{
		GetObjectW(m_hBitmap, sizeof(m_bitmapInfo), &m_bitmapInfo);
	}
}

CServerDisplayer::~CServerDisplayer()
{
	if (m_hBitmap)
	{
		DeleteObject(m_hBitmap);
	}
}

void CServerDisplayer::Init(HWND hWnd) // OK
{
	PROTECT_START

	m_hwnd = hWnd;

	PROTECT_FINAL

	gLog.AddLog(1, "LOG");
}

void CServerDisplayer::SetDatabaseConnected(bool connected)
{
	std::lock_guard<CCriticalSection> lock(m_logLock);
	m_databaseState = connected ? DatabaseConnected : DatabaseDisconnected;
}

void CServerDisplayer::MarkDatabaseConnectionUnverified()
{
	std::lock_guard<CCriticalSection> lock(m_logLock);
	if (m_databaseState == DatabaseConnected)
	{
		m_databaseState = DatabaseUnverified;
	}
}

void CServerDisplayer::Run()
{
	InvalidateRect(m_hwnd, nullptr, FALSE);
}

void CServerDisplayer::Paint(HDC dc, const RECT& client)
{
	const int width = client.right;
	const int height = client.bottom;
	if (width <= 0 || height <= 0)
	{
		return;
	}

	HDC buffer = CreateCompatibleDC(dc);
	HBITMAP frame = buffer ? CreateCompatibleBitmap(dc, width, height) : nullptr;
	HGDIOBJ oldFrame = frame ? SelectObject(buffer, frame) : nullptr;
	if (oldFrame)
	{
		PaintClient(buffer, client);
		BitBlt(dc, 0, 0, width, height, buffer, 0, 0, SRCCOPY);
		SelectObject(buffer, oldFrame);
	}
	else
	{
		PaintClient(dc, client);
	}

	if (frame)
	{
		DeleteObject(frame);
	}
	if (buffer)
	{
		DeleteDC(buffer);
	}
}

void CServerDisplayer::PaintClient(HDC dc, const RECT& client)
{
	const int saved = SaveDC(dc);
	if (!saved)
	{
		return;
	}

	SelectObject(dc, m_fonts.body ? (HGDIOBJ)m_fonts.body : GetStockObject(DEFAULT_GUI_FONT));
	SetBkMode(dc, TRANSPARENT);

	TEXTMETRICW metrics = {};
	GetTextMetricsW(dc, &metrics);
	const int lineHeight = (std::max)(18, int(metrics.tmHeight + metrics.tmExternalLeading + 2));
	RECT status = client;
	status.top = (std::max)(0L, client.bottom - 32);
	RECT log = client;
	log.bottom = status.top;
	FillColor(dc, log, LogBackground);

	if (m_bitmapInfo.bmWidth > 0 && m_bitmapInfo.bmHeight > 0)
	{
		const int artHeight = MulDiv(client.right, m_bitmapInfo.bmHeight, m_bitmapInfo.bmWidth);
		// Keep at least two log rows visible when the window is wide and short.
		const int visibleArtHeight = (std::min)(artHeight, (std::max)(0, int(log.bottom) - lineHeight * 2 - 36));
		if (visibleArtHeight > 0)
		{
			HDC art = CreateCompatibleDC(dc);
			if (art)
			{
				HGDIOBJ oldBitmap = SelectObject(art, m_hBitmap);
				if (oldBitmap)
				{
					const int artClip = SaveDC(dc);
					if (artClip)
					{
						IntersectClipRect(dc, 0, 0, client.right, visibleArtHeight);
						SetStretchBltMode(dc, HALFTONE);
						SetBrushOrgEx(dc, 0, 0, nullptr);
						StretchBlt(dc, 0, (visibleArtHeight - artHeight) / 2, client.right, artHeight,
							art, 0, 0, m_bitmapInfo.bmWidth, m_bitmapInfo.bmHeight, SRCCOPY);
						RestoreDC(dc, artClip);
						log.top = visibleArtHeight;
					}
					SelectObject(art, oldBitmap);
				}
				DeleteDC(art);
			}
		}
	}

	PaintLog(dc, log, lineHeight);
	PaintStatus(dc, status);
	RestoreDC(dc, saved);
}

void CServerDisplayer::PaintLog(HDC dc, const RECT& rect, int lineHeight)
{
	LOG_DISPLAY_INFO entries[MAX_LOG_TEXT_LINE];
	int next;
	{
		std::lock_guard<CCriticalSection> lock(m_logLock);
		memcpy(entries, m_log, sizeof(entries));
		next = m_count;
	}

	RECT heading = {12, rect.top + 4, rect.right - 12, rect.top + 29};
	DrawServerDisplayLine(dc, heading, L"\u8fd0\u884c\u65e5\u5fd7", RGB(230, 232, 236), m_fonts.heading);
	const int firstRow = heading.bottom + 2;
	const int capacity = (std::min)(MAX_LOG_TEXT_LINE, (std::max)(0, static_cast<int>((rect.bottom - firstRow - 5) / lineHeight)));
	const int messageLeft = 12 + ServerDisplayTimeWidth(dc, m_fonts.time) + 12;
	int count = 0;
	while (count < capacity && entries[(next + MAX_LOG_TEXT_LINE - 1 - count) % MAX_LOG_TEXT_LINE].text[0])
		++count;

	for (int i = 0; i < count; ++i)
	{
		const auto& entry = entries[(next + MAX_LOG_TEXT_LINE - count + i) % MAX_LOG_TEXT_LINE];
		const std::wstring line = DecodeServerDisplayText(entry.text);
		const int y = firstRow + i * lineHeight;
		const bool hasTimestamp = line.size() >= LogPrefixLength;
		if (hasTimestamp)
		{
			const std::wstring time = line.substr(0, TimestampLength);
			DrawServerDisplayLine(dc, {12, y, messageLeft - 4, y + lineHeight}, time.c_str(), LogTimestamp, m_fonts.time);
		}
		const auto message = LocalizeServerDisplayLog(line.substr(hasTimestamp ? LogPrefixLength : 0));
		DrawServerDisplayLine(dc, {hasTimestamp ? messageLeft : 12, y, rect.right - 12, y + lineHeight},
			message.c_str(), GetLogColor(entry.color));
	}
}

void CServerDisplayer::PaintStatus(HDC dc, const RECT& rect)
{
	FillColor(dc, rect, StatusBackground);
	wchar_t queue[32];
	swprintf_s(queue, L"\u961f\u5217 %lu", gSocketManager.GetQueueSize());

	DatabaseState databaseState;
	{
		std::lock_guard<CCriticalSection> lock(m_logLock);
		databaseState = m_databaseState;
	}
	const wchar_t* databaseText = L"\u6570\u636e\u5e93 \u672a\u8fde\u63a5";
	if (databaseState == DatabaseConnected)
	{
		databaseText = L"\u6570\u636e\u5e93 \u5df2\u8fde\u63a5";
	}
	else if (databaseState == DatabaseUnverified)
	{
		databaseText = L"\u6570\u636e\u5e93 \u8fde\u63a5\u5f85\u786e\u8ba4";
	}

	const bool active = HasRecentServerTraffic();
	const int queueEnd = rect.right / 4;
	const int detailEnd = rect.right * 3 / 4;
	RECT queueField = {0, rect.top, queueEnd, rect.bottom};
	RECT detailField = {queueEnd, rect.top, detailEnd, rect.bottom};
	RECT stateField = {detailEnd, rect.top, rect.right, rect.bottom};
	DrawStatusField(dc, queueField, queue, StatusText);
	DrawStatusField(dc, detailField, databaseText,
		databaseState == DatabaseConnected ? StatusSuccess : StatusWarning);
	DrawStatusField(dc, stateField, active ? L"\u8fd0\u884c\u4e2d" : L"\u5f85\u673a\u4e2d",
		active ? StatusSuccess : StatusText, m_fonts.status);
}

void CServerDisplayer::LogAddText(eLogColor color, char* text, int size) // OK
{
	PROTECT_START

	size = (std::min)(size, MAX_LOG_TEXT_SIZE - 1);
	{
		std::lock_guard<CCriticalSection> lock(m_logLock);
		LOG_DISPLAY_INFO& entry = m_log[m_count];
		memcpy(entry.text, text, size);
		entry.text[size] = '\0';
		entry.color = color;
		m_count = (m_count + 1) % MAX_LOG_TEXT_LINE;
	}

	PROTECT_FINAL

	gLog.Output(LOG_GENERAL, "%s", &text[9]);
}
