#include "stdafx.h"
#include "AutoClick.h"
#include "NewUISystem.h"


bool AutoClickLeft = false;
bool AutoClickRight = false;
HANDLE AutoClickHandle;


void InitAutoClick() // OK
{
    AutoClickHandle = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)AutoClickThread, 0, 0, 0);
}


void WINAPI AutoClickThread() // OK
{
    while (true)
    {
        if (SceneFlag == MAIN_SCENE && GetForegroundWindow() == g_hWnd)
        {
            Sleep(10);


            if (AutoClickLeft == true)
            {
                mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
                Sleep(10);
                mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
            }


            if (AutoClickRight == true)
            {
                mouse_event(MOUSEEVENTF_RIGHTDOWN, 0, 0, 0, 0);
                Sleep(10);
                mouse_event(MOUSEEVENTF_RIGHTUP, 0, 0, 0, 0);
            }
        }
    }
}


void SwitchKeyLeft() // OK
{
    if (SceneFlag == MAIN_SCENE)
    {
        if (AutoClickLeft ^= true)
        {
            g_pChatListBox->AddText("", u8"[F7] 自动点击已开启", SEASON3B::TYPE_SYSTEM_MESSAGE);
        }
        else
        {
            g_pChatListBox->AddText("", u8"[F7] 自动点击已关闭", SEASON3B::TYPE_SYSTEM_MESSAGE);
        }

    }
}


void SwitchKeyRight() // OK
{
    if (SceneFlag == MAIN_SCENE)
    {
        if (AutoClickRight ^= true)
        {
            g_pChatListBox->AddText("", u8"[F9] 自动攻击已开启", SEASON3B::TYPE_SYSTEM_MESSAGE);
        }
        else
        {
            g_pChatListBox->AddText("", u8"[F9] 自动攻击已关闭", SEASON3B::TYPE_SYSTEM_MESSAGE);
        }
    }
}