#pragma once

#include "UIWindows.h"
#include "ZzzOpenglUtil.h"

// Use the same 640x480 logical coordinates as the result panel or button.
inline void DrawEventCaption(float x, float y, float width, float height, const char* text,
                             HFONT font, float alpha = 1.0f)
{
    if (alpha <= 0.0f)
        return;
    BYTE opacity = static_cast<BYTE>(255 * (alpha < 1.f ? alpha : 1.f));
    DWORD previousText = g_pRenderText->GetTextColor();
    DWORD previousBack = g_pRenderText->GetBgColor();
    HFONT previousFont = static_cast<HFONT>(GetCurrentObject(g_pRenderText->GetFontDC(), OBJ_FONT));
    EnableAlphaTest();
    g_pRenderText->SetFont(font);
    // Draw the backing and glyphs separately. The text texture needs a white modulation color.
    glColor4ub(28, 20, 14, opacity);
    RenderColor(x, y, width, height);
    EndRenderColor();
    g_pRenderText->SetBgColor(0);
    g_pRenderText->SetTextColor(255, 222, 159, opacity);
    SIZE extent;
    g_pMultiLanguage->_GetTextExtentPoint32(g_pRenderText->GetFontDC(), text, lstrlenA(text), &extent);
    int top = static_cast<int>(y + (height - extent.cy / g_fScreenRate_y) * 0.5f);
    g_pRenderText->RenderText(static_cast<int>(x), top, text, static_cast<int>(width), 0, RT3_SORT_CENTER);
    g_pRenderText->SetFont(previousFont);
    g_pRenderText->SetTextColor(previousText);
    g_pRenderText->SetBgColor(previousBack);
}

// All three event banners occupy the top-left of a 512 x 128 texture.
// Copy the frame around the original lettering so the English cannot bleed through during a fade.
inline void DrawEventBanner(int texture, float x, float y, float width, float height,
                            float left, float top, float right, float bottom,
                            const char* caption, float alpha)
{
    auto slice = [&](float sx, float sy, float w, float h)
    {
        RenderBitmap(texture, x + sx, y + sy, w, h, sx / 512.f, sy / 128.f, w / 512.f, h / 128.f);
    };
    glColor4f(1, 1, 1, alpha);
    slice(0, 0, width, top);
    slice(0, bottom, width, height - bottom);
    slice(0, top, left, bottom - top);
    slice(right, top, width - right, bottom - top);
    DrawEventCaption(x + left, y + top, right - left, bottom - top, caption, g_hFontBig, alpha);
}
