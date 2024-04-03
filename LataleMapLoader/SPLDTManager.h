// Copyright (C) metalgeni
//***************************************************************************
// System Name : 
// Comment : 
// Creation : metalgeni 2005-04-11 오후 4:48:46
//***************************************************************************

#pragma once

// .NET2003 전용 해시맵 사용때문에.. 
#ifdef _DEFINE_DEPRECATED_HASH_CLASSES
#undef _DEFINE_DEPRECATED_HASH_CLASSES
#define _DEFINE_DEPRECATED_HASH_CLASSES 0	
#endif


#include <hash_map>
#include <string>

class SPLDTFile;
//class SPResourceMgr;

class SPLDTManager {
public:
	~SPLDTManager();

	static SPLDTManager* GetInstance();	
	//{
	//	return m_pInstance;
	//}

	static SPLDTManager* Create();
	//{
	//	if(m_pInstance == NULL) {
	//		m_pInstance = new SPLDTManager;			
	//	} 
	//	return m_pInstance;
	//}

	static void Release();
	//{
	//	if(m_pInstance != NULL) {
	//		SAFE_DELETE(m_pInstance);
	//	}
	//	m_pInstance = NULL;
	//}	
	
	bool		LoadLDTFileFromFile(const char* szFileName, SPLDTFile** ppLDTFile);
	bool		UnloadLDTFile(const char* szFileName);	

	///< 저장 루틴 추가 [200611:duragon]
	bool		SaveLDTFile(const char* szSrcFileName, const char* szDstFileName);
	bool		SaveLDTFile(SPLDTFile* pkLDTFile , const char* szDstFileName);
	bool		SaveLDTToTxt(SPLDTFile* pkLDTFile , const char* szDstFileName);
	bool		SaveLDTToTxt(const char* szSrcLDTName, const char* szDstTxtName);

#ifdef _LATALE_SERVER
	void		SetResourceDir(std::string sDir);
	std::string		GetResourceDir();
#endif

#if ( defined( _DEBUG ) && defined( _LATALE_CLIENT ) )
	bool		IsLDTLabelOverLapping( std::string strLabel , std::string strFileName );	//	라벨과 LDT파일이름을 체크해서 없으면 false 자동추가 , 있으면 true  [8/5/2008 AJJIYA]
#endif

protected:
	SPLDTManager();

protected:
	stdext::hash_map<std::string, SPLDTFile*> m_hmLDTFileList;	

	//SPResourceMgr*			m_pResManager;
	static SPLDTManager*	m_pInstance;

#ifdef _LATALE_SERVER
	std::string m_sResourceDir;
#endif

#if ( defined( _DEBUG ) && defined( _LATALE_CLIENT ) )
	struct LDTLabelOverLapping 
	{
		std::string		m_strFileName;
		bool			m_bErrorShow;
		int				m_iCount;
	};
	stdext::hash_map< std::string, LDTLabelOverLapping > m_hmLDTLabelOverLapping;	// GetFieldFromLable 함수의 문자열을 동일한것이 2번 이상 불리는거 체크용도 [8/5/2008 AJJIYA]
#endif

};




