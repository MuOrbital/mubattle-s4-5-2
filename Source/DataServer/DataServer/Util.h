#pragma once

#include "ServerDisplayer.h"
#include "ServerManager.h"

void ErrorMessageBox(char* message,...);
void LogAdd(eLogColor color,char* text,...);
bool GetCharacterSlot(char CharacterName[5][11],char* name,BYTE* slot);
bool CheckTextSyntax(char* text,int size);
bool CheckCharacterName(char* text, size_t capacity);
std::string CharacterLookupKey(const char* name);
int GetFreeServerIndex();
int SearchFreeServerIndex(int* index,int MinIndex,int MaxIndex,DWORD MinTime);
WORD GetServerCodeByName(char* name);
CServerManager* FindServerByCode(WORD ServerCode);

extern int gServerCount;
