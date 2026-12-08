SET NOCOUNT ON;
SET XACT_ABORT ON;

IF DB_NAME() NOT IN (N'MuOnline', N'MuOnline_ChineseNames_Stage')
    THROW 51000, 'Unexpected database.', 1;

IF (SELECT collation_name FROM sys.columns
    WHERE object_id = OBJECT_ID(N'dbo.Character') AND name = N'Name') <> N'Chinese_PRC_CI_AS'
    THROW 51000, 'Apply the Chinese character name migration first.', 1;

BEGIN TRANSACTION;

IF OBJECT_ID(N'dbo.HelperData', N'U') IS NULL
BEGIN
    CREATE TABLE dbo.HelperData
    (
        Name varchar(10) COLLATE Chinese_PRC_CI_AS NOT NULL,
        Data varbinary(256) NOT NULL,
        CONSTRAINT PK_HelperData PRIMARY KEY (Name),
        CONSTRAINT FK_HelperData_Character FOREIGN KEY (Name)
            REFERENCES dbo.Character (Name) ON DELETE CASCADE ON UPDATE CASCADE
    );
END;

COMMIT TRANSACTION;
