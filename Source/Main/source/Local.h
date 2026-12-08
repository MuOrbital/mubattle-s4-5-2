// Local.h: interface for the Local
//////////////////////////////////////////////////////////////////////
#pragma once

#include <string>

extern bool CheckSpecialText(char *Text);

constexpr unsigned int CharacterNameCodePage = 936;

enum class CharacterNameResult
{
    Valid,
    InvalidLength,
    InvalidCharacter
};

CharacterNameResult EncodeCharacterName(const wchar_t* name, char (&wireName)[MAX_ID_SIZE]);
std::wstring DecodeCharacterName(const char* wireName);
std::string CharacterNameToUtf8(const char* wireName);