// Included in a test-only copy of ZzzScene.cpp after OpenBasicData and FinalBoot.
{
    FILE* trace = fopen("capture/replay.tsv", "wb");
    if (!trace) ExitProcess(10);
    auto capture = [&](const char* name) {
        glFinish();
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        std::vector<unsigned char> rgb(WindowWidth * WindowHeight * 3);
        glReadPixels(0, 0, WindowWidth, WindowHeight, GL_RGB, GL_UNSIGNED_BYTE, rgb.data());
        char path[80];
        sprintf_s(path, "capture/%s.ppm", name);
        FILE* file = fopen(path, "wb");
        if (!file) ExitProcess(11);
        fprintf(file, "P6\n%d %d\n255\n", WindowWidth, WindowHeight);
        for (int y = WindowHeight - 1; y >= 0; --y)
            fwrite(&rgb[y * WindowWidth * 3], 3, WindowWidth, file);
        fclose(file);
    };
    if (!glGenFramebuffersEXT) ExitProcess(14);
    GLuint fbo, color, depth;
    glGenFramebuffersEXT(1, &fbo);
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, fbo);
    glGenRenderbuffersEXT(1, &color);
    glBindRenderbufferEXT(GL_RENDERBUFFER_EXT, color);
    glRenderbufferStorageEXT(GL_RENDERBUFFER_EXT, GL_RGBA8, WindowWidth, WindowHeight);
    glFramebufferRenderbufferEXT(GL_FRAMEBUFFER_EXT, GL_COLOR_ATTACHMENT0_EXT, GL_RENDERBUFFER_EXT, color);
    glGenRenderbuffersEXT(1, &depth);
    glBindRenderbufferEXT(GL_RENDERBUFFER_EXT, depth);
    glRenderbufferStorageEXT(GL_RENDERBUFFER_EXT, GL_DEPTH_COMPONENT24, WindowWidth, WindowHeight);
    glFramebufferRenderbufferEXT(GL_FRAMEBUFFER_EXT, GL_DEPTH_ATTACHMENT_EXT, GL_RENDERBUFFER_EXT, depth);
    glDrawBuffer(GL_COLOR_ATTACHMENT0_EXT);
    glReadBuffer(GL_COLOR_ATTACHMENT0_EXT);
    if (glCheckFramebufferStatusEXT(GL_FRAMEBUFFER_EXT) != GL_FRAMEBUFFER_COMPLETE_EXT) ExitProcess(15);
    CHARACTER& target = CharactersClient[1];
    target.Object.Live = true;
    target.Key = 73;
    target.MonsterIndex = 275;
    LoadBitmap("Interface\\FontTest.tga", BITMAP_FONT + 1);
    LoadBitmap("Interface\\Hit.tga", BITMAP_FONT_HIT, GL_NEAREST, GL_CLAMP_TO_EDGE);
    const int damage[] = {0, 123, 0, 0, 3250};
    const int shield[] = {0, 0, 12, 0, 0};
    const int expected[] = {-1, 123, -2, -1, -2};
    for (int i = 0; i < 5; ++i) {
        gMapManager.WorldActive = i < 2 ? WD_0LORENCIA : WD_18CHAOS_CASTLE;
        Vector((i - 2) * 83.f, 0.f, 0.f, target.Object.Position);
        PRECEIVE_ATTACK packet = {};
        packet.Header = {0xc1, sizeof(packet), PACKET_ATTACK};
        packet.KeyL = 73;
        packet.DamageH = damage[i] >> 8;
        packet.DamageL = damage[i] & 255;
        packet.ShieldDamageL = shield[i];
        TranslateProtocol(PACKET_ATTACK, (BYTE*)&packet, sizeof(packet), FALSE);
        fprintf(trace, "%d\t%d\t%d\t%d\t%d\t%.1f\n", i, gMapManager.WorldActive, damage[i], shield[i], Points[i].Type, Points[i].Scale);
        fflush(trace);
        if (!Points[i].Live || Points[i].Type != expected[i]) ExitProcess(20 + i);
    }
    Vector(0.f, -580.f, 300.f, CameraPosition);
    Vector(-75.f, 0.f, 0.f, CameraAngle);
    CameraFOV = 35.f;
    CameraViewNear = 10.f;
    CameraViewFar = 4000.f;
    CameraTopViewEnable = false;
    for (int frame = 0; frame < 2; ++frame) {
        glClearColor(.10f, .12f, .15f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        BeginOpengl(0, 0, GetWindowsX, GetWindowsY);
        BeginSprite();
        RenderPoints();
        EndSprite();
        EndOpengl();
        capture(frame ? "moving" : "impact");
        for (int n = 0; n < 8; ++n) MovePoints();
    }

    auto shop = g_InGameShopSystem;
    shop->SetScriptVersion(512, 2011, 6);
    if (!shop->ScriptDownload()) ExitProcess(30);
    char packageName[256] = {}, price[256] = {}, productName[256] = {}, unit[256] = {};
    int value = 0;
    if (!shop->GetPackageInfo(145, shop->IGS_PACKAGE_ATT_TYPE_NAME, value, packageName) ||
        !shop->GetPackageInfo(145, shop->IGS_PACKAGE_ATT_TYPE_PRICE, value, price) ||
        !shop->GetProductInfoFromProductSeq(95, shop->IGS_PRODUCT_ATT_TYPE_ITEMNAME, value, productName) ||
        !shop->GetProductInfoFromProductSeq(95, shop->IGS_PRODUCT_ATT_TYPE_USE_LIMIT_PERIOD, value, unit))
        ExitProcess(31);
    char period[280];
    sprintf_s(period, "%d %s", value, unit);
    fprintf(trace, "catalog\t%s\t%s\t%s\t%s\n", packageName, price, productName, period);
    fclose(trace);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    BeginBitmap();
    CMsgBoxIGSBuyConfirm panel;
    panel.SetPos(150, 120);
    panel.Initialize(6780, 145, 13, 0, 508, packageName, price, period);
    panel.Render();
    capture("package");
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    char singlePrice[256];
    if (!shop->GetProductInfoFromPriceSeq(95, 153, shop->IGS_PRODUCT_ATT_TYPE_PRICE, value, singlePrice)) ExitProcess(32);
    panel.Initialize(6750, 145, 13, 153, 508, productName, singlePrice, period);
    panel.Render();
    EndBitmap();
    capture("product");
    BeginBitmap();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    class LoginFrame : public CLoginWin { public: using CLoginWin::RenderControls; };
    LoginFrame login;
    login.Create();
    login.SetPosition(140, 90);
    login.RenderControls();
    capture("login");
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    SEASON3B::CNewUIHelpWindow help;
    help.AutoUpdateIndex();
    help.Render();
    capture("help");
    g_QuestMng.LoadQuestScript();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    g_pRenderText->SetFont(g_hFont);
    g_pRenderText->SetBgColor(0);
    g_pRenderText->SetTextColor(255, 230, 210, 255);
    const char* descriptions[] = {g_QuestMng.GetNPCWords(0x13007f), g_QuestMng.GetSummary(0x13007f),
                                  g_QuestMng.GetSummary(0x14000c), g_QuestMng.GetSummary(0x14001a)};
    const int wordKeys[] = {19048, 19824, 20806, 20816};
    for (int k = 0; k < 4; ++k) {
        if (!descriptions[k] || descriptions[k] != g_QuestMng.GetWords(wordKeys[k])) ExitProcess(40 + k);
        char lines[32][128] = {};
        const int count = DivideStringByPixel(lines[0], 32, 128, descriptions[k], 160);
        for (int j = 0; j < count; ++j)
            g_pRenderText->RenderText(90 + 220 * (k % 2), 80 + 160 * (k / 2) + 15 * j, lines[j]);
    }
    capture("quests");
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    char actualNames[4][256] = {};
    for (int k = 0; k < 4; ++k) {
        if (!shop->GetPackageInfo(135 + k, shop->IGS_PACKAGE_ATT_TYPE_NAME, value, actualNames[k]))
            ExitProcess(45 + k);
    }
    char description[1000] = {};
    if (!shop->GetPackageInfo(136, shop->IGS_PACKAGE_ATT_TYPE_DESCRIPTION, value, description))
        ExitProcess(49);
    char wrapped[20][128] = {};
    int lineCount = DivideStringByPixel(wrapped[0], 20, 128, description, 160, false, '#');
    for (int k = 0; k < 4; ++k)
        g_pRenderText->RenderText(120, 110 + 16*k, actualNames[k]);
    for (int j = 0; j < lineCount; ++j)
        g_pRenderText->RenderText(300, 110 + 16*j, wrapped[j]);
    capture("catalog-conflicts");
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    class OptionFrame : public COptionWin { public: using COptionWin::RenderControls; };
    if (!g_pOption) ExitProcess(51);
    OptionFrame options;
    options.Create();
    options.SetPosition(100, 60);
    options.Show(true);
    options.RenderControls();
    capture("options");
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    PartyNumber = 1;
    Party[0].index = 1;
    Party[0].stepHP = 7;
    Vector(0.f, 0.f, -100.f, target.Object.Position);
    target.Object.BoundingBoxMax[2] = 0.f;
    vec3_t hoverPosition = {0.f, 0.f, 0.f};
    BeginOpengl(0, 0, GetWindowsX, GetWindowsY);
    Projection(hoverPosition, &MouseX, &MouseY);
    EndOpengl();
    g_pRenderText->SetFont(g_hFont);
    g_pRenderText->SetBgColor(0);
    RenderPartyHP();
    capture("party");

    EndBitmap();
    ExitProcess(0);
}
