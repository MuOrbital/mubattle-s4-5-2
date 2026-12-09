#include "stdafx.h"
#include "InvasionInfo.h"
#include "MultiLanguage.h"
#include "MuHelperDefines.h"
#include "NewUICommon.h"
#include "NewUIQuestProgress.h"
#include "NewUIWindowMenu.h"
#include "ZzzInfomation.h"

CInvasionInfo gInvasionInfo;

using namespace SEASON3B;

extern float g_fScreenRate_x;
extern float g_fScreenRate_y;

static const int INVASION_MAX_COUNT = 30;
static const float INVASION_OPEN_FRAME_WIDTH = 160.0f;
static const float INVASION_OPEN_FRAME_HEIGHT = 22.0f;
static const float INVASION_COLLAPSED_FRAME_HEIGHT = 25.0f;
// The cap texture's first row is the removed outer black line. Shift one unit up so the silver edge meets the screen top.
static const float INVASION_FRAME_TOP = -1.0f;
static const float INVASION_WINDOW_WIDTH = 190.0f;
static const float INVASION_WINDOW_TOP = 64.0f;
static const float INVASION_WINDOW_BOTTOM = 45.0f;
static const float INVASION_WINDOW_SIDE_W = 21.0f;
static const float INVASION_WINDOW_SIDE_H = 10.0f;
static const int BITMAP_INVASION_WIN_BACK = 542142;
static const int BITMAP_INVASION_WIN_TOP = 542143;
static const int BITMAP_INVASION_WIN_LEFT = 542144;
static const int BITMAP_INVASION_WIN_RIGHT = 542145;
static const int BITMAP_INVASION_WIN_BOTTOM = 542146;
static const float INVASION_FRAME_CAP_WIDTH = 22.0f;
static const float INVASION_FRAME_TEXT_PAD = 8.0f;
static const float INVASION_COLLAPSED_MIN_WIDTH = 180.0f;
static const float INVASION_COLLAPSED_SCREEN_MARGIN = 60.0f;
static const float INVASION_TABLE_GAP = 4.0f;
static const float INVASION_ARROW_WIDTH = 17.0f;
static const float INVASION_ARROW_HEIGHT = 18.0f;
static const float INVASION_OPEN_ARROW_MARGIN = 3.0f;
static const float INVASION_COLLAPSED_ARROW_MARGIN = 8.0f;
static const float INVASION_TITLE_GAP = 10.0f;
static const float INVASION_TITLE_INSET = INVASION_COLLAPSED_ARROW_MARGIN + INVASION_ARROW_WIDTH + INVASION_TITLE_GAP;

static float InvasionClampFloat(float value, float minimum, float maximum)
{
	if (value < minimum)
	{
		return minimum;
	}

	if (value > maximum)
	{
		return maximum;
	}

	return value;
}

// Private copies. The coordinate bar keeps the original textures.
static const int BITMAP_INVASION_FRAME_A = 542140;
static const int BITMAP_INVASION_FRAME_B = 542141;

static void InvasionClearOuterBlack(BITMAP_t* image)
{
	if (image == 0 || image->Buffer == 0 || image->TextureNumber == 0)
	{
		return;
	}

	const int pitch = (int)image->Width;
	const int realW = (int)image->RealWidth;
	const int realH = (int)image->RealHeight;

	for (int y = 0; y < realH; ++y)
	{
		// Rows 2-13 are the bar's own black center. Black outside that band is an edge.
		const bool interior = (y >= 2 && y <= 13);
		unsigned char* row = image->Buffer + (y * pitch * 4);

		for (int x = 0; x < realW; ++x)
		{
			unsigned char* pixel = row + (x * 4);
			const int peak = (pixel[0] > pixel[1] ? pixel[0] : pixel[1]);
			const int brightest = (peak > pixel[2] ? peak : pixel[2]);

			if (interior == false && brightest < 48)
			{
				pixel[0] = 160;
				pixel[1] = 160;
				pixel[2] = 160;
				pixel[3] = 0;
			}
		}
	}

	glBindTexture(GL_TEXTURE_2D, image->TextureNumber);
	glTexImage2D(GL_TEXTURE_2D, 0, 4, pitch, (int)image->Height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image->Buffer);
}

static void InvasionEnsureFrameTextures()
{
	static bool loaded = false;

	if (loaded != false)
	{
		return;
	}

	LoadBitmap("Interface\\Minimap_positionA.tga", BITMAP_INVASION_FRAME_A, GL_LINEAR);
	LoadBitmap("Interface\\Minimap_positionB.tga", BITMAP_INVASION_FRAME_B, GL_LINEAR);
	LoadBitmap("Interface\\newui_msgbox_back.jpg", BITMAP_INVASION_WIN_BACK, GL_LINEAR);
	LoadBitmap("Interface\\newui_option_top.tga", BITMAP_INVASION_WIN_TOP, GL_LINEAR);
	LoadBitmap("Interface\\newui_option_back06(L).tga", BITMAP_INVASION_WIN_LEFT, GL_LINEAR);
	LoadBitmap("Interface\\newui_option_back06(R).tga", BITMAP_INVASION_WIN_RIGHT, GL_LINEAR);
	LoadBitmap("Interface\\newui_item_back03.tga", BITMAP_INVASION_WIN_BOTTOM, GL_LINEAR);
	InvasionClearOuterBlack(&Bitmaps[BITMAP_INVASION_FRAME_A]);
	InvasionClearOuterBlack(&Bitmaps[BITMAP_INVASION_FRAME_B]);
	loaded = true;
}

static void InvasionTableRect(float frameX, float frameY, float frameW, float frameH, int monsterCount, float& x, float& y, float& w, float& h)
{
	float logicalWidth = ((g_fScreenRate_x > 0.0f) ? ((float)WindowWidth / g_fScreenRate_x) : 640.0f);
	w = INVASION_WINDOW_WIDTH;
	x = frameX + ((frameW - w) / 2.0f);
	y = frameY + frameH + INVASION_TABLE_GAP;

	if (x < 0.0f)
	{
		x = 0.0f;
	}

	if ((x + w) > logicalWidth)
	{
		x = logicalWidth - w;
	}

	if (x < 0.0f)
	{
		x = 0.0f;
	}

	float body = 8.0f + ((monsterCount > 0) ? ((float)monsterCount * 12.0f) : 12.0f) + 6.0f;
	int tiles = (int)ceilf(body / INVASION_WINDOW_SIDE_H);

	if (tiles < 1)
	{
		tiles = 1;
	}

	h = INVASION_WINDOW_TOP + (tiles * INVASION_WINDOW_SIDE_H) + INVASION_WINDOW_BOTTOM;
}

static void InvasionRenderWindow(float x, float y, float height)
{
	float sideSpan = height - INVASION_WINDOW_TOP - INVASION_WINDOW_BOTTOM;
	int tiles = (int)((sideSpan / INVASION_WINDOW_SIDE_H) + 0.5f);

	if (tiles < 1)
	{
		tiles = 1;
	}

	EnableAlphaTest();
	SEASON3B::RenderImage(BITMAP_INVASION_WIN_BACK, x, y, INVASION_WINDOW_WIDTH, height);
	SEASON3B::RenderImage(BITMAP_INVASION_WIN_TOP, x, y, INVASION_WINDOW_WIDTH, INVASION_WINDOW_TOP);

	for (int i = 0; i < tiles; ++i)
	{
		float sideY = y + INVASION_WINDOW_TOP + (i * INVASION_WINDOW_SIDE_H);
		SEASON3B::RenderImage(BITMAP_INVASION_WIN_LEFT, x, sideY, INVASION_WINDOW_SIDE_W, INVASION_WINDOW_SIDE_H);
		SEASON3B::RenderImage(BITMAP_INVASION_WIN_RIGHT, x + INVASION_WINDOW_WIDTH - INVASION_WINDOW_SIDE_W, sideY, INVASION_WINDOW_SIDE_W, INVASION_WINDOW_SIDE_H);
	}

	SEASON3B::RenderImage(BITMAP_INVASION_WIN_BOTTOM, x, y + INVASION_WINDOW_TOP + (tiles * INVASION_WINDOW_SIDE_H), INVASION_WINDOW_WIDTH, INVASION_WINDOW_BOTTOM);
}

static void InvasionRenderFrame(float x, float y, float width, float height)
{
	const float cap = INVASION_FRAME_CAP_WIDTH;
	const float midX = x + cap;
	const float midW = width - (cap * 2.0f);

	EnableAlphaTest();
	SEASON3B::RenderImage(BITMAP_INVASION_FRAME_A, x, y, cap, height);
	SEASON3B::RenderImage(BITMAP_INVASION_FRAME_B, midX, y, midW, height, 0.1f, 0.0f, 22.4f / 32.0f, 25.0f / 32.0f);

	BITMAP_t* capImage = &Bitmaps[BITMAP_INVASION_FRAME_A];
	const float u0 = 0.5f / (float)capImage->Width;
	const float u1 = (cap - 0.5f) / (float)capImage->Width;
	const float v0 = 0.5f / (float)capImage->Height;
	const float v1 = (height - 0.5f) / (float)capImage->Height;
	RenderBitmap(BITMAP_INVASION_FRAME_A, x + width - cap, y, cap, height, u1, v0, u0 - u1, v1 - v0, true, true);
}

CInvasionInfo::CInvasionInfo()
{
	this->m_CurrentIndex = -1;
	this->m_OpenTable = false;
	this->m_LastTick = GetTickCount();
	this->m_ClickTick = 0;
	this->m_CustomPosition = false;
	this->m_Dragging = false;
	this->m_DragMoved = false;
	this->m_FrameX = 0.0f;
	this->m_FrameY = 0.0f;
	this->m_DragStartX = 0.0f;
	this->m_DragStartY = 0.0f;
	this->m_DragLastX = 0.0f;
	this->m_DragLastY = 0.0f;
	this->m_MouseX = 0.0f;
	this->m_MouseY = 0.0f;
}

void CInvasionInfo::GCInvasionInfoRecv(BYTE* lpMsg, int size)
{
	if (lpMsg == 0 || size < (int)sizeof(PMSG_INVASION_INFO_RECV))
	{
		return;
	}

	PMSG_INVASION_INFO_RECV* lpRecv = (PMSG_INVASION_INFO_RECV*)lpMsg;

	if (lpRecv->Index < 0 || lpRecv->Index >= INVASION_MAX_COUNT)
	{
		return;
	}

	if (lpRecv->RemainTime <= 0 || lpRecv->count <= 0)
	{
		this->m_InvasionInfo.erase(lpRecv->Index);

		if (this->m_CurrentIndex == lpRecv->Index)
		{
			this->SelectFirstActive();
		}

		return;
	}

	int offset = sizeof(PMSG_INVASION_INFO_RECV);
	int maxCount = (size - offset) / sizeof(INVASION_CLIENT_MONSTER_INFO);
	int count = lpRecv->count;

	if (count > maxCount)
	{
		count = maxCount;
	}

	INVASION_CLIENT_INFO info;
	info.Index = lpRecv->Index;
	info.TimeRemaining = (DWORD)lpRecv->RemainTime;
	memset(info.Name, 0, sizeof(info.Name));
	memcpy(info.Name, lpRecv->Name, sizeof(info.Name) - 1);
	info.MonsterInfo.clear();

	for (int n = 0; n < count; n++)
	{
		INVASION_CLIENT_MONSTER_INFO* lpMonster = (INVASION_CLIENT_MONSTER_INFO*)(lpMsg + offset);
		offset += sizeof(INVASION_CLIENT_MONSTER_INFO);

		if (lpMonster->MonsterCount <= 0)
		{
			continue;
		}

		INVASION_CLIENT_MONSTER_INFO monster;
		monster.MonsterIndex = lpMonster->MonsterIndex;
		monster.MonsterCount = lpMonster->MonsterCount;
		monster.Monster_Kill = lpMonster->Monster_Kill;

		if (monster.Monster_Kill < 0)
		{
			monster.Monster_Kill = 0;
		}

		if (monster.Monster_Kill > monster.MonsterCount)
		{
			monster.Monster_Kill = monster.MonsterCount;
		}

		info.MonsterInfo[monster.MonsterIndex] = monster;
	}

	if (info.MonsterInfo.empty() != 0)
	{
		this->m_InvasionInfo.erase(info.Index);
		return;
	}

	this->m_InvasionInfo[info.Index] = info;

	if (this->m_CurrentIndex == -1 || this->m_InvasionInfo.find(this->m_CurrentIndex) == this->m_InvasionInfo.end())
	{
		this->SelectFirstActive();
	}
}

void CInvasionInfo::GCInvasionKillRecv(PMSG_INVASION_KILL_RECV* lpMsg)
{
	if (lpMsg == 0)
	{
		return;
	}

	std::map<int, INVASION_CLIENT_INFO>::iterator invasion = this->m_InvasionInfo.find(lpMsg->Index);

	if (invasion == this->m_InvasionInfo.end())
	{
		return;
	}

	INVASION_CLIENT_MONSTER_INFO monster;
	monster.MonsterIndex = lpMsg->MonsterIndex;
	monster.Monster_Kill = lpMsg->Monster_Kill;
	monster.MonsterCount = lpMsg->MonsterCount;

	if (monster.MonsterCount <= 0)
	{
		invasion->second.MonsterInfo.erase(monster.MonsterIndex);
		return;
	}

	if (monster.Monster_Kill < 0)
	{
		monster.Monster_Kill = 0;
	}

	if (monster.Monster_Kill > monster.MonsterCount)
	{
		monster.Monster_Kill = monster.MonsterCount;
	}

	invasion->second.MonsterInfo[monster.MonsterIndex] = monster;

	bool finished = true;

	for (std::map<int, INVASION_CLIENT_MONSTER_INFO>::iterator it = invasion->second.MonsterInfo.begin(); it != invasion->second.MonsterInfo.end(); it++)
	{
		if (it->second.MonsterCount > 0 && it->second.Monster_Kill < it->second.MonsterCount)
		{
			finished = false;
			break;
		}
	}

	if (finished != false)
	{
		int removedIndex = invasion->first;
		this->m_InvasionInfo.erase(invasion);

		if (this->m_CurrentIndex == removedIndex)
		{
			this->SelectFirstActive();
		}
	}
}

void CInvasionInfo::Update()
{
	DWORD currentTick = GetTickCount();

	if ((currentTick - this->m_LastTick) < 1000)
	{
		return;
	}

	DWORD elapsedSeconds = (currentTick - this->m_LastTick) / 1000;
	this->m_LastTick += (elapsedSeconds * 1000);

	for (std::map<int, INVASION_CLIENT_INFO>::iterator it = this->m_InvasionInfo.begin(); it != this->m_InvasionInfo.end();)
	{
		if (it->second.TimeRemaining > elapsedSeconds)
		{
			it->second.TimeRemaining -= elapsedSeconds;
			it++;
		}
		else
		{
			int removedIndex = it->first;
			std::map<int, INVASION_CLIENT_INFO>::iterator remove = it;
			it++;
			this->m_InvasionInfo.erase(remove);

			if (this->m_CurrentIndex == removedIndex)
			{
				this->SelectFirstActive();
			}
		}
	}
}

void CInvasionInfo::Draw()
{
	if (SceneFlag != MAIN_SCENE)
	{
		return;
	}

	INVASION_CLIENT_INFO* lpInfo = this->GetCurrentInvasion();

	if (lpInfo == 0)
	{
		return;
	}

	float frameX;
	float frameY;
	float frameW;
	float frameH;
	this->GetFrame(lpInfo->Name, frameX, frameY, frameW, frameH, 0);

	g_pRenderText->SetFont(g_hFontBold);
	g_pRenderText->SetBgColor(0, 0, 0, 0);
	g_pRenderText->SetTextColor(255, 220, 120, 255);

	InvasionEnsureFrameTextures();
	InvasionRenderFrame(frameX, frameY, frameW, frameH);

	const int titleX = (int)(frameX + INVASION_FRAME_CAP_WIDTH);
	const int titleWidth = (int)(frameW - (INVASION_FRAME_CAP_WIDTH * 2.0f));
	// Same inset as the coordinate bar. The visible black is the upper part of the 25-tall slot.
	const int titleY = (int)frameY + 7;
	g_pRenderText->RenderText(titleX, titleY, lpInfo->Name, titleWidth, 0, RT3_SORT_CENTER);

	if (this->m_OpenTable == false)
	{
		return;
	}

	float tableX;
	float tableY;
	float tableW;
	float tableH;
	InvasionTableRect(frameX, frameY, frameW, frameH, (int)lpInfo->MonsterInfo.size(), tableX, tableY, tableW, tableH);
	InvasionRenderWindow(tableX, tableY, tableH);

	DWORD totalSeconds = lpInfo->TimeRemaining;
	DWORD hours = totalSeconds / 3600;
	DWORD minutes = (totalSeconds / 60) % 60;
	DWORD seconds = totalSeconds % 60;

	char text[128];
	sprintf_s(text, u8"%s\uFF1A%02u:%02u:%02u", GlobalText[865], hours, minutes, seconds);
	g_pRenderText->SetFont(g_hFontBold);
	g_pRenderText->SetTextColor(255, 220, 120, 255);
	g_pRenderText->RenderText((int)tableX, (int)(tableY + 10.0f), text, (int)tableW, 0, RT3_SORT_CENTER);

	int line = 0;

	for (std::map<int, INVASION_CLIENT_MONSTER_INFO>::iterator it = lpInfo->MonsterInfo.begin(); it != lpInfo->MonsterInfo.end(); it++)
	{
		char fallbackName[32];
		char* monsterName = getMonsterName(it->second.MonsterIndex);

		if (monsterName == 0 || strlen(monsterName) == 0)
		{
			strcpy(fallbackName, u8"\u602A\u7269");
			monsterName = fallbackName;
		}

		g_pRenderText->SetFont(g_hFont);
		g_pRenderText->SetTextColor(235, 235, 235, 255);
		g_pRenderText->RenderText((int)(tableX + 28.0f), (int)(tableY + INVASION_WINDOW_TOP + 6.0f + line), monsterName, 110, 0, RT3_SORT_LEFT);

		sprintf(text, "%d/%d", it->second.Monster_Kill, it->second.MonsterCount);
		g_pRenderText->SetTextColor(80, 255, 160, 255);
		g_pRenderText->RenderText((int)(tableX + tableW - 68.0f), (int)(tableY + INVASION_WINDOW_TOP + 6.0f + line), text, 40, 0, RT3_SORT_RIGHT);

		line += 12;
	}
}

bool CInvasionInfo::Mouse(MOUSEHOOKSTRUCTEX* Mouse, WPARAM wParam)
{
	if (SceneFlag != MAIN_SCENE)
	{
		return false;
	}

	POINT cursor = Mouse->pt;
	ScreenToClient(g_hWnd, &cursor);
	cursor = ClientToLayout(cursor);
	this->m_MouseX = (float)cursor.x / ((g_fScreenRate_x > 0.0f) ? g_fScreenRate_x : 1.0f);
	this->m_MouseY = (float)cursor.y / ((g_fScreenRate_y > 0.0f) ? g_fScreenRate_y : 1.0f);

	INVASION_CLIENT_INFO* lpInfo = this->GetCurrentInvasion();

	if (lpInfo == 0)
	{
		this->m_Dragging = false;
		return false;
	}

	float frameX;
	float frameY;
	float frameW;
	float frameH;
	this->GetFrame(lpInfo->Name, frameX, frameY, frameW, frameH);

	float tableX;
	float tableY;
	float tableW;
	float tableH;
	InvasionTableRect(frameX, frameY, frameW, frameH, (int)lpInfo->MonsterInfo.size(), tableX, tableY, tableW, tableH);
	int activeCount = this->GetActiveCount();

	bool overFrame = this->IsMouseIn(frameX, frameY, frameW, frameH);
	bool overTable = (this->m_OpenTable != false && this->IsMouseIn(tableX, tableY, tableW, tableH));
	bool overPrevious = false;
	bool overNext = false;

	if (wParam == WM_MOUSEMOVE && this->m_Dragging != false)
	{
		float sideOffset = ((this->m_OpenTable != false && tableW > frameW) ? ((tableW - frameW) / 2.0f) : 0.0f);
		float minX = sideOffset;
		float logicalWidth = ((g_fScreenRate_x > 0.0f) ? ((float)WindowWidth / g_fScreenRate_x) : 640.0f);
		float logicalHeight = ((g_fScreenRate_y > 0.0f) ? ((float)WindowHeight / g_fScreenRate_y) : 480.0f);
		float maxX = logicalWidth - frameW - sideOffset;
		float visibleHeight = frameH + ((this->m_OpenTable != false) ? (INVASION_TABLE_GAP + tableH) : 0.0f);
		float maxY = logicalHeight - visibleHeight;
		float deltaX = this->m_MouseX - this->m_DragLastX;
		float deltaY = this->m_MouseY - this->m_DragLastY;

		if (maxX < minX)
		{
			maxX = minX;
		}

		if (maxY < 0.0f)
		{
			maxY = 0.0f;
		}

		if (fabs(deltaX) > (logicalWidth / 2.0f))
		{
			deltaX = 0.0f;
		}

		if (fabs(deltaY) > (logicalHeight / 2.0f))
		{
			deltaY = 0.0f;
		}

		this->m_FrameX += deltaX;
		this->m_FrameY += deltaY;
		this->m_DragLastX = this->m_MouseX;
		this->m_DragLastY = this->m_MouseY;

		if (this->m_FrameX < minX)
		{
			this->m_FrameX = minX;
		}
		else if (this->m_FrameX > maxX)
		{
			this->m_FrameX = maxX;
		}

		if (this->m_FrameY < INVASION_FRAME_TOP)
		{
			this->m_FrameY = INVASION_FRAME_TOP;
		}
		else if (this->m_FrameY > maxY)
		{
			this->m_FrameY = maxY;
		}

		if (fabs(this->m_MouseX - this->m_DragStartX) > 2.0f || fabs(this->m_MouseY - this->m_DragStartY) > 2.0f)
		{
			this->m_DragMoved = true;
		}

		return true;
	}

	if (wParam != WM_LBUTTONDOWN && wParam != WM_LBUTTONUP)
	{
		return false;
	}

	if (wParam == WM_LBUTTONDOWN && overFrame != false && overPrevious == false && overNext == false)
	{
		this->m_CustomPosition = true;
		this->m_Dragging = true;
		this->m_DragMoved = false;
		this->m_FrameX = frameX;
		this->m_FrameY = frameY;
		this->m_DragStartX = this->m_MouseX;
		this->m_DragStartY = this->m_MouseY;
		this->m_DragLastX = this->m_MouseX;
		this->m_DragLastY = this->m_MouseY;
		return true;
	}

	if (wParam == WM_LBUTTONDOWN)
	{
		return (overFrame != false || overTable != false);
	}

	bool wasDragging = this->m_Dragging;
	bool wasMoved = this->m_DragMoved;
	this->m_Dragging = false;

	if (overFrame == false && overTable == false && wasDragging == false)
	{
		return false;
	}

	if (overPrevious != false)
	{
		if (activeCount > 1)
		{
			this->PreviousInvasion();
		}

		return true;
	}

	if (overNext != false)
	{
		if (activeCount > 1)
		{
			this->NextInvasion();
		}

		return true;
	}

	if (wasDragging != false && wasMoved == false)
	{
		this->m_OpenTable = !this->m_OpenTable;

		float centerX = frameX + (frameW / 2.0f);
		this->GetFrame(lpInfo->Name, frameX, frameY, frameW, frameH);
		float logicalWidth = ((g_fScreenRate_x > 0.0f) ? ((float)WindowWidth / g_fScreenRate_x) : 640.0f);
		float logicalHeight = ((g_fScreenRate_y > 0.0f) ? ((float)WindowHeight / g_fScreenRate_y) : 480.0f);
		float visibleHeight = frameH + (this->m_OpenTable ? (INVASION_TABLE_GAP + tableH) : 0.0f);
		float maxX = logicalWidth - frameW;
		float maxY = logicalHeight - visibleHeight;
		this->m_FrameX = InvasionClampFloat(centerX - (frameW / 2.0f), 0.0f, ((maxX > 0.0f) ? maxX : 0.0f));
		this->m_FrameY = InvasionClampFloat(frameY, INVASION_FRAME_TOP, ((maxY > INVASION_FRAME_TOP) ? maxY : INVASION_FRAME_TOP));

		return true;
	}

	return (wasDragging != false || overTable != false);
}

bool CInvasionInfo::CheckMouse()
{
	if (SceneFlag != MAIN_SCENE)
	{
		return false;
	}

	INVASION_CLIENT_INFO* lpInfo = this->GetCurrentInvasion();

	if (lpInfo == 0)
	{
		return false;
	}

	if (this->m_Dragging != false)
	{
		return true;
	}

	float frameX;
	float frameY;
	float frameW;
	float frameH;
	this->GetFrame(lpInfo->Name, frameX, frameY, frameW, frameH);

	if (this->IsMouseIn(frameX, frameY, frameW, frameH) != false)
	{
		return true;
	}

	if (this->m_OpenTable != false)
	{
		float tableX;
		float tableY;
		float tableW;
		float tableH;
		InvasionTableRect(frameX, frameY, frameW, frameH, (int)lpInfo->MonsterInfo.size(), tableX, tableY, tableW, tableH);

		if (this->IsMouseIn(tableX, tableY, tableW, tableH) != false)
		{
			return true;
		}
	}

	return false;
}

void CInvasionInfo::UpdateMouse()
{
	if (this->CheckMouse() == false)
	{
		return;
	}

	MouseOnWindow = true;
}

INVASION_CLIENT_INFO* CInvasionInfo::GetCurrentInvasion()
{
	std::map<int, INVASION_CLIENT_INFO>::iterator it = this->m_InvasionInfo.find(this->m_CurrentIndex);

	if (it == this->m_InvasionInfo.end() || it->second.TimeRemaining == 0 || it->second.MonsterInfo.empty() != 0)
	{
		this->SelectFirstActive();
		it = this->m_InvasionInfo.find(this->m_CurrentIndex);
	}

	if (it == this->m_InvasionInfo.end())
	{
		return 0;
	}

	return &it->second;
}

int CInvasionInfo::GetActiveCount()
{
	int count = 0;

	for (std::map<int, INVASION_CLIENT_INFO>::iterator it = this->m_InvasionInfo.begin(); it != this->m_InvasionInfo.end(); it++)
	{
		if (it->second.TimeRemaining > 0 && it->second.MonsterInfo.empty() == 0)
		{
			count++;
		}
	}

	return count;
}

void CInvasionInfo::SelectFirstActive()
{
	this->m_CurrentIndex = -1;

	for (std::map<int, INVASION_CLIENT_INFO>::iterator it = this->m_InvasionInfo.begin(); it != this->m_InvasionInfo.end(); it++)
	{
		if (it->second.TimeRemaining > 0 && it->second.MonsterInfo.empty() == 0)
		{
			this->m_CurrentIndex = it->first;
			return;
		}
	}
}

void CInvasionInfo::NextInvasion()
{
	if (this->m_InvasionInfo.empty() != 0)
	{
		return;
	}

	bool selectNext = false;

	for (std::map<int, INVASION_CLIENT_INFO>::iterator it = this->m_InvasionInfo.begin(); it != this->m_InvasionInfo.end(); it++)
	{
		if (it->second.TimeRemaining == 0 || it->second.MonsterInfo.empty() != 0)
		{
			continue;
		}

		if (selectNext != false)
		{
			this->m_CurrentIndex = it->first;
			return;
		}

		if (it->first == this->m_CurrentIndex)
		{
			selectNext = true;
		}
	}

	this->SelectFirstActive();
}

void CInvasionInfo::PreviousInvasion()
{
	if (this->m_InvasionInfo.empty() != 0)
	{
		return;
	}

	int previousIndex = -1;
	int lastIndex = -1;
	bool foundCurrent = false;

	for (std::map<int, INVASION_CLIENT_INFO>::iterator it = this->m_InvasionInfo.begin(); it != this->m_InvasionInfo.end(); it++)
	{
		if (it->second.TimeRemaining == 0 || it->second.MonsterInfo.empty() != 0)
		{
			continue;
		}

		lastIndex = it->first;

		if (it->first == this->m_CurrentIndex)
		{
			foundCurrent = true;
			break;
		}

		previousIndex = it->first;
	}

	if (foundCurrent == false)
	{
		this->SelectFirstActive();
		return;
	}

	if (previousIndex != -1)
	{
		this->m_CurrentIndex = previousIndex;
		return;
	}

	for (std::map<int, INVASION_CLIENT_INFO>::iterator it = this->m_InvasionInfo.begin(); it != this->m_InvasionInfo.end(); it++)
	{
		if (it->second.TimeRemaining > 0 && it->second.MonsterInfo.empty() == 0)
		{
			lastIndex = it->first;
		}
	}

	if (lastIndex != -1)
	{
		this->m_CurrentIndex = lastIndex;
	}
}

bool CInvasionInfo::IsMouseIn(float x, float y, float width, float height)
{
	return (this->m_MouseX >= x && this->m_MouseX <= (x + width) && this->m_MouseY >= y && this->m_MouseY <= (y + height));
}

void CInvasionInfo::GetFrame(const char* title, float& x, float& y, float& width, float& height, SIZE* titleSize)
{
	float logicalWidth = ((g_fScreenRate_x > 0.0f) ? ((float)WindowWidth / g_fScreenRate_x) : 640.0f);
	HDC fontDC = g_pRenderText->GetFontDC();
	HGDIOBJ previousFont = SelectObject(fontDC, g_hFontBold);
	SIZE textSize = {};
	g_pMultiLanguage->_GetTextExtentPoint32(fontDC, title, lstrlen(title), &textSize);
	SelectObject(fontDC, previousFont);

	float titleWidth = (g_fScreenRate_x > 0.0f) ? ((float)textSize.cx / g_fScreenRate_x) : 0.0f;
	const float fittedWidth = ceilf(titleWidth) + (INVASION_FRAME_CAP_WIDTH * 2.0f) + (INVASION_FRAME_TEXT_PAD * 2.0f);
	width = InvasionClampFloat(fittedWidth, INVASION_FRAME_CAP_WIDTH * 2.0f + 36.0f, logicalWidth - INVASION_COLLAPSED_SCREEN_MARGIN);
	height = INVASION_COLLAPSED_FRAME_HEIGHT;

	if (titleSize != 0)
	{
		*titleSize = textSize;
	}

	if (this->m_CustomPosition != false)
	{
		float logicalHeight = ((g_fScreenRate_y > 0.0f) ? ((float)WindowHeight / g_fScreenRate_y) : 480.0f);
		float maxX = logicalWidth - width;
		float maxY = logicalHeight - height;

		if (maxX < 0.0f)
		{
			maxX = 0.0f;
		}

		if (maxY < 0.0f)
		{
			maxY = 0.0f;
		}

		this->m_FrameX = InvasionClampFloat(this->m_FrameX, 0.0f, maxX);
		this->m_FrameY = InvasionClampFloat(this->m_FrameY, INVASION_FRAME_TOP, maxY);
		x = this->m_FrameX;
		y = this->m_FrameY;
	}
	else
	{
		x = (logicalWidth / 2.0f) - (width / 2.0f);
		y = INVASION_FRAME_TOP;
	}

	x = floorf(x);
}
