#pragma once

#include <string>

inline HFONT CreateServerDisplayFont(int height, int weight = FW_NORMAL, const wchar_t* face = L"Microsoft YaHei")
{
    return CreateFontW(-height, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, face);
}

class ServerDisplayFonts
{
public:
    ServerDisplayFonts() = default;
    ServerDisplayFonts(const ServerDisplayFonts&) = delete;
    ServerDisplayFonts& operator=(const ServerDisplayFonts&) = delete;

    ~ServerDisplayFonts()
    {
        DeleteObject(body);
        DeleteObject(heading);
        DeleteObject(status);
        DeleteObject(time);
    }

    HFONT body = CreateServerDisplayFont(14);
    HFONT heading = CreateServerDisplayFont(17, FW_BOLD);
    HFONT status = CreateServerDisplayFont(16, FW_BOLD);
    HFONT time = CreateServerDisplayFont(13, FW_NORMAL, L"Consolas");
};

inline void DrawServerDisplayLine(HDC dc, RECT bounds, const wchar_t* text, COLORREF color,
    HFONT font = nullptr, UINT alignment = DT_LEFT)
{
    if (IsRectEmpty(&bounds))
        return;

    const HGDIOBJ previousFont = font ? SelectObject(dc, font) : nullptr;
    SetTextColor(dc, color);
    DrawTextW(dc, text, -1, &bounds, alignment | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
    if (previousFont)
        SelectObject(dc, previousFont);
}

inline int ServerDisplayTimeWidth(HDC dc, HFONT font)
{
    const HGDIOBJ previousFont = font ? SelectObject(dc, font) : nullptr;
    SIZE size = {};
    GetTextExtentPoint32W(dc, L"00:00:00", 8, &size);
    if (previousFont)
        SelectObject(dc, previousFont);
    return size.cx;
}

inline std::wstring LocalizeServerDisplayLog(std::wstring message)
{
    const struct { const wchar_t* original; const wchar_t* translated; } tags[] =
    {
        {L"[SocketManager]", L"[\u7f51\u7edc\u670d\u52a1]"},
        {L"[SocketManagerUdp]", L"[\u5fc3\u8df3\u901a\u4fe1]"},
        {L"[QueryManager]", L"[\u6570\u636e\u5e93]"},
    };
    for (const auto& tag : tags)
    {
        const size_t length = lstrlenW(tag.original);
        if (message.compare(0, length, tag.original) == 0)
        {
            message.replace(0, length, tag.translated);
            break;
        }
    }

    // Translate the configured default names in service registration and status messages.
    // Custom names and file logs retain their original text.
    if (message.compare(0, 6, L"[\u670d\u52a1\u8fde\u63a5]") == 0 ||
        message.compare(0, 7, L"[\u670d\u52a1\u5668\u5217\u8868]") == 0)
    {
        const struct { const wchar_t* original; const wchar_t* translated; } names[] =
        {
            {L"GameServerCS", L"\u653b\u57ce\u670d"},
            {L"GameServer", L"\u666e\u901a\u670d"},
        };
        for (const auto& name : names)
        {
            const size_t position = message.find(name.original);
            if (position == std::wstring::npos || position == 0)
                continue;

            const size_t end = position + lstrlenW(name.original);
            if (end < message.size() &&
                ((message[position - 1] == L' ' && message[end] == L'\uff08') ||
                 (message[position - 1] == L'\uff08' && message[end] == L'\uff0c')))
            {
                message.replace(position, end - position, name.translated);
                break;
            }
        }
    }
    return message;
}

inline std::wstring DecodeServerDisplayText(const char* text, int byteCount = -1)
{
    UINT codePage = CP_UTF8;
    DWORD flags = MB_ERR_INVALID_CHARS;
    int length = MultiByteToWideChar(codePage, flags, text, byteCount, nullptr, 0);
    if (length == 0)
    {
        codePage = CP_ACP;
        flags = 0;
        length = MultiByteToWideChar(codePage, flags, text, byteCount, nullptr, 0);
    }
    if (length == 0)
        return {};

    std::wstring result(length, L'\0');
    MultiByteToWideChar(codePage, flags, text, byteCount, &result[0], length);
    if (byteCount == -1)
        result.pop_back();
    return result;
}

inline void DrawServerDisplayText(HDC dc, int x, int y, const char* text, int byteCount)
{
    const auto wideText = DecodeServerDisplayText(text, byteCount);
    TextOutW(dc, x, y, wideText.c_str(), static_cast<int>(wideText.size()));
}
