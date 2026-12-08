// ServerDisplayer.cpp: implementation of the CServerDisplayer class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include <mutex>
#include "../../Util/ServerDisplayText.h"
#include "resource.h"
#include "ServerDisplayer.h"
#include "Log.h"
#include "Protect.h"
#include "ServerList.h"
#include "SocketManager.h"

namespace
{
	const COLORREF LogBackground = RGB(0x15, 0x17, 0x1A);
	const COLORREF LogText = RGB(0xE6, 0xE8, 0xEC);
	const COLORREF LogTime = RGB(0xAC, 0xB2, 0xB8);
	const COLORREF LogGreen = RGB(0x89, 0xD4, 0xA5);
	const COLORREF LogWarning = RGB(0xED, 0xC2, 0x86);
	const COLORREF LogBlue = RGB(0xAB, 0xC4, 0xDE);
	const COLORREF FooterBackground = RGB(0xF2, 0xF3, 0xF5);
	const COLORREF FooterText = RGB(0x23, 0x28, 0x30);

	const int FooterHeight = 32;
	const int MinLogHeight = 90;
	const int TextInset = 12;
	const int TimestampLength = 8;
	const int EventOffset = TimestampLength + 1;

	COLORREF GetLogColor(eLogColor color)
	{
		switch (color)
		{
		case LOG_RED:
			return LogWarning;
		case LOG_GREEN:
			return LogGreen;
		case LOG_BLUE:
			return LogBlue;
		default:
			return LogText;
		}
	}

	void FillSolid(HDC dc, const RECT& rect, COLORREF color)
	{
		SetDCBrushColor(dc, color);
		FillRect(dc, &rect, (HBRUSH)GetStockObject(DC_BRUSH));
	}
}

CServerDisplayer gServerDisplayer;

CServerDisplayer::CServerDisplayer()
	: m_hwnd(nullptr),
	  m_bitmap(LoadBitmapW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(IDB_BITMAP1))),
	  m_bitmapInfo(),
	  m_startupFinished(false),
	  m_tcpStarted(false),
	  m_udpStarted(false),
	  m_tcpPort(0),
	  m_log(),
	  m_count(0)
{
	if (m_bitmap != nullptr)
	{
		GetObjectW(m_bitmap, sizeof(m_bitmapInfo), &m_bitmapInfo);
	}
}

CServerDisplayer::~CServerDisplayer()
{
	if (m_bitmap != nullptr)
	{
		DeleteObject(m_bitmap);
	}
}

void CServerDisplayer::Init(HWND hWnd) // OK
{
	PROTECT_START

		this->m_hwnd = hWnd;

	PROTECT_FINAL

		gLog.AddLog(1, "LOG");
}

void CServerDisplayer::Run()
{
	RECT update;
	if (GetClientRect(m_hwnd, &update))
	{
		update.top = GetBannerHeight(update);
		InvalidateRect(m_hwnd, &update, FALSE);
	}
}

void CServerDisplayer::SetStartupStatus(WORD tcpPort, bool tcpStarted, bool udpStarted)
{
	m_tcpPort = tcpPort;
	m_tcpStarted = tcpStarted;
	m_udpStarted = udpStarted;
	m_startupFinished = true;
	Run();
}

int CServerDisplayer::GetBannerHeight(const RECT& client) const
{
	if (m_bitmapInfo.bmWidth <= 0 || m_bitmapInfo.bmHeight <= 0)
	{
		return 0;
	}

	const int scaledHeight = MulDiv(client.right, m_bitmapInfo.bmHeight, m_bitmapInfo.bmWidth);
	return min(scaledHeight, max(0L, client.bottom - FooterHeight - MinLogHeight));
}

void CServerDisplayer::Paint(HDC dc, const RECT& client, const RECT& dirty)
{
	if (dc == nullptr || IsRectEmpty(&dirty))
	{
		return;
	}

	const int width = dirty.right - dirty.left;
	const int height = dirty.bottom - dirty.top;
	BOOL copied = FALSE;
	HDC buffer = CreateCompatibleDC(dc);
	if (buffer != nullptr)
	{
		HBITMAP bitmap = CreateCompatibleBitmap(dc, width, height);
		if (bitmap != nullptr)
		{
			HGDIOBJ oldBitmap = SelectObject(buffer, bitmap);
			if (oldBitmap != nullptr)
			{
				SetViewportOrgEx(buffer, -dirty.left, -dirty.top, nullptr);
				PaintClient(buffer, client, dirty);
				copied = BitBlt(dc, dirty.left, dirty.top, width, height,
					buffer, dirty.left, dirty.top, SRCCOPY);
				SelectObject(buffer, oldBitmap);
			}
			DeleteObject(bitmap);
		}
		DeleteDC(buffer);
	}

	if (!copied)
	{
		PaintClient(dc, client, dirty);
	}
}

void CServerDisplayer::PaintClient(HDC dc, const RECT& client, const RECT& dirty)
{
	const int bannerHeight = GetBannerHeight(client);
	const LONG footerTop = max(0L, client.bottom - FooterHeight);
	const RECT banner = { 0, 0, client.right, bannerHeight };
	const RECT log = { 0, bannerHeight, client.right, footerTop };
	const RECT footer = { 0, footerTop, client.right, client.bottom };

	if (bannerHeight > 0 && dirty.top < banner.bottom)
	{
		PaintBanner(dc, banner);
	}

	HGDIOBJ oldFont = SelectObject(dc, m_fonts.body != nullptr ? m_fonts.body : GetStockObject(DEFAULT_GUI_FONT));
	const int oldBkMode = SetBkMode(dc, TRANSPARENT);
	if (dirty.top < log.bottom && dirty.bottom > log.top)
	{
		PaintLog(dc, log);
	}
	if (dirty.bottom > footer.top)
	{
		PaintStatus(dc, footer);
	}
	SetBkMode(dc, oldBkMode);
	if (oldFont != nullptr)
	{
		SelectObject(dc, oldFont);
	}
}

void CServerDisplayer::PaintBanner(HDC dc, const RECT& banner)
{
	FillSolid(dc, banner, LogBackground);
	HDC source = CreateCompatibleDC(dc);
	if (source == nullptr)
	{
		return;
	}

	HGDIOBJ oldBitmap = SelectObject(source, m_bitmap);
	if (oldBitmap != nullptr)
	{
		const int scaledHeight = MulDiv(banner.right, m_bitmapInfo.bmHeight, m_bitmapInfo.bmWidth);
		int sourceHeight = m_bitmapInfo.bmHeight;
		// Center-crop only when a wide, short window needs room for the log.
		if (banner.bottom < scaledHeight)
		{
			sourceHeight = max(1, MulDiv(banner.bottom, m_bitmapInfo.bmWidth, banner.right));
		}
		const int sourceTop = (m_bitmapInfo.bmHeight - sourceHeight) / 2;
		const int oldStretchMode = SetStretchBltMode(dc, HALFTONE);
		POINT oldBrushOrigin = {};
		SetBrushOrgEx(dc, 0, 0, &oldBrushOrigin);
		StretchBlt(dc, 0, 0, banner.right, banner.bottom, source,
			0, sourceTop, m_bitmapInfo.bmWidth, sourceHeight, SRCCOPY);
		SetBrushOrgEx(dc, oldBrushOrigin.x, oldBrushOrigin.y, nullptr);
		SetStretchBltMode(dc, oldStretchMode);
		SelectObject(source, oldBitmap);
	}
	DeleteDC(source);
}

void CServerDisplayer::PaintLog(HDC dc, const RECT& log)
{
	FillSolid(dc, log, LogBackground);

	TEXTMETRICW metrics = {};
	GetTextMetricsW(dc, &metrics);
	const int lineHeight = max(18L, metrics.tmHeight + 4);
	LogEntry entries[LogLineCount];
	int next;
	{
		std::lock_guard<CCriticalSection> lock(m_logLock);
		memcpy(entries, m_log, sizeof(entries));
		next = m_count;
	}

	RECT heading = {12, log.top + 4, log.right - 12, log.top + 29};
	DrawServerDisplayLine(dc, heading, L"\u8fd0\u884c\u65e5\u5fd7", RGB(230, 232, 236), m_fonts.heading);
	const int firstRow = heading.bottom + 2;
	const int capacity = min(static_cast<int>(LogLineCount), max(0L, (log.bottom - firstRow - 5) / lineHeight));
	const int messageLeft = 12 + ServerDisplayTimeWidth(dc, m_fonts.time) + 12;
	int count = 0;
	while (count < capacity && entries[(next + static_cast<int>(LogLineCount) - 1 - count) % static_cast<int>(LogLineCount)].text[0])
		++count;

	for (int i = 0; i < count; ++i)
	{
		const auto& entry = entries[(next + static_cast<int>(LogLineCount) - count + i) % static_cast<int>(LogLineCount)];
		const std::wstring line = DecodeServerDisplayText(entry.text);
		const int y = firstRow + i * lineHeight;
		const bool hasTimestamp = line.size() >= EventOffset;
		if (hasTimestamp)
		{
			const std::wstring time = line.substr(0, TimestampLength);
			DrawServerDisplayLine(dc, {12, y, messageLeft - 4, y + lineHeight}, time.c_str(), LogTime, m_fonts.time);
		}
		const auto message = LocalizeServerDisplayLog(line.substr(hasTimestamp ? EventOffset : 0));
		DrawServerDisplayLine(dc, {hasTimestamp ? messageLeft : 12, y, log.right - 12, y + lineHeight},
			message.c_str(), GetLogColor(entry.color));
	}
}

void CServerDisplayer::PaintStatus(HDC dc, const RECT& footer)
{
	FillSolid(dc, footer, FooterBackground);

	const wchar_t* status = L"\u542f\u52a8\u4e2d";
	COLORREF indicator = RGB(0x70, 0x77, 0x80);
	if (m_startupFinished)
	{
		if (!m_tcpStarted)
		{
			status = L"\u542f\u52a8\u5931\u8d25";
		}
		else if (!m_udpStarted)
		{
			status = L"\u5fc3\u8df3\u670d\u52a1\u542f\u52a8\u5931\u8d25";
		}
		else if (gServerList.CheckJoinServerState())
		{
			status = L"\u8fd0\u884c\u4e2d";
			indicator = RGB(0x24, 0x84, 0x54);
		}
		else
		{
			status = L"\u5f85\u673a\u4e2d";
			indicator = RGB(0xA5, 0x68, 0x25);
		}
	}

	wchar_t details[64] = L"\u7aef\u53e3 \u2014    \u961f\u5217 \u2014";
	if (m_tcpStarted)
	{
		const DWORD queue = gSocketManager.GetQueueSize();
		if (m_tcpPort == 0)
		{
			swprintf_s(details, L"\u7aef\u53e3 \u81ea\u52a8\u5206\u914d    \u961f\u5217 %lu", queue);
		}
		else
		{
			swprintf_s(details, L"\u7aef\u53e3 %u    \u961f\u5217 %lu", static_cast<unsigned>(m_tcpPort), queue);
		}
	}

	const int dotY = (footer.top + footer.bottom - 8) / 2;
	HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(DC_BRUSH));
	HGDIOBJ oldPen = SelectObject(dc, GetStockObject(NULL_PEN));
	SetDCBrushColor(dc, indicator);
	Ellipse(dc, TextInset, dotY, TextInset + 8, dotY + 8);
	SelectObject(dc, oldPen);
	SelectObject(dc, oldBrush);

	SIZE detailsWidth = {};
	GetTextExtentPoint32W(dc, details, lstrlenW(details), &detailsWidth);
	const LONG statusLeft = TextInset + 16;
	const LONG detailsRight = footer.right - TextInset;
	const LONG detailsLeft = max(statusLeft, detailsRight - detailsWidth.cx);
	RECT statusRect = { statusLeft, footer.top, detailsLeft - TextInset, footer.bottom };
	RECT detailsRect = { detailsLeft, footer.top, detailsRight, footer.bottom };
	const UINT textFormat = DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX;
	SetTextColor(dc, FooterText);
	if (!IsRectEmpty(&statusRect))
	{
		DrawServerDisplayLine(dc, statusRect, status, FooterText, m_fonts.status);
	}
	if (!IsRectEmpty(&detailsRect))
	{
		DrawTextW(dc, details, -1, &detailsRect, textFormat | DT_RIGHT);
	}
}

void CServerDisplayer::LogAddText(eLogColor color, char* text, int size) // OK
{
	PROTECT_START

		m_logLock.lock();
		const int displaySize = min(size, static_cast<int>(LogTextSize) - 1);
		LogEntry& entry = m_log[m_count];
		memcpy(entry.text, text, displaySize);
		entry.text[displaySize] = '\0';
		entry.color = color;
		m_count = (m_count + 1) % LogLineCount;
		m_logLock.unlock();

	PROTECT_FINAL

		gLog.Output(LOG_GENERAL, "%s", text + EventOffset);
}
