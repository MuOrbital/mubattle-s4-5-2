#include "stdafx.h"
#include "../../Util/ServerDisplayText.h"
#include "CharacterManager.h"
#include "ServerManager.h"
#include "Util.h"
#include "ThemidaSDK.h"

int gServerCount = 0;

void ErrorMessageBox(char* message,...) // OK
{
	VM_START

	char buff[256];

	memset(buff,0,sizeof(buff));

	va_list arg;
	va_start(arg,message);
	vsprintf_s(buff,message,arg);
	va_end(arg);

	MessageBoxW(0, DecodeServerDisplayText(buff).c_str(), L"\u9519\u8bef", MB_OK | MB_ICONERROR);

	VM_END

	ExitProcess(0);
}

void LogAdd(eLogColor color,char* text,...) // OK
{
	tm today;
	time_t ltime;
	time(&ltime);

	if(localtime_s(&today,&ltime) != 0)
	{
		return;
	}

	char time[32];

	if(asctime_s(time,sizeof(time),&today) != 0)
	{
		return;
	}

	char temp[1024];

	va_list arg;
	va_start(arg,text);
	vsprintf_s(temp,text,arg);
	va_end(arg);

	char log[1024];

	wsprintf(log,"%.8s %s",&time[11],temp);

	gServerDisplayer.LogAddText(color,log,strlen(log));
}

std::string CharacterLookupKey(const char* name)
{
	std::string key(name);
	for (size_t index = 0; index < key.size(); ++index)
	{
		const unsigned char byte = static_cast<unsigned char>(key[index]);
		if (IsDBCSLeadByteEx(936, byte) && index + 1 < key.size())
			++index;
		else if (byte >= 'A' && byte <= 'Z')
			key[index] = static_cast<char>(byte + ('a' - 'A'));
	}
	return key;
}

bool GetCharacterSlot(char CharacterName[5][11],char* name,BYTE* slot) // OK
{
	const std::string key = CharacterLookupKey(name);
	for(int n=0;n < 5;n++)
	{
		if(CharacterLookupKey(CharacterName[n]) == key)
		{
			(*slot) = n;
			return 1;
		}
	}

	return 0;
}

bool CheckTextSyntax(char* text,int size) // OK
{
	for(int n=0;n < size;n++)
	{
		if(text[n] == 0x20 || text[n] == 0x22 || text[n] == 0x27)
		{
			return 0;
		}
	}

	return 1;
}

bool CheckCharacterName(char* text, size_t capacity)
{
	const size_t length = strnlen_s(text, capacity);
	if (length == 0 || length > 10 || length == capacity)
		return false;

	wchar_t decoded[11] = {};
	const int count = MultiByteToWideChar(936, MB_ERR_INVALID_CHARS, text,
		static_cast<int>(length), decoded, _countof(decoded));
	if (count == 0)
		return false;

	for (int index = 0; index < count; ++index)
	{
		const wchar_t character = decoded[index];
		if (character <= L' ' || character == L'\x7f' || character == L'\'' || character == L'"')
			return false;
	}

	return true;
}

int GetFreeServerIndex() // OK
{
	int index = -1;
	int count = gServerCount;

	if(SearchFreeServerIndex(&index,0,MAX_SERVER,10000) != 0)
	{
		return index;
	}

	for(int n=0;n < MAX_SERVER;n++)
	{
		if(gServerManager[count].CheckState() == 0)
		{
			return count;
		}
		else
		{
			count = (((++count)>=MAX_SERVER)?0:count);
		}
	}

	return -1;
}

int SearchFreeServerIndex(int* index,int MinIndex,int MaxIndex,DWORD MinTime) // OK
{
	DWORD CurOnlineTime = 0;
	DWORD MaxOnlineTime = 0;

	for(int n=MinIndex;n < MaxIndex;n++)
	{
		if(gServerManager[n].CheckState() == 0 && gServerManager[n].CheckAlloc() != 0)
		{
			if((CurOnlineTime=(GetTickCount()-gServerManager[n].m_OnlineTime)) > MinTime && CurOnlineTime > MaxOnlineTime)
			{
				(*index) = n;
				MaxOnlineTime = CurOnlineTime;
			}
		}
	}

	return (((*index)==-1)?0:1);
}

WORD GetServerCodeByName(char* name) // OK
{
	CHARACTER_INFO CharacterInfo;

	if(gCharacterManager.GetCharacterInfo(&CharacterInfo,name) == 0)
	{
		return 0xFFFF;
	}
	else
	{
		return CharacterInfo.GameServerCode;
	}
}

CServerManager* FindServerByCode(WORD ServerCode) // OK
{
	for(int n=0;n < MAX_SERVER;n++)
	{
		if(gServerManager[n].CheckState() != 0 && gServerManager[n].m_ServerCode == ServerCode)
		{
			return &gServerManager[n];
		}
	}

	return 0;
}
