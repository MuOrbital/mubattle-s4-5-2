// Local.cpp: implementation of the Local
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Local.h"

namespace
{
    bool IsCharacterNameCharacter(wchar_t c)
    {
        return (c >= L'0' && c <= L'9') ||
               (c >= L'A' && c <= L'Z') ||
               (c >= L'a' && c <= L'z') ||
               (c >= 0x3400 && c <= 0x4DBF) ||
               (c >= 0x4E00 && c <= 0x9FFF) ||
               (c >= 0xF900 && c <= 0xFAFF);
    }
}

CharacterNameResult EncodeCharacterName(const wchar_t* name, char (&wireName)[MAX_ID_SIZE])
{
    for (const wchar_t* c = name; *c; ++c)
    {
        if (!IsCharacterNameCharacter(*c))
            return CharacterNameResult::InvalidCharacter;
    }

    BOOL usedDefault = FALSE;
    const int size = WideCharToMultiByte(CharacterNameCodePage, WC_NO_BEST_FIT_CHARS,
                                         name, -1, nullptr, 0, nullptr, &usedDefault);
    if (size == 0 || usedDefault)
        return CharacterNameResult::InvalidCharacter;
    // The conversion includes a NUL. The fixed-width field can use all ten bytes.
    if (size - 1 < 2 || size - 1 > MAX_ID_SIZE)
        return CharacterNameResult::InvalidLength;

    char encoded[MAX_ID_SIZE + 1];
    if (WideCharToMultiByte(CharacterNameCodePage, WC_NO_BEST_FIT_CHARS, name, -1,
                            encoded, sizeof(encoded), nullptr, &usedDefault) != size || usedDefault)
        return CharacterNameResult::InvalidCharacter;

    wchar_t decoded[MAX_ID_SIZE + 1];
    if (MultiByteToWideChar(CharacterNameCodePage, MB_ERR_INVALID_CHARS, encoded, -1,
                            decoded, MAX_ID_SIZE + 1) == 0 || wcscmp(decoded, name) != 0)
        return CharacterNameResult::InvalidCharacter;

    memset(wireName, 0, sizeof(wireName));
    memcpy(wireName, encoded, size - 1);
    return CharacterNameResult::Valid;
}

std::wstring DecodeCharacterName(const char* wireName)
{
    const int size = static_cast<int>(strnlen(wireName, MAX_ID_SIZE));
    if (size == 0)
        return {};

    wchar_t decoded[MAX_ID_SIZE];
    const int length = MultiByteToWideChar(CharacterNameCodePage, MB_ERR_INVALID_CHARS,
                                          wireName, size, decoded, MAX_ID_SIZE);
    if (length == 0)
        return L"\uFFFD";
    return std::wstring(decoded, length);
}

std::string CharacterNameToUtf8(const char* wireName)
{
    const std::wstring name = DecodeCharacterName(wireName);
    char utf8[MAX_ID_SIZE * 3 + 1];
    const int size = WideCharToMultiByte(CP_UTF8, 0, name.c_str(), -1, utf8, sizeof(utf8), nullptr, nullptr);
    return size > 0 ? std::string(utf8, size - 1) : std::string();
}


bool CheckSpecialText(char *Text)
{
	for ( unsigned char *lpszCheck = ( unsigned char*)Text; *lpszCheck; ++lpszCheck)
	{
		if ( 1 == _mbclen( lpszCheck))
		{
			if( !(48 <= *lpszCheck && *lpszCheck < 58) && !(65 <= *lpszCheck && *lpszCheck < 91) && !(97 <= *lpszCheck && *lpszCheck < 123) )
 			{
				return ( true);
			}
		}
		else
		{
			return ( true);
		}
	}
	return false;
}
