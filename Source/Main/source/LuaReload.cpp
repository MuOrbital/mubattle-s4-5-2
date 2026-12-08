#include "stdafx.h"
#include "LuaReload.h"
#include "NewUISystem.h"
#include "LuaLoadImage.h"
#include "Interfaces.h"
#include "Descriptions.h"
#include "CustomWing.h"
#include <ItemPosition.h>
#include <NewOptions.h>
#include <ItemSize.h>

CLuaReload gLuaReload;

void CLuaReload::RestartLua()
{
	if (gProtect->m_MainInfo.ReloadLua == 1)
	{
		gLuaLoadImage.RestartLua();
		gInterface.RestartLua();
		gDescriptions->RestartLua();
		gItemManager->RestartLua();
		gCustomItemPosition.RestartLua();
		gItemNewOption.RestartLua();
		gCustomItemSize.RestartLua();
		gCustomWing.RestartLua();
		g_pChatListBox->AddText("", u8"客户端 Lua 脚本已重新加载。", SEASON3B::TYPE_ERROR_MESSAGE);
	}
}