// ServerDisplayer.cpp: implementation of the CServerDisplayer class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "../../Util/ServerDisplayText.h"
#include "ServerDisplayer.h"
#include "CustomArena.h"
#include "GameMain.h"
#include "Log.h"
#include "Protect.h"
#include "resource.h"
#include "ServerInfo.h"
#include "User.h"

#if(GAMESERVER_TYPE==1)
#include "CastleSiege.h"
#else
#include "Kanturu.h"
#endif

CServerDisplayer gServerDisplayer;

namespace
{
	const COLORREF LogBackground = RGB(0x15, 0x17, 0x1A);
	const COLORREF LogText = RGB(0xE6, 0xE8, 0xEC);
	const COLORREF Muted = RGB(0xAC, 0xB2, 0xB8);
	const COLORREF Green = RGB(0x89, 0xD4, 0xA5);
	const COLORREF Warning = RGB(0xED, 0xC2, 0x86);
	const COLORREF Blue = RGB(0xAB, 0xC4, 0xDE);
	const COLORREF Divider = RGB(0x33, 0x37, 0x3D);
	const COLORREF StatusBackground = RGB(0xED, 0xEF, 0xF2);
	const COLORREF StatusText = RGB(0x2B, 0x32, 0x3A);
	const COLORREF StatusConnected = RGB(0x25, 0x62, 0x44);
	const COLORREF StatusDisconnected = RGB(0x80, 0x48, 0x15);

	const int Padding = 12;
	const int Gutter = 12;
	const int StripHeight = 32;
	const int HeadingHeight = 26;
	const int LogRowHeight = 21;
	const int EventRowHeight = 21;
	const int PhaseRowHeight = 25;
	const int SectionGap = 4;
	const int EventValueGap = 8;
	const int MinEventPanelWidth = 410;
	// Reserve the three headings, eleven fixed event rows, and two arena rows.
	const int MinDashboardHeight = Padding + 3 * HeadingHeight + 13 * EventRowHeight + 2 * SectionGap;

#if(GAMESERVER_TYPE==1)
	const wchar_t* const DefaultServerRole = L"\u653b\u57ce\u670d";
#else
	const wchar_t* const DefaultServerRole = L"\u666e\u901a\u670d";
#endif

	void Fill(HDC dc, const RECT& bounds, COLORREF color)
	{
		SetDCBrushColor(dc, color);
		FillRect(dc, &bounds, (HBRUSH)GetStockObject(DC_BRUSH));
	}

	LONG TextWidth(HDC dc, const wchar_t* text)
	{
		SIZE size = {};
		GetTextExtentPoint32W(dc, text, lstrlenW(text), &size);
		return size.cx;
	}

	void DrawHeading(HDC dc, HFONT font, RECT bounds, const wchar_t* title)
	{
		bounds.bottom = (std::min)(bounds.bottom, bounds.top + HeadingHeight);
		DrawServerDisplayLine(dc, bounds, title, Blue, font);
	}

	LONG DrawCountdown(HDC dc, HFONT timeFont, const RECT& bounds, int seconds, COLORREF color)
	{
		wchar_t time[9];
		swprintf_s(time, L"%02d:%02d:%02d", (seconds / 3600) % 24, (seconds / 60) % 60, seconds % 60);
		const LONG timeLeft = (std::max)(bounds.left, bounds.right - ServerDisplayTimeWidth(dc, timeFont) - 2);
		DrawServerDisplayLine(dc, {timeLeft, bounds.top, bounds.right, bounds.bottom}, time, color, timeFont, DT_RIGHT);

		if (seconds < 86400)
		{
			return timeLeft;
		}

		wchar_t days[16];
		swprintf_s(days, L"%d\u5929", seconds / 86400);
		const LONG daysRight = timeLeft - 4;
		const LONG daysLeft = (std::max)(bounds.left, daysRight - TextWidth(dc, days) - 2);
		DrawServerDisplayLine(dc, {daysLeft, bounds.top, daysRight, bounds.bottom}, days, color, nullptr, DT_RIGHT);
		return daysLeft;
	}

	void DrawEvent(HDC dc, HFONT timeFont, const RECT& bounds, const wchar_t* name, int seconds,
		const wchar_t* inactive = L"\u672a\u542f\u7528")
	{
		RECT value = bounds;
		value.left += (bounds.right - bounds.left) / 3;
		if (seconds > 0)
		{
			value.left = DrawCountdown(dc, timeFont, value, seconds, seconds < 300 ? Warning : LogText);
		}
		else
		{
			const wchar_t* status = (seconds == 0) ? L"\u8fdb\u884c\u4e2d" : inactive;
			const LONG valueWidth = (std::max)(TextWidth(dc, status), static_cast<LONG>(ServerDisplayTimeWidth(dc, timeFont)));
			value.left = (std::max)(value.left, value.right - valueWidth - 2);
			DrawServerDisplayLine(dc, value, status, seconds == 0 ? Green : Muted, nullptr, DT_RIGHT);
		}

		DrawServerDisplayLine(dc, {bounds.left, bounds.top, value.left - EventValueGap, bounds.bottom}, name, LogText);
	}

	void DrawEventCell(HDC dc, HFONT timeFont, const RECT& bounds, LONG top, int column, int row,
		const wchar_t* name, int seconds)
	{
		const LONG split = (bounds.left + bounds.right) / 2;
		const LONG left = (column == 0) ? bounds.left : split + Gutter / 2;
		const LONG right = (column == 0) ? split - Gutter / 2 : bounds.right;
		const LONG y = top + row * EventRowHeight;
		if (y + EventRowHeight <= bounds.bottom)
		{
			DrawEvent(dc, timeFont, {left, y, right, y + EventRowHeight}, name, seconds);
		}
	}

	COLORREF DisplayLogColor(eLogColor color)
	{
		switch (color)
		{
			case LOG_GREEN:
				return Green;
			case LOG_RED:
			case LOG_BOT:
			case LOG_USER:
			case LOG_ALERT:
			case LOG_ORANGE:
			case LOG_YELLOW:
				return Warning;
			case LOG_BLUE:
			case LOG_EVENT:
			case LOG_PURPLE:
			case LOG_DARK_BLUE:
				return Blue;
			case LOG_GRAY:
				return Muted;
			default:
				return LogText;
		}
	}

	std::wstring LocalizeGameServerLog(std::wstring text, bool hasTimestamp)
	{
		if (!hasTimestamp)
		{
			if (text == L"Nemesis Team - www.nemesisemulator.com")
				return L"\u6d85\u58a8\u897f\u65af\u56e2\u961f";

			const size_t suffix = text.find(L"\u7684\u5165\u4fb5\u5c06");
			if (suffix == std::wstring::npos)
				return text;

			const struct { const wchar_t* name; const wchar_t* translation; } invasions[] =
			{
				{L"Skeleton King", L"\u9ab7\u9ac5\u738b"},
				{L"Red Dragon", L"\u7ea2\u9f99"},
				{L"Dourados", L"\u9ec4\u91d1\u9f99"},
				{L"White Wizard", L"\u767d\u5deb\u5e08"},
				{L"New Year", L"\u65b0\u5e74\u6d3b\u52a8"},
				{L"Rabbits", L"\u5154\u5b50\u5165\u4fb5"},
				{L"Summer", L"\u590f\u65e5\u6d3b\u52a8"},
				{L"Christmas", L"\u5723\u8bde\u6d3b\u52a8"},
			};
			for (const auto& invasion : invasions)
			{
				if (text.compare(0, suffix, invasion.name) == 0)
					return text.replace(0, suffix, invasion.translation);
			}
			return text;
		}

		const struct { const wchar_t* prefix; const wchar_t* translation; } tags[] =
		{
			{L"[CastleSiege]", L"[\u7f57\u5170\u653b\u57ce]"},
			{L"[MapServerMng]", L"[\u5730\u56fe\u670d\u52a1]"},
			{L"[ObjectManager]", L"[\u5bf9\u8c61\u7ba1\u7406]"},
		};
		for (const auto& tag : tags)
		{
			const size_t length = lstrlenW(tag.prefix);
			if (text.compare(0, length, tag.prefix) == 0)
			{
				return text.replace(0, length, tag.translation);
			}
		}
		return LocalizeServerDisplayLog(text);
	}

	template<size_t TextSize, size_t LineCount>
	void AddDisplayLog(std::mutex& lock, ServerDisplayLogLine<TextSize> (&lines)[LineCount],
		int& next, eLogColor color, const char* text, int size, bool hasTimestamp)
	{
		ServerDisplayLogLine<TextSize> line = {};
		line.color = color;

		if (hasTimestamp && size >= 9)
		{
			for (int i = 0; i < 8; ++i)
			{
				line.time[i] = static_cast<wchar_t>(text[i]);
			}
			text += 9;
			size -= 9;
		}
		else if (!hasTimestamp)
		{
			SYSTEMTIME now;
			GetLocalTime(&now);
			swprintf_s(line.time, L"%02d:%02d:%02d", now.wHour, now.wMinute, now.wSecond);
		}

		const auto displayText = LocalizeGameServerLog(DecodeServerDisplayText(text, size), hasTimestamp);
		wcsncpy_s(line.text, displayText.c_str(), _TRUNCATE);

		const std::lock_guard<std::mutex> guard(lock);
		lines[next] = line;
		next = (next + 1) % static_cast<int>(LineCount);
	}

	template<size_t TextSize, size_t LineCount>
	void DrawLogSection(HDC dc, HFONT headingFont, HFONT timeFont, const RECT& bounds, const wchar_t* title,
		std::mutex& lock, const ServerDisplayLogLine<TextSize> (&lines)[LineCount], const int& next)
	{
		DrawHeading(dc, headingFont, bounds, title);
		const int capacity = (std::min)(static_cast<int>(LineCount),
			static_cast<int>((bounds.bottom - bounds.top - HeadingHeight) / LogRowHeight));
		if (capacity <= 0)
		{
			return;
		}

		ServerDisplayLogLine<TextSize> visible[LineCount];
		int count = 0;
		{
			const std::lock_guard<std::mutex> guard(lock);
			int index = next;
			while (count < capacity)
			{
				index = (index + static_cast<int>(LineCount) - 1) % static_cast<int>(LineCount);
				if (lines[index].text[0] == L'\0' && lines[index].time[0] == L'\0')
				{
					break;
				}
				visible[count++] = lines[index];
			}
		}

		const LONG timestampRight = (std::min)(bounds.right, bounds.left + ServerDisplayTimeWidth(dc, timeFont) + 2);
		LONG y = bounds.top + HeadingHeight;
		for (int i = count - 1; i >= 0; --i)
		{
			DrawServerDisplayLine(dc, {bounds.left, y, timestampRight, y + LogRowHeight}, visible[i].time, Muted, timeFont);
			DrawServerDisplayLine(dc, {timestampRight + 8, y, bounds.right, y + LogRowHeight}, visible[i].text, DisplayLogColor(visible[i].color));
			y += LogRowHeight;
		}
	}

#if(GAMESERVER_TYPE==1)
	const wchar_t* SiegePhaseName(int phase)
	{
		static const wchar_t* const names[] =
		{
			L"\u7b49\u5f85\u4e00", L"\u6218\u76df\u767b\u8bb0", L"\u7b49\u5f85\u4e8c", L"\u767b\u8bb0\u57ce\u4e3b\u6807\u8bb0", L"\u7b49\u5f85\u4e09",
			L"\u516c\u544a", L"\u653b\u57ce\u51c6\u5907", L"\u653b\u57ce\u5f00\u59cb", L"\u653b\u57ce\u7ed3\u675f", L"\u5168\u90e8\u7ed3\u675f"
		};
		if (phase < CASTLESIEGE_STATE_IDLE_1 || phase > CASTLESIEGE_STATE_ENDCYCLE)
		{
			return L"\u7b49\u5f85\u8f7d\u5165";
		}
		return names[phase - CASTLESIEGE_STATE_IDLE_1];
	}
#endif
}

std::wstring GetGameServerDisplayName()
{
	const auto name = DecodeServerDisplayText(gServerInfo.m_ServerName);
	if (name == L"GameServer")
	{
		return L"\u666e\u901a\u670d";
	}
	if (name == L"GameServerCS")
	{
		return L"\u653b\u57ce\u670d";
	}
	return name.empty() ? DefaultServerRole : name;
}

CServerDisplayer::CServerDisplayer()
{
	std::fill_n(this->EventInvasion, _countof(this->EventInvasion), -1);
	std::fill_n(this->EventCustomArena, _countof(this->EventCustomArena), -1);
}

CServerDisplayer::~CServerDisplayer()
{
	if (this->m_font) DeleteObject(this->m_font);
	if (this->m_headingFont) DeleteObject(this->m_headingFont);
	if (this->m_statusFont) DeleteObject(this->m_statusFont);
	if (this->m_timeFont) DeleteObject(this->m_timeFont);
	if (this->m_hBitmap) DeleteObject(this->m_hBitmap);
}

void CServerDisplayer::Create(HWND hWnd)
{
	this->m_hwnd = hWnd;
	const HINSTANCE instance = (HINSTANCE)GetWindowLongPtrW(hWnd, GWLP_HINSTANCE);
	this->m_hBitmap = LoadBitmapW(instance, MAKEINTRESOURCEW(IDB_BITMAP2));
	if (this->m_hBitmap)
	{
		GetObjectW(this->m_hBitmap, sizeof(this->m_bitmap), &this->m_bitmap);
	}

	this->m_font = CreateServerDisplayFont(14);
	this->m_headingFont = CreateServerDisplayFont(17, FW_BOLD);
	this->m_statusFont = CreateServerDisplayFont(16, FW_BOLD);
	this->m_timeFont = CreateServerDisplayFont(13, FW_NORMAL, L"Consolas");

	this->m_statusBar = CreateWindowExW(0, STATUSCLASSNAMEW, nullptr, WS_CHILD | WS_VISIBLE | CCS_BOTTOM,
		0, 0, 0, 0, hWnd, (HMENU)IDC_STATUSBAR, instance, nullptr);
	if (this->m_statusBar && this->m_font)
	{
		SendMessageW(this->m_statusBar, WM_SETFONT, (WPARAM)this->m_font, FALSE);
	}
}

void CServerDisplayer::Init(HWND hWnd) // OK
{
	PROTECT_START

		this->m_hwnd = hWnd;

	CreateDirectoryA("Logs", NULL);

	PROTECT_FINAL

		gLog.AddLog(1, "Logs/LOG");
	gLog.AddLog(gServerInfo.m_WriteChatLog, "Logs/CHAT_LOG");
	gLog.AddLog(gServerInfo.m_WriteCommandLog, "Logs/COMMAND_LOG");
	gLog.AddLog(gServerInfo.m_WriteTradeLog, "Logs/TRADE_LOG");
	gLog.AddLog(gServerInfo.m_WriteConnectLog, "Logs/CONNECT_LOG");
	gLog.AddLog(gServerInfo.m_WriteHackLog, "Logs/HACK_LOG");
	gLog.AddLog(gServerInfo.m_WriteCashShopLog, "Logs/CASH_SHOP_LOG");
	gLog.AddLog(gServerInfo.m_WriteChaosMixLog, "Logs/CHAOS_MIX_LOG");
	gLog.AddLog(1, "Logs/LUA_LOG");
}

void CServerDisplayer::Resize()
{
	if (this->m_statusBar)
	{
		SendMessageW(this->m_statusBar, WM_SIZE, 0, 0);
		RECT bounds;
		GetClientRect(this->m_hwnd, &bounds);
		int edges[] = {bounds.right * 31 / 100, bounds.right * 47 / 100, bounds.right * 63 / 100,
			bounds.right * 77 / 100, -1};
		SendMessageW(this->m_statusBar, SB_SETPARTS, _countof(edges), (LPARAM)edges);
		this->UpdateStatusBar();
	}
	InvalidateRect(this->m_hwnd, nullptr, FALSE);
}

void CServerDisplayer::UpdateStatusBar()
{
	if (!this->m_statusBar)
	{
		return;
	}

	wchar_t text[96];
	const auto edition = DecodeServerDisplayText(GAMESERVER_NAME);
	swprintf_s(text, L"\u7248\u672c EX%d \u00b7 %ls \u00b7 \u66f4\u65b0 %d", GAMESERVER_UPDATE,
		edition == L"Premium" ? L"\u9ad8\u7ea7\u7248" : edition.c_str(), UPDATE_GAMING);
	SendMessageW(this->m_statusBar, SB_SETTEXTW, 0 | SBT_NOBORDERS, (LPARAM)text);

	swprintf_s(text, L"\u79bb\u7ebf\u6446\u644a %d", gObjOffStore);
	SendMessageW(this->m_statusBar, SB_SETTEXTW, 1 | SBT_NOBORDERS, (LPARAM)text);

	swprintf_s(text, L"\u79bb\u7ebf\u6302\u673a %d", gObjOffAttack);
	SendMessageW(this->m_statusBar, SB_SETTEXTW, 2 | SBT_NOBORDERS, (LPARAM)text);

	swprintf_s(text, L"\u673a\u5668\u4eba %d", gObjTotalBot);
	SendMessageW(this->m_statusBar, SB_SETTEXTW, 3 | SBT_NOBORDERS, (LPARAM)text);

	swprintf_s(text, L"\u602a\u7269 %d/%d", gObjTotalMonster, MAX_OBJECT_MONSTER);
	SendMessageW(this->m_statusBar, SB_SETTEXTW, 4 | SBT_NOBORDERS, (LPARAM)text);
}

int CServerDisplayer::GetContentLayout(RECT& content, int& artHeight) const
{
	GetClientRect(this->m_hwnd, &content);
	RECT footer = {};
	if (this->m_statusBar)
	{
		GetClientRect(this->m_statusBar, &footer);
	}
	content.bottom = (std::max)(0L, content.bottom - footer.bottom);
	artHeight = 0;
	if (this->m_bitmap.bmWidth > 0 && this->m_bitmap.bmHeight > 0)
	{
		artHeight = MulDiv(content.right, this->m_bitmap.bmHeight, this->m_bitmap.bmWidth);
	}
	return (std::min)(artHeight, (std::max)(0, static_cast<int>(content.bottom) - StripHeight - MinDashboardHeight));
}

void CServerDisplayer::Run()
{
	if (Conectar == 0)
	{
		const auto serverName = GetGameServerDisplayName();
		wchar_t title[256];
		swprintf_s(title, L"[\u6e38\u620f\u670d\u52a1] %ls\uff08\u5728\u7ebf\uff1a%d\uff09 \u5947\u8ff9 MU %ls",
			serverName.c_str(), gObjTotalUser, GAMESERVER_SEASON);
		SetWindowTextW(this->m_hwnd, title);
	}

	this->UpdateStatusBar();

	RECT content;
	int artHeight;
	content.top = this->GetContentLayout(content, artHeight);
	InvalidateRect(this->m_hwnd, &content, FALSE);
}

void CServerDisplayer::Paint(HDC dc, const RECT& dirty)
{
	if (IsRectEmpty(&dirty))
	{
		return;
	}

	RECT content;
	int artHeight;
	const int stripTop = this->GetContentLayout(content, artHeight);

	HDC buffer = CreateCompatibleDC(dc);
	HBITMAP frame = buffer ? CreateCompatibleBitmap(dc, dirty.right - dirty.left, dirty.bottom - dirty.top) : nullptr;
	HGDIOBJ previousBitmap = frame ? SelectObject(buffer, frame) : nullptr;
	if (previousBitmap)
	{
		SetViewportOrgEx(buffer, -dirty.left, -dirty.top, nullptr);
		this->PaintContent(buffer, content, dirty, artHeight, stripTop);
		BitBlt(dc, dirty.left, dirty.top, dirty.right - dirty.left, dirty.bottom - dirty.top,
			buffer, dirty.left, dirty.top, SRCCOPY);
		SelectObject(buffer, previousBitmap);
	}
	else
	{
		this->PaintContent(dc, content, dirty, artHeight, stripTop);
	}

	if (frame) DeleteObject(frame);
	if (buffer) DeleteDC(buffer);
}

void CServerDisplayer::PaintContent(HDC dc, const RECT& content, const RECT& dirty, int artHeight, int stripTop)
{
	const HGDIOBJ previousFont = SelectObject(dc, this->m_font ? this->m_font : GetStockObject(DEFAULT_GUI_FONT));
	const int previousBkMode = SetBkMode(dc, TRANSPARENT);
	Fill(dc, dirty, LogBackground);

	if (dirty.top < stripTop + StripHeight)
	{
		this->PaintHeader(dc, content.right, artHeight, stripTop, dirty.top < stripTop);
	}

	const LONG top = stripTop + StripHeight + Padding / 2;
	const LONG bottom = content.bottom - Padding / 2;
	if (bottom > top && dirty.bottom > top)
	{
		const LONG split = (std::min)(content.right / 2, (std::max)(0L, content.right - MinEventPanelWidth - 2 * Padding));
		Fill(dc, {split, top, split + 1, bottom}, Divider);
		this->PaintLogs(dc, {Padding, top, split - Padding, bottom});
		this->PaintEvents(dc, {split + Padding, top, content.right - Padding, bottom});
	}

	SetBkMode(dc, previousBkMode);
	SelectObject(dc, previousFont);
}

void CServerDisplayer::PaintHeader(HDC dc, int width, int artHeight, int stripTop, bool paintArt)
{
	if (paintArt)
	{
		HDC artDC = CreateCompatibleDC(dc);
		if (artDC)
		{
			HGDIOBJ previousBitmap = SelectObject(artDC, this->m_hBitmap);
			if (previousBitmap)
			{
				const int savedDC = SaveDC(dc);
				if (savedDC)
				{
					// Keep the full-width scale when a wide, short window needs to crop the art.
					IntersectClipRect(dc, 0, 0, width, stripTop);
					SetStretchBltMode(dc, HALFTONE);
					SetBrushOrgEx(dc, 0, 0, nullptr);
					StretchBlt(dc, 0, (stripTop - artHeight) / 2, width, artHeight, artDC,
						0, 0, this->m_bitmap.bmWidth, this->m_bitmap.bmHeight, SRCCOPY);
					RestoreDC(dc, savedDC);
				}
				SelectObject(artDC, previousBitmap);
			}
			DeleteDC(artDC);
		}
	}

	const LONG bottom = stripTop + StripHeight;
	Fill(dc, {0, stripTop, width, bottom}, StatusBackground);

	const bool joinConnected = gJoinServerConnection.CheckState() != 0;
	const bool dataConnected = gDataServerConnection.CheckState() != 0;
	DrawServerDisplayLine(dc, {Padding, stripTop, width * 15 / 100 - Gutter, bottom},
		joinConnected && dataConnected ? GAMESERVER_STATUS_MODE : GAMESERVER_STATUS, StatusText, this->m_statusFont);
	DrawServerDisplayLine(dc, {width * 15 / 100, stripTop, width * 33 / 100 - Gutter, bottom},
		joinConnected ? L"\u767b\u5f55\u670d \u5df2\u8fde\u63a5" : L"\u767b\u5f55\u670d \u672a\u8fde\u63a5",
		joinConnected ? StatusConnected : StatusDisconnected, this->m_statusFont);
	DrawServerDisplayLine(dc, {width * 33 / 100, stripTop, width * 51 / 100 - Gutter, bottom},
		dataConnected ? L"\u6570\u636e\u670d \u5df2\u8fde\u63a5" : L"\u6570\u636e\u670d \u672a\u8fde\u63a5",
		dataConnected ? StatusConnected : StatusDisconnected, this->m_statusFont);

	wchar_t online[48];
	int maxUsers = gServerInfo.m_ServerMaxUserNumber;
	if (Conectar == 1)
	{
		maxUsers = (std::min)(maxUsers, 100);
	}
	swprintf_s(online, L"\u5728\u7ebf %d/%d", gObjTotalUser, maxUsers);
	DrawServerDisplayLine(dc, {width * 51 / 100, stripTop, width * 72 / 100 - Gutter, bottom},
		online, StatusText, this->m_statusFont);

	wchar_t mode[32];
	swprintf_s(mode, L"%ls  %ls", DefaultServerRole, GAMESERVER_SEASON);
	DrawServerDisplayLine(dc, {width * 72 / 100, stripTop, width - Padding, bottom}, mode, StatusText, nullptr, DT_RIGHT);
}

void CServerDisplayer::PaintLogs(HDC dc, RECT bounds)
{
	const LONG height = bounds.bottom - bounds.top;
	const LONG connectTop = bounds.top + height * 55 / 100;
	const LONG globalTop = bounds.top + height * 79 / 100;
	const HFONT headingFont = this->m_headingFont;

	DrawLogSection(dc, headingFont, this->m_timeFont, {bounds.left, bounds.top, bounds.right, connectTop - 1},
		L"\u8fd0\u884c\u65e5\u5fd7", this->m_logLock, this->m_log, this->m_count);
	Fill(dc, {bounds.left, connectTop - 1, bounds.right, connectTop}, Divider);
	DrawLogSection(dc, headingFont, this->m_timeFont, {bounds.left, connectTop, bounds.right, globalTop - 1},
		L"\u8fde\u63a5\u65e5\u5fd7", this->m_logLock, this->m_logConnect, this->m_countConnect);
	Fill(dc, {bounds.left, globalTop - 1, bounds.right, globalTop}, Divider);
	DrawLogSection(dc, headingFont, this->m_timeFont, {bounds.left, globalTop, bounds.right, bounds.bottom},
		L"\u5168\u670d\u516c\u544a", this->m_logLock, this->m_logGlobal, this->m_countGlobal);
}

void CServerDisplayer::PaintEvents(HDC dc, RECT bounds)
{
	const HFONT headingFont = this->m_headingFont;
	const HFONT timeFont = this->m_timeFont;
	LONG y = bounds.top + HeadingHeight;

#if(GAMESERVER_TYPE==1)
	DrawHeading(dc, headingFont, bounds, L"\u7f57\u5170\u653b\u57ce");
	const int phase = this->EventCsState;
	const bool configured = gServerInfo.m_CastleSiegeEvent != 0;
	const bool phaseKnown = phase >= CASTLESIEGE_STATE_IDLE_1 && phase <= CASTLESIEGE_STATE_ENDCYCLE;
	const wchar_t* currentPhaseLabel = L"\u5f53\u524d\u9636\u6bb5";
	const LONG phaseLeft = bounds.left + TextWidth(dc, currentPhaseLabel) + Gutter;
	DrawServerDisplayLine(dc, {bounds.left, y, phaseLeft, y + PhaseRowHeight}, currentPhaseLabel, LogText);
	DrawServerDisplayLine(dc, {phaseLeft, y, bounds.right, y + PhaseRowHeight},
		configured ? SiegePhaseName(phase) : L"\u672a\u542f\u7528", configured && phaseKnown ? Green : Muted,
		this->m_statusFont);

	y += PhaseRowHeight;
	DrawServerDisplayLine(dc, {bounds.left, y, phaseLeft, y + PhaseRowHeight}, L"\u4e0b\u4e00\u9636\u6bb5", LogText);
	if (configured && phaseKnown)
	{
		const int next = (phase == CASTLESIEGE_STATE_ENDCYCLE) ? CASTLESIEGE_STATE_IDLE_1 : phase + 1;
		const auto color = this->EventCs < 300 ? Warning : Blue;
		const LONG countdownLeft = DrawCountdown(dc, timeFont,
			{(phaseLeft + bounds.right) / 2, y, bounds.right, y + PhaseRowHeight}, (std::max)(0, this->EventCs), color);
		DrawServerDisplayLine(dc, {phaseLeft, y, countdownLeft - EventValueGap, y + PhaseRowHeight},
			SiegePhaseName(next), color, this->m_statusFont);
	}
	else
	{
		DrawServerDisplayLine(dc, {phaseLeft, y, bounds.right, y + PhaseRowHeight}, L"\u2014", Muted, this->m_statusFont);
	}

	y += PhaseRowHeight;
	const LONG split = (bounds.left + bounds.right) / 2;
	DrawEvent(dc, timeFont, {bounds.left, y, split - Gutter / 2, y + EventRowHeight}, L"\u72fc\u9b42\u8981\u585e",
		gServerInfo.m_CrywolfEvent ? this->EventCryWolf : -1,
		gServerInfo.m_CrywolfEvent ? L"\u5df2\u542f\u7528" : L"\u672a\u542f\u7528");
	DrawEvent(dc, timeFont, {split + Gutter / 2, y, bounds.right, y + EventRowHeight}, L"\u7f57\u5170\u5ce1\u8c37",
		gServerInfo.m_CastleDeepEvent ? this->EventCastleDeep : -1,
		gServerInfo.m_CastleDeepEvent ? L"\u5df2\u542f\u7528" : L"\u672a\u542f\u7528");
	y += EventRowHeight;
#else
	DrawHeading(dc, headingFont, bounds, L"\u6d3b\u52a8");
	const wchar_t* const names[] =
	{
		L"\u8840\u8272\u57ce\u5821", L"\u6076\u9b54\u5e7f\u573a", L"\u6df7\u6c8c\u57ce\u5821", L"\u5e7b\u5f71\u5bfa\u9662",
		L"\u81ea\u5b9a\u4e49\u5956\u52b1", L"\u81ea\u5b9a\u4e49\u6389\u843d", L"\u574e\u7279\u9c81"
	};
	const int times[] =
	{
		this->EventBc, this->EventDs, this->EventCc, this->EventIt, this->EventCustomBonus,
		this->EventDrop, gServerInfo.m_KanturuEvent ? gKanturu.GetRemainTime() : -1
	};
	const int activityRows = (_countof(names) + 1) / 2;
	for (int i = 0; i < static_cast<int>(_countof(names)); ++i)
	{
		DrawEventCell(dc, timeFont, bounds, y, i / activityRows, i % activityRows, names[i], times[i]);
	}
	y += activityRows * EventRowHeight;
#endif

	y += SectionGap - 1;
	Fill(dc, {bounds.left, y, bounds.right, (std::min)(y + 1, bounds.bottom)}, Divider);
	DrawHeading(dc, headingFont, {bounds.left, y + 1, bounds.right, bounds.bottom}, L"\u602a\u7269\u5165\u4fb5");
	y += HeadingHeight + 1;
	static const wchar_t* const invasionNames[] =
	{
		L"0 \u9ab7\u9ac5\u738b", L"1 \u7ea2\u9f99", L"2 \u9ec4\u91d1\u9f99", L"3 \u767d\u5deb\u5e08", L"4 \u65b0\u5e74\u6d3b\u52a8", L"5 \u5154\u5b50\u5165\u4fb5", L"6 \u590f\u65e5\u6d3b\u52a8",
		L"7 \u8bc5\u5492\u5723\u8bde\u8001\u4eba", L"8 \u81ea\u5b9a\u4e49 1", L"9 \u81ea\u5b9a\u4e49 2", L"10 \u81ea\u5b9a\u4e49 3",
		L"11 \u81ea\u5b9a\u4e49 4", L"12 \u81ea\u5b9a\u4e49 5", L"13 \u81ea\u5b9a\u4e49 6"
	};
	const int invasionRows = _countof(invasionNames) / 2;
	for (int i = 0; i < static_cast<int>(_countof(invasionNames)); ++i)
	{
		DrawEventCell(dc, timeFont, bounds, y, i / invasionRows, i % invasionRows, invasionNames[i], this->EventInvasion[i]);
	}

#if(GAMESERVER_TYPE==0)
	y += invasionRows * EventRowHeight + SectionGap - 1;
	Fill(dc, {bounds.left, y, bounds.right, (std::min)(y + 1, bounds.bottom)}, Divider);
	DrawHeading(dc, headingFont, {bounds.left, y + 1, bounds.right, bounds.bottom}, L"\u81ea\u5b9a\u4e49\u7ade\u6280\u573a");
	y += HeadingHeight + 1;

	const int rows = (bounds.bottom - y) / EventRowHeight;
	if (rows <= 0)
	{
		return;
	}

	int configuredArenas[MAX_CUSTOM_ARENA];
	int scheduledCount = 0;
	for (int i = 0; i < MAX_CUSTOM_ARENA; ++i)
	{
		if (gCustomArena.GetState(i) != CUSTOM_ARENA_STATE_BLANK)
		{
			configuredArenas[scheduledCount++] = i;
		}
	}

	if (scheduledCount == 0)
	{
		DrawServerDisplayLine(dc, {bounds.left, y, bounds.right, y + EventRowHeight},
			L"\u6682\u65e0\u8d5b\u7a0b", Muted);
		return;
	}

	const bool hasOverflow = scheduledCount > rows * 2;
	const int visibleRows = hasOverflow && rows > 1 ? rows - 1 : rows;
	const int visibleCount = (std::min)(scheduledCount, visibleRows * 2);
	for (int i = 0; i < visibleCount; ++i)
	{
		const int index = configuredArenas[i];
		const auto name = DecodeServerDisplayText(gCustomArena.GetArenaName(index));
		wchar_t fallback[32];
		swprintf_s(fallback, L"\u7ade\u6280\u573a %d", index);
		DrawEventCell(dc, timeFont, bounds, y, i / visibleRows, i % visibleRows,
			name.empty() ? fallback : name.c_str(), this->EventCustomArena[index]);
	}

	if (hasOverflow && visibleRows < rows)
	{
		wchar_t summary[40];
		swprintf_s(summary, L"\u53e6\u6709 %d \u4e2a\u7ade\u6280\u573a", scheduledCount - visibleCount);
		const LONG summaryTop = y + visibleRows * EventRowHeight;
		DrawServerDisplayLine(dc, {bounds.left, summaryTop, bounds.right, summaryTop + EventRowHeight}, summary, Muted);
	}
#endif
}

void CServerDisplayer::LogAddText(eLogColor color, char* text, int size) // OK
{
	PROTECT_START

	AddDisplayLog(this->m_logLock, this->m_log, this->m_count, color, text, size, true);

	PROTECT_FINAL

		gLog.Output(LOG_GENERAL, "%s", &text[9]);
}

void CServerDisplayer::LogAddTextConnect(eLogColor color, char* text, int size) // OK
{
	PROTECT_START

	AddDisplayLog(this->m_logLock, this->m_logConnect, this->m_countConnect, color, text, size, true);

	PROTECT_FINAL

		gLog.Output(LOG_GENERAL, "%s", &text[9]);
}

void CServerDisplayer::LogAddTextGlobal(eLogColor color, char* text, int size) // OK
{
	PROTECT_START

	AddDisplayLog(this->m_logLock, this->m_logGlobal, this->m_countGlobal, color, text, size, false);

	PROTECT_FINAL
}
