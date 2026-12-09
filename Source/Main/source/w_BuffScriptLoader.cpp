// BuffScriptLoader.cpp: implementation of the CBuffScriptLoader class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MultiLanguage.h"
#include "ReadScript.h"
#include "UIManager.h"
#include "ItemAddOptioninfo.h"
#include "w_BuffScriptLoader.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

namespace
{
	BYTE bBuxCode[3] = {0xfc,0xcf,0xab};
	void BuxConvert(BYTE *Buffer, int Size)
	{
		for(int i=0;i<Size;i++)
			Buffer[i] ^= bBuxCode[i%3];
	}

	wchar_t wBuxCode[3] = {0xcd56, 0x1d93, 0x5b81};
	void BuxConvertW(wchar_t *Buffer, int Size)
	{
		for(int i=0;i<Size;i++)
			Buffer[i] ^= wBuxCode[i%3];
	}
	
	static std::string ReadDescription(const char (&field)[MAX_DESCRIPT_LENGTH])
	{
		// Legacy records contain a narrow string. A UTF-16LE BOM identifies compact
		// Unicode descriptions in the same fixed-width disk field.
		if (memcmp(field, "\xFF\xFE", 2) != 0)
			return std::string(field, strnlen(field, sizeof(field)));

		wchar_t wide[MAX_DESCRIPT_LENGTH / sizeof(wchar_t)] = {};
		memcpy(wide, field + 2, sizeof(field) - 2);
		std::string utf8;
		g_pMultiLanguage->ConvertWideCharToStr(utf8, wide, CP_UTF8);
		return utf8;
	}

	void CutTokenString(const std::string& description, std::list<std::string>& out)
	{
		if (description.empty())
			return;

		size_t start = 0;
		for (;;)
		{
			const size_t slash = description.find('/', start);
			const size_t end = slash == std::string::npos ? description.size() : slash;
			// Each tooltip row has 100 bytes including its terminator.
			while (end - start >= MAX_DESCRIPT_LENGTH)
			{
				size_t cut = start + MAX_DESCRIPT_LENGTH - 1;
				while (cut > start && (description[cut] & 0xC0) == 0x80)
					--cut;
				if (cut == start)
					cut = start + MAX_DESCRIPT_LENGTH - 1;
				out.push_back(description.substr(start, cut - start));
				start = cut;
			}
			out.push_back(description.substr(start, end - start));
			if (slash == std::string::npos)
				return;
			start = slash + 1;
		}
	}
}

BuffInfo::BuffInfo() : s_ItemType( 255 ), s_ItemIndex( 255 ), s_BuffIndex( 0 ), 
		s_BuffEffectType( 0 ), s_BuffClassType( 0 ), s_NoticeType( 0 ), s_ClearType( 0 )
{
	memset(&s_BuffName, 0, sizeof(char)*MAX_BUFF_NAME_LENGTH);
}

BuffInfo::~BuffInfo()
{

}

BuffScriptLoaderPtr BuffScriptLoader::Make()
{
	BuffScriptLoaderPtr info( new BuffScriptLoader() );
	return info;
}

BuffScriptLoader::BuffScriptLoader()
{
	std::string filename = "data/local/"+g_strSelectedML+"/BuffEffect_"+g_strSelectedML+".bmd";

	if( !Load( filename ) )
	{
		assert(0);
	}
}

BuffScriptLoader::~BuffScriptLoader()
{

}

bool BuffScriptLoader::Load(const std::string& pchFileName)
{
	FILE *fp = fopen( pchFileName.c_str(), "rb" );

	if(fp != NULL)
	{
		DWORD structsize = sizeof(_BUFFINFO);

		DWORD listsize;
		fread( &listsize, sizeof(DWORD), 1, fp );

		BYTE *Buffer = new BYTE [structsize*listsize];
		fread( Buffer, structsize*listsize, 1, fp );

		DWORD dwCheckSum;
		fread( &dwCheckSum, sizeof(DWORD), 1, fp );

		fclose(fp);
		if ( dwCheckSum != GenerateCheckSum2( Buffer, structsize*listsize, 0xE2F1))
		{
			char Text[256];
			sprintf( Text, "%s - File corrupted.", pchFileName.c_str() );
			g_ErrorReport.Write( Text );
			ShowResourceFileError(g_hWnd, L"\u6587\u4ef6\u5df2\u635f\u574f\uff1a", pchFileName.c_str());
			SendMessage(g_hWnd,WM_DESTROY,0,0);
		}
		else
		{
			BYTE *pSeek = Buffer;

			for( DWORD i = 0;i < listsize; i++ )			
			{
				_BUFFINFO tempbuffinfo;

				BuxConvert( pSeek, structsize );
				memcpy( &tempbuffinfo, pSeek, structsize );

				BuffInfo buffinfo;
				buffinfo.s_BuffIndex = tempbuffinfo.s_BuffIndex;
				buffinfo.s_BuffEffectType = tempbuffinfo.s_BuffEffectType;
				buffinfo.s_ItemType = tempbuffinfo.s_ItemType;
				buffinfo.s_ItemIndex = tempbuffinfo.s_ItemIndex;
				memcpy( buffinfo.s_BuffName, tempbuffinfo.s_BuffName, sizeof(char)*MAX_BUFF_NAME_LENGTH );
				buffinfo.s_BuffClassType = tempbuffinfo.s_BuffClassType;
				buffinfo.s_NoticeType = tempbuffinfo.s_NoticeType;
				buffinfo.s_ClearType = tempbuffinfo.s_ClearType;

				CutTokenString( ReadDescription(tempbuffinfo.s_BuffDescript), buffinfo.s_BuffDescriptlist );
				m_Info.insert(std::make_pair( static_cast<eBuffState>(buffinfo.s_BuffIndex), buffinfo ) );

				pSeek += structsize;
			}
		}
		delete [] Buffer;
	}
	else
	{
		char Text[256];
		sprintf( Text, "%s - File not exist.", pchFileName.c_str() );
		g_ErrorReport.Write( Text );
		ShowResourceFileError(g_hWnd, L"\u627e\u4e0d\u5230\u6587\u4ef6\uff1a", pchFileName.c_str());
		SendMessage(g_hWnd,WM_DESTROY,0,0);
	}

	return true;
}

const BuffInfo BuffScriptLoader::GetBuffinfo( eBuffState type ) const
{
	if( type >= eBuff_Count ) return BuffInfo();

	BuffInfoMap::const_iterator iter = m_Info.find( type );

	if( iter != m_Info.end() )
	{
		return (*iter).second;
	}

	return BuffInfo();
}

eBuffClass BuffScriptLoader::IsBuffClass( eBuffState type ) const
{
	if( type >= eBuff_Count ) return eBuffClass_Count;

	BuffInfoMap::const_iterator iter = m_Info.find( type );

	if( iter != m_Info.end() )
	{
		return static_cast<eBuffClass>((*iter).second.s_BuffClassType);
	}
	else
	{
		return eBuffClass_Count;
	}
}

#ifdef KJH_PBG_ADD_INGAMESHOP_SYSTEM
int BuffScriptLoader::GetBuffIndex(int iItemCode)
{
	BuffInfoMap::iterator iter = m_Info.begin();

	int iterItemCode = 0;

	while(iter != m_Info.end())
	{
		iterItemCode = ITEMINDEX(iter->second.s_ItemType, iter->second.s_ItemIndex);
		
		if( iterItemCode == iItemCode )
			return iter->second.s_BuffIndex;

		iter++;
	}

	return -1;
}

int BuffScriptLoader::GetBuffType(int iItemCode)
{
	BuffInfoMap::iterator iter = m_Info.begin();
	
	int iterItemCode = 0;
	
	while(iter != m_Info.end())
	{
		iterItemCode = ITEMINDEX(iter->second.s_ItemType, iter->second.s_ItemIndex);
		
		if( iterItemCode == iItemCode )
			return iter->second.s_BuffEffectType;
		
		iter++;
	}
	
	return -1;
}
#endif // KJH_PBG_ADD_INGAMESHOP_SYSTEM
