-- Character names use CP936 across the unchanged 10-byte game protocol.
-- Set the database default to Chinese_PRC_CI_AS before running this transaction.
SET NOCOUNT ON;
SET XACT_ABORT ON;
IF DB_NAME() NOT IN (N'MuOnline', N'MuOnline_ChineseNames_Stage')
    THROW 51000, 'Unexpected database.', 1;
IF CONVERT(sysname, DATABASEPROPERTYEX(DB_NAME(), 'Collation')) <> N'Chinese_PRC_CI_AS'
    THROW 51000, 'Set the database default to Chinese_PRC_CI_AS before converting the columns.', 1;

BEGIN TRY
    BEGIN TRANSACTION;

    CREATE TABLE #NamesBefore (TableName sysname, ColumnName sysname, NameValue nvarchar(500) COLLATE Latin1_General_BIN2, Copies bigint);
    INSERT #NamesBefore SELECT N'AccountCharacter', N'GameID1', CONVERT(nvarchar(500), [GameID1]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[AccountCharacter] GROUP BY CONVERT(nvarchar(500), [GameID1]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'AccountCharacter', N'GameID2', CONVERT(nvarchar(500), [GameID2]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[AccountCharacter] GROUP BY CONVERT(nvarchar(500), [GameID2]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'AccountCharacter', N'GameID3', CONVERT(nvarchar(500), [GameID3]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[AccountCharacter] GROUP BY CONVERT(nvarchar(500), [GameID3]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'AccountCharacter', N'GameID4', CONVERT(nvarchar(500), [GameID4]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[AccountCharacter] GROUP BY CONVERT(nvarchar(500), [GameID4]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'AccountCharacter', N'GameID5', CONVERT(nvarchar(500), [GameID5]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[AccountCharacter] GROUP BY CONVERT(nvarchar(500), [GameID5]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'AccountCharacter', N'GameIDC', CONVERT(nvarchar(500), [GameIDC]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[AccountCharacter] GROUP BY CONVERT(nvarchar(500), [GameIDC]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'CashShopInventory', N'GiftName', CONVERT(nvarchar(500), [GiftName]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[CashShopInventory] GROUP BY CONVERT(nvarchar(500), [GiftName]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'Character', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[Character] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'CustomAttack', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[CustomAttack] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'CustomOffAttack', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[CustomOffAttack] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'EventLeoTheHelper', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[EventLeoTheHelper] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'EventSantaClaus', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[EventSantaClaus] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'Gens_Rank', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[Gens_Rank] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'Gens_Reward', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[Gens_Reward] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'Guild', N'G_Master', CONVERT(nvarchar(500), [G_Master]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[Guild] GROUP BY CONVERT(nvarchar(500), [G_Master]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'GuildMember', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[GuildMember] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'ItemLog', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[ItemLog] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'MarketPlace_Listings', N'SellerName', CONVERT(nvarchar(500), [SellerName]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[MarketPlace_Listings] GROUP BY CONVERT(nvarchar(500), [SellerName]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'MasterSkillTree', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[MasterSkillTree] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'OptionData', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[OptionData] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'QuestKillCount', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[QuestKillCount] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'QuestProgressive_Progress', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[QuestProgressive_Progress] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'QuestProgressive_Status', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[QuestProgressive_Status] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'QuestWorld', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[QuestWorld] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'RankingBloodCastle', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[RankingBloodCastle] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'RankingChaosCastle', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[RankingChaosCastle] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'RankingDevilSquare', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[RankingDevilSquare] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'RankingDuel', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[RankingDuel] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'RankingIllusionTemple', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[RankingIllusionTemple] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'T_CGuid', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[T_CGuid] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'T_FriendList', N'FriendName', CONVERT(nvarchar(500), [FriendName]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[T_FriendList] GROUP BY CONVERT(nvarchar(500), [FriendName]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'T_FriendMail', N'FriendName', CONVERT(nvarchar(500), [FriendName]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[T_FriendMail] GROUP BY CONVERT(nvarchar(500), [FriendName]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'T_FriendMain', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[T_FriendMain] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'T_WaitFriend', N'FriendName', CONVERT(nvarchar(500), [FriendName]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[T_WaitFriend] GROUP BY CONVERT(nvarchar(500), [FriendName]) COLLATE Latin1_General_BIN2;
    INSERT #NamesBefore SELECT N'TrophyMonster', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[TrophyMonster] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    ALTER TABLE [dbo].[QuestProgressive_Progress] DROP CONSTRAINT [FK__QuestProgr__Name__3E681DFB];
    ALTER TABLE [dbo].[Character] DROP CONSTRAINT [PK_Character];
    DROP INDEX [IX_CustomAttack_Name] ON [dbo].[CustomAttack];
    DROP INDEX [IX_CustomOffAttack_Name] ON [dbo].[CustomOffAttack];
    ALTER TABLE [dbo].[EventLeoTheHelper] DROP CONSTRAINT [PK_EventLeoTheHelper];
    ALTER TABLE [dbo].[EventSantaClaus] DROP CONSTRAINT [PK_EventSantaClaus];
    ALTER TABLE [dbo].[Gens_Rank] DROP CONSTRAINT [PK_Gens_Rank];
    ALTER TABLE [dbo].[Gens_Reward] DROP CONSTRAINT [PK_Gens_Reward];
    ALTER TABLE [dbo].[GuildMember] DROP CONSTRAINT [PK_GuildMember];
    ALTER TABLE [dbo].[MasterSkillTree] DROP CONSTRAINT [PK_MasterSkillTree];
    ALTER TABLE [dbo].[OptionData] DROP CONSTRAINT [PK_OptionData];
    ALTER TABLE [dbo].[QuestKillCount] DROP CONSTRAINT [PK_QuestKillCount];
    ALTER TABLE [dbo].[QuestProgressive_Progress] DROP CONSTRAINT [PK__QuestPro__B9901024F24483CD];
    ALTER TABLE [dbo].[QuestProgressive_Status] DROP CONSTRAINT [PK__QuestPro__737584F78CBF54A2];
    ALTER TABLE [dbo].[QuestWorld] DROP CONSTRAINT [PK_QuestWorld];
    ALTER TABLE [dbo].[RankingBloodCastle] DROP CONSTRAINT [PK_RankingBloodCastle];
    ALTER TABLE [dbo].[RankingChaosCastle] DROP CONSTRAINT [PK_RankingChaosCastle];
    ALTER TABLE [dbo].[RankingDevilSquare] DROP CONSTRAINT [PK_RankingDevilSquare];
    ALTER TABLE [dbo].[RankingDuel] DROP CONSTRAINT [PK_RankingDuel];
    ALTER TABLE [dbo].[RankingIllusionTemple] DROP CONSTRAINT [PK_RankingIllusionTemple];
    DROP INDEX [IX_T_CGuid_Name] ON [dbo].[T_CGuid];
    DROP INDEX [IX_T_FriendMain] ON [dbo].[T_FriendMain];

    ALTER TABLE [dbo].[AccountCharacter] ALTER COLUMN [GameID1] varchar(10) COLLATE Chinese_PRC_CI_AS NULL;
    ALTER TABLE [dbo].[AccountCharacter] ALTER COLUMN [GameID2] varchar(10) COLLATE Chinese_PRC_CI_AS NULL;
    ALTER TABLE [dbo].[AccountCharacter] ALTER COLUMN [GameID3] varchar(10) COLLATE Chinese_PRC_CI_AS NULL;
    ALTER TABLE [dbo].[AccountCharacter] ALTER COLUMN [GameID4] varchar(10) COLLATE Chinese_PRC_CI_AS NULL;
    ALTER TABLE [dbo].[AccountCharacter] ALTER COLUMN [GameID5] varchar(10) COLLATE Chinese_PRC_CI_AS NULL;
    ALTER TABLE [dbo].[AccountCharacter] ALTER COLUMN [GameIDC] varchar(10) COLLATE Chinese_PRC_CI_AS NULL;
    ALTER TABLE [dbo].[CashShopInventory] ALTER COLUMN [GiftName] varchar(10) COLLATE Chinese_PRC_CI_AS NULL;
    ALTER TABLE [dbo].[Character] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[CustomAttack] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[CustomOffAttack] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[EventLeoTheHelper] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[EventSantaClaus] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[Gens_Rank] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[Gens_Reward] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[Guild] ALTER COLUMN [G_Master] varchar(10) COLLATE Chinese_PRC_CI_AS NULL;
    ALTER TABLE [dbo].[GuildMember] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[ItemLog] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NULL;
    ALTER TABLE [dbo].[MarketPlace_Listings] ALTER COLUMN [SellerName] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[MasterSkillTree] ALTER COLUMN [Name] varchar(50) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[OptionData] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[QuestKillCount] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[QuestProgressive_Progress] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[QuestProgressive_Status] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[QuestWorld] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[RankingBloodCastle] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[RankingChaosCastle] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[RankingDevilSquare] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[RankingDuel] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[RankingIllusionTemple] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[T_CGuid] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[T_FriendList] ALTER COLUMN [FriendName] varchar(10) COLLATE Chinese_PRC_CI_AS NULL;
    ALTER TABLE [dbo].[T_FriendMail] ALTER COLUMN [FriendName] varchar(10) COLLATE Chinese_PRC_CI_AS NULL;
    ALTER TABLE [dbo].[T_FriendMain] ALTER COLUMN [Name] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[T_WaitFriend] ALTER COLUMN [FriendName] varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL;
    ALTER TABLE [dbo].[TrophyMonster] ALTER COLUMN [Name] varchar(50) COLLATE Chinese_PRC_CI_AS NOT NULL;

    ALTER TABLE [dbo].[Character] ADD CONSTRAINT [PK_Character] PRIMARY KEY NONCLUSTERED ([Name]);
    CREATE NONCLUSTERED INDEX [IX_CustomAttack_Name] ON [dbo].[CustomAttack] ([Name]);
    CREATE NONCLUSTERED INDEX [IX_CustomOffAttack_Name] ON [dbo].[CustomOffAttack] ([Name]);
    ALTER TABLE [dbo].[EventLeoTheHelper] ADD CONSTRAINT [PK_EventLeoTheHelper] PRIMARY KEY CLUSTERED ([Name]);
    ALTER TABLE [dbo].[EventSantaClaus] ADD CONSTRAINT [PK_EventSantaClaus] PRIMARY KEY CLUSTERED ([Name]);
    ALTER TABLE [dbo].[Gens_Rank] ADD CONSTRAINT [PK_Gens_Rank] PRIMARY KEY CLUSTERED ([Name]);
    ALTER TABLE [dbo].[Gens_Reward] ADD CONSTRAINT [PK_Gens_Reward] PRIMARY KEY CLUSTERED ([Name]);
    ALTER TABLE [dbo].[GuildMember] ADD CONSTRAINT [PK_GuildMember] PRIMARY KEY CLUSTERED ([Name]);
    ALTER TABLE [dbo].[MasterSkillTree] ADD CONSTRAINT [PK_MasterSkillTree] PRIMARY KEY CLUSTERED ([Name]);
    ALTER TABLE [dbo].[OptionData] ADD CONSTRAINT [PK_OptionData] PRIMARY KEY CLUSTERED ([Name]);
    ALTER TABLE [dbo].[QuestKillCount] ADD CONSTRAINT [PK_QuestKillCount] PRIMARY KEY CLUSTERED ([Name]);
    ALTER TABLE [dbo].[QuestProgressive_Progress] ADD CONSTRAINT [PK__QuestPro__B9901024F24483CD] PRIMARY KEY CLUSTERED ([Name], [QuestNumber], [Type], [RequirementID]);
    ALTER TABLE [dbo].[QuestProgressive_Status] ADD CONSTRAINT [PK__QuestPro__737584F78CBF54A2] PRIMARY KEY CLUSTERED ([Name]);
    ALTER TABLE [dbo].[QuestWorld] ADD CONSTRAINT [PK_QuestWorld] PRIMARY KEY CLUSTERED ([Name]);
    ALTER TABLE [dbo].[RankingBloodCastle] ADD CONSTRAINT [PK_RankingBloodCastle] PRIMARY KEY CLUSTERED ([Name]);
    ALTER TABLE [dbo].[RankingChaosCastle] ADD CONSTRAINT [PK_RankingChaosCastle] PRIMARY KEY CLUSTERED ([Name]);
    ALTER TABLE [dbo].[RankingDevilSquare] ADD CONSTRAINT [PK_RankingDevilSquare] PRIMARY KEY CLUSTERED ([Name]);
    ALTER TABLE [dbo].[RankingDuel] ADD CONSTRAINT [PK_RankingDuel] PRIMARY KEY CLUSTERED ([Name]);
    ALTER TABLE [dbo].[RankingIllusionTemple] ADD CONSTRAINT [PK_RankingIllusionTemple] PRIMARY KEY CLUSTERED ([Name]);
    CREATE NONCLUSTERED INDEX [IX_T_CGuid_Name] ON [dbo].[T_CGuid] ([Name]);
    CREATE NONCLUSTERED INDEX [IX_T_FriendMain] ON [dbo].[T_FriendMain] ([Name]);
    ALTER TABLE [dbo].[QuestProgressive_Progress] WITH CHECK ADD CONSTRAINT [FK__QuestProgr__Name__3E681DFB]
        FOREIGN KEY ([Name]) REFERENCES [dbo].[QuestProgressive_Status] ([Name]);

    CREATE TABLE #NamesAfter (TableName sysname, ColumnName sysname, NameValue nvarchar(500) COLLATE Latin1_General_BIN2, Copies bigint);
    INSERT #NamesAfter SELECT N'AccountCharacter', N'GameID1', CONVERT(nvarchar(500), [GameID1]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[AccountCharacter] GROUP BY CONVERT(nvarchar(500), [GameID1]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'AccountCharacter', N'GameID2', CONVERT(nvarchar(500), [GameID2]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[AccountCharacter] GROUP BY CONVERT(nvarchar(500), [GameID2]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'AccountCharacter', N'GameID3', CONVERT(nvarchar(500), [GameID3]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[AccountCharacter] GROUP BY CONVERT(nvarchar(500), [GameID3]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'AccountCharacter', N'GameID4', CONVERT(nvarchar(500), [GameID4]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[AccountCharacter] GROUP BY CONVERT(nvarchar(500), [GameID4]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'AccountCharacter', N'GameID5', CONVERT(nvarchar(500), [GameID5]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[AccountCharacter] GROUP BY CONVERT(nvarchar(500), [GameID5]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'AccountCharacter', N'GameIDC', CONVERT(nvarchar(500), [GameIDC]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[AccountCharacter] GROUP BY CONVERT(nvarchar(500), [GameIDC]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'CashShopInventory', N'GiftName', CONVERT(nvarchar(500), [GiftName]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[CashShopInventory] GROUP BY CONVERT(nvarchar(500), [GiftName]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'Character', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[Character] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'CustomAttack', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[CustomAttack] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'CustomOffAttack', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[CustomOffAttack] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'EventLeoTheHelper', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[EventLeoTheHelper] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'EventSantaClaus', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[EventSantaClaus] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'Gens_Rank', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[Gens_Rank] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'Gens_Reward', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[Gens_Reward] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'Guild', N'G_Master', CONVERT(nvarchar(500), [G_Master]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[Guild] GROUP BY CONVERT(nvarchar(500), [G_Master]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'GuildMember', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[GuildMember] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'ItemLog', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[ItemLog] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'MarketPlace_Listings', N'SellerName', CONVERT(nvarchar(500), [SellerName]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[MarketPlace_Listings] GROUP BY CONVERT(nvarchar(500), [SellerName]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'MasterSkillTree', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[MasterSkillTree] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'OptionData', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[OptionData] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'QuestKillCount', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[QuestKillCount] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'QuestProgressive_Progress', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[QuestProgressive_Progress] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'QuestProgressive_Status', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[QuestProgressive_Status] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'QuestWorld', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[QuestWorld] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'RankingBloodCastle', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[RankingBloodCastle] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'RankingChaosCastle', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[RankingChaosCastle] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'RankingDevilSquare', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[RankingDevilSquare] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'RankingDuel', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[RankingDuel] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'RankingIllusionTemple', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[RankingIllusionTemple] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'T_CGuid', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[T_CGuid] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'T_FriendList', N'FriendName', CONVERT(nvarchar(500), [FriendName]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[T_FriendList] GROUP BY CONVERT(nvarchar(500), [FriendName]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'T_FriendMail', N'FriendName', CONVERT(nvarchar(500), [FriendName]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[T_FriendMail] GROUP BY CONVERT(nvarchar(500), [FriendName]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'T_FriendMain', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[T_FriendMain] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'T_WaitFriend', N'FriendName', CONVERT(nvarchar(500), [FriendName]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[T_WaitFriend] GROUP BY CONVERT(nvarchar(500), [FriendName]) COLLATE Latin1_General_BIN2;
    INSERT #NamesAfter SELECT N'TrophyMonster', N'Name', CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2, COUNT_BIG(*)
        FROM [dbo].[TrophyMonster] GROUP BY CONVERT(nvarchar(500), [Name]) COLLATE Latin1_General_BIN2;
    IF EXISTS (SELECT * FROM #NamesBefore EXCEPT SELECT * FROM #NamesAfter)
        OR EXISTS (SELECT * FROM #NamesAfter EXCEPT SELECT * FROM #NamesBefore)
        THROW 51000, 'The conversion would change existing character data.', 1;

    COMMIT;
END TRY
BEGIN CATCH
    IF @@TRANCOUNT > 0 ROLLBACK;
    THROW;
END CATCH;

